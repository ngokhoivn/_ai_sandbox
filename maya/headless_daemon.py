import cv2
import subprocess
import threading
import numpy as np
import time
import sys
import os
import json
import mmap
import atexit
import signal

ROOT_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.append(ROOT_DIR)

from maya.cakkhu_vision import CakkhuVision
from maya.hud_renderer import HudRenderer

# Tắt cảnh báo rác của OpenCV QT Font
os.environ["QT_LOGGING_RULES"] = "qt.qpa.fonts.warning=false"

def load_matrix():
    matrix_path = os.path.join(ROOT_DIR, 'samsara_matrix.json')
    if not os.path.exists(matrix_path):
        print(f"LỖI CHÍ MẠNG: {matrix_path} không tồn tại!")
        sys.exit(1)
    with open(matrix_path, 'r') as f:
        return json.load(f)

MATRIX = load_matrix()

# Cấu hình
MAP_W = MATRIX['BARDO']['CAKKHU_W']
MAP_H = MATRIX['BARDO']['CAKKHU_H']
HUD_W = MATRIX['BARDO']['HUD_W']
HUD_H = MATRIX['BARDO']['HUD_H']
STRUCT_SIZE = MATRIX['BARDO']['CAKKHU_STRUCT_SIZE']

# Biến toàn cục cho IPC
citta_logs = []
citta_tension = 0
citta_active_cells = 0
f0_process = None
eye_process = None
current_input = ""

def build_text_frame(text):
    frame = np.zeros((1, 32, 3), dtype=np.uint8)
    text_bytes = text.encode('utf-8')[:32]
    for i, b in enumerate(text_bytes):
        frame[0, i, 0] = b
    # Checksum
    checksum = 0
    for i in range(24):
        checksum ^= frame[0, i, 0]
    frame[0, 24, 0] = checksum
    return frame.tobytes()

def f0_shm_reader():
    """Đọc Telemetry từ SHM thay vì STDOUT pipe."""
    global citta_tension, citta_active_cells
    try:
        fd = os.open("/dev/shm/citta_telemetry.bin", os.O_RDONLY)
        mm = mmap.mmap(fd, 32, access=mmap.ACCESS_READ)
    except:
        return
    
    while f0_process and f0_process.poll() is None:
        mm.seek(0)
        packet = mm.read(32)
        if len(packet) >= 32 and packet[0] == int(MATRIX['OPCODE']['GATEWAY_EMIT'], 16) and packet[1] == int(MATRIX['OPCODE']['TELEMETRY_TENSION'], 16):
            citta_active_cells = (packet[16] << 16) | (packet[17] << 8) | packet[18]
            citta_tension = packet[22]
        time.sleep(1/60)  # 60 FPS polling
    mm.close()
    os.close(fd)

def eye_stdout_reader():
    global citta_logs
    while eye_process and eye_process.poll() is None:
        try:
            line = eye_process.stdout.readline()
            if not line:
                break
            msg = line.decode('utf-8', errors='replace').strip()
            if msg and msg != ">>> SENSE DONE" and msg != ">>> READ OK" and msg != ">>> CALL SENSE":
                citta_logs.append(msg)
        except Exception as e:
            pass

def cleanup_on_exit():
    if f0_process and f0_process.poll() is None:
        poison_pill = bytes([255, 0, 0, 0])
        f0_process.stdin.write(poison_pill)
        f0_process.stdin.flush()
        time.sleep(0.1)
    if f0_process and f0_process.poll() is None:
        f0_process.terminate()
    if eye_process: 
        eye_process.terminate()

atexit.register(cleanup_on_exit)

def signal_handler(signum, frame):
    cleanup_on_exit()
    sys.exit(0)

signal.signal(signal.SIGINT, signal_handler)
signal.signal(signal.SIGTERM, signal_handler)

def main():
    global f0_process, eye_process, citta_logs, current_input, citta_tension
    
    # 1. Khởi động các module
    vision = CakkhuVision(MAP_W, MAP_H)
    renderer = HudRenderer(MAP_W, MAP_H, HUD_W, HUD_H, STRUCT_SIZE)

    # 2. Khởi động Cakkhu Eye (C++)
    eye_path = os.path.join(ROOT_DIR, 'build', 'cakkhu_eye')
    if os.path.exists(eye_path):
        eye_process = subprocess.Popen([eye_path], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=False)
    time.sleep(0.5)

    # Đảm bảo Bardo Cakkhu tồn tại
    cakkhu_bardo_path = '/dev/shm/citta_alaya.bin'
    if not os.path.exists(cakkhu_bardo_path):
        with open(cakkhu_bardo_path, 'wb') as f:
            f.write(b'\x00' * (STRUCT_SIZE * 1024 * 1024))

    # 3. Khởi tạo Camera và Pre-scan Nữ hoàng
    camera_source = sys.argv[1] if len(sys.argv) > 1 else 0
    # [EVO-76] Tạo Loka Matrix (5 channels)
    loka_path = '/dev/shm/citta_loka.bin'
    LOKA_SIZE = MAP_W * MAP_H * 5
    with open(loka_path, 'wb') as f:
        f.write(b'\x00' * LOKA_SIZE)

    vision.pre_scan_seed()

    # 4. Spawn CittaCore (F0)
    f0_path = os.path.join(ROOT_DIR, 'build', 'f0')
    if not os.path.exists(f0_path):
        print(f"LỖI CHÍ MẠNG: {f0_path} không tồn tại! Chạy AGNI.sh trước.")
        sys.exit(1)

    f0_process = subprocess.Popen([f0_path], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=False, preexec_fn=os.setpgrp)
    
    # Thread đọc luồng SHM
    threading.Thread(target=f0_shm_reader, daemon=True).start()
    threading.Thread(target=eye_stdout_reader, daemon=True).start()

    debug_sobel = False

    loka_mmap = None
    loka_path = '/dev/shm/citta_loka.bin'

    # 5. Vòng lặp luân hồi (Samsara Loop)
    for _ in range(300):
        if f0_process.poll() is not None: break
        print(f"Pop: {citta_active_cells}, Tension: {citta_tension}")
        # Nhãn căn: Nhìn thấy thức ăn
        ret, raw_frame = vision.fetch_raw_frame()
        if not ret or raw_frame is None:
            time.sleep(0.01)
            continue
            
        resized, face_binary, gray = vision.process_frame(raw_frame)
        
        resized, face_binary, gray = vision.process_frame(raw_frame)
        
        # [EVO-76] Đọc Loka Matrix 5 kênh (RGBAW)
        membrane_rgba = None
        if loka_mmap is None and os.path.exists(loka_path):
            try:
                loka_fd = os.open(loka_path, os.O_RDWR)
                loka_mmap = mmap.mmap(loka_fd, LOKA_SIZE, mmap.MAP_SHARED, mmap.PROT_READ | mmap.PROT_WRITE)
                os.close(loka_fd)
            except Exception:
                pass
                
        if loka_mmap is not None:
            loka_matrix = np.ndarray(shape=(MAP_H, MAP_W, 5), dtype=np.uint8, buffer=loka_mmap)
            r, g, b, a, w = cv2.split(loka_matrix)
            membrane_rgba = cv2.merge((r, g, np.zeros_like(b), a)) # Dummy map cho renderer
            

        
        # Gửi dữ liệu vào Mắt thần C++ (Chỉ gửi rupa_mask và grayscale)
        # B_channel (Mùi amip) đã chuyển về C++, Python gửi mảng 0
        b_channel_stub = np.zeros_like(gray)
        rgb_int32 = cv2.merge([face_binary, gray, b_channel_stub]).astype(np.int32)
        if eye_process and eye_process.poll() is None:
            eye_process.stdin.write(rgb_int32.tobytes())
            eye_process.stdin.flush()
        
        # [EVO-42] Tái sinh mặt đất: C++ sẽ tự làm
        
        # Vẽ HUD và Logs - Chỉ truyền membrane_rgba
        hud = renderer.render(resized, membrane_rgba, citta_active_cells, citta_tension, citta_logs, current_input, debug_sobel)
        
        
        # Lắng nghe gõ phím
        break

    vision.cleanup()
    if loka_mmap:
        loka_mmap.close()
    cv2.destroyAllWindows()

if __name__ == "__main__":
    main()

if __name__ == "__main__":
    pass
