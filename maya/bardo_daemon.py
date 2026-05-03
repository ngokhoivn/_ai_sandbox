import cv2
import subprocess
import threading
import numpy as np
import time
import sys
import os
import json
import atexit
import signal

ROOT_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.append(ROOT_DIR)

from maya.cakkhu_vision import CakkhuVision
from maya.hud_renderer import HudRenderer
import bardo.physics_engine as physics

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
PHEROMONE_EMISSION_RATE = float(MATRIX['BARDO']['PHEROMONE_EMISSION_RATE'])
PHEROMONE_BLUR_KERNEL = int(MATRIX['BARDO']['PHEROMONE_BLUR_KERNEL'])
GRAZING_REGEN_RATE = MATRIX.get('GRAZING', {}).get('GRAZING_REGEN_RATE', 1)

OJAS_BUILDUP_RATE = float(MATRIX['BARDO'].get('OJAS_BUILDUP_RATE', 50.0))
OJAS_DECAY_K = float(MATRIX['BARDO'].get('OJAS_DECAY_K', 1.5))
OJAS_MIN_DECAY = float(MATRIX['BARDO'].get('OJAS_MIN_DECAY', 1.0))
OJAS_BLUR_KERNEL = int(MATRIX['BARDO'].get('OJAS_BLUR_KERNEL', 31))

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

def f0_stdout_reader():
    global citta_tension, citta_active_cells, citta_logs
    while f0_process and f0_process.poll() is None:
        try:
            packet = f0_process.stdout.read(32)
            if not packet or len(packet) < 32:
                break
            if packet[0] == int(MATRIX['OPCODE']['GATEWAY_EMIT'], 16) and packet[1] == int(MATRIX['OPCODE']['TELEMETRY_TENSION'], 16):
                # GATEWAY_EMIT and TELEMETRY_TENSION
                citta_active_cells = (packet[16] << 16) | (packet[17] << 8) | packet[18]
                citta_tension = packet[22]
                print(f"[DEBUG] Parsed packet: Cells={citta_active_cells}, Tension={citta_tension}")
            else:
                print(f"[DEBUG] Unmatched packet start: {hex(packet[0])} {hex(packet[1])}")
        except Exception as e:
            print(f"Error reading F0 stdout: {e}")
            break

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
    vision.initialize_camera(camera_source)
    vision.pre_scan_queen()

    # 4. Spawn CittaCore (F0)
    f0_path = os.path.join(ROOT_DIR, 'build', 'f0')
    if not os.path.exists(f0_path):
        print(f"LỖI CHÍ MẠNG: {f0_path} không tồn tại! Chạy AGNI.sh trước.")
        sys.exit(1)

    f0_process = subprocess.Popen([f0_path], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=False, preexec_fn=os.setpgrp)
    
    # Thread đọc luồng STDOUT
    threading.Thread(target=f0_stdout_reader, daemon=True).start()
    threading.Thread(target=eye_stdout_reader, daemon=True).start()

    debug_sobel = False

    debug_sobel = False

    # 5. Vòng lặp luân hồi (Samsara Loop)
    while f0_process.poll() is None:
        # Nhãn căn: Nhìn thấy thức ăn
        ret, raw_frame = vision.fetch_raw_frame()
        if not ret or raw_frame is None:
            time.sleep(0.01)
            continue
            
        resized, face_binary, gray = vision.process_frame(raw_frame)
        
        resized, face_binary, gray = vision.process_frame(raw_frame)
        
        # [EVO-46] [MAYA BỊ TƯỚC QUYỀN] 
        # Python không còn được phép tính toán Ojas, Phân rã, hay Mùi Pheromone.
        # Tất cả đã được giao về C++ Cellular Automata (citta_membrane.bin)
        
        # [EVO-46] Đọc màng Membrane 4 kênh từ C++ (RGBA)
        membrane_rgba = None
        membrane_path = '/dev/shm/citta_membrane.bin'
        if os.path.exists(membrane_path):
            with open(membrane_path, 'rb') as f:
                membrane_bytes = f.read(MAP_W * MAP_H * 4)
                if len(membrane_bytes) == MAP_W * MAP_H * 4:
                    membrane_rgba = np.frombuffer(membrane_bytes, dtype=np.uint8).reshape((MAP_H, MAP_W, 4))
        
        # Gửi dữ liệu vào Mắt thần C++ (Chỉ gửi rupa_mask và grayscale)
        # B_channel (Mùi kiến) đã chuyển về C++, Python gửi mảng 0
        b_channel_stub = np.zeros_like(gray)
        rgb_int32 = cv2.merge([face_binary, gray, b_channel_stub]).astype(np.int32)
        if eye_process and eye_process.poll() is None:
            eye_process.stdin.write(rgb_int32.tobytes())
            eye_process.stdin.flush()
        
        # [EVO-42] Tái sinh mặt đất: C++ sẽ tự làm
        
        # Vẽ HUD và Logs - Chỉ truyền membrane_rgba
        hud = renderer.render(resized, membrane_rgba, citta_active_cells, citta_tension, citta_logs, current_input, debug_sobel)
        
        cv2.imshow('Citta HUD (Kho Hanh)', hud)
        
        # Lắng nghe gõ phím
        key = cv2.waitKey(1) & 255
        if key == 27 or key == ord('`'):
            break
        elif key == ord('c'):
            os.makedirs("state/snapshots", exist_ok=True)
            filename = f"state/snapshots/citta_capture_{int(time.time())}.jpg"
            cv2.imwrite(filename, resized)
            citta_logs.append(f"DA CHUP ANH: {filename}")
        elif key == ord('s'):
            debug_sobel = not debug_sobel
            citta_logs.append(f"SOBEL DEBUG: {'ON' if debug_sobel else 'OFF'}")
        elif key == 13 or key == 10:
            if current_input:
                text_frame = build_text_frame(current_input)
                if f0_process.poll() is None:
                    f0_process.stdin.write(text_frame)
                    f0_process.stdin.flush()
                citta_logs.append(f"Ngai: {current_input}")
                current_input = ""
        elif key == 8 or key == 127:
            current_input = current_input[:-1]
        elif key != 255:
            current_input += chr(key)

    vision.cleanup()
    cv2.destroyAllWindows()

if __name__ == "__main__":
    main()
