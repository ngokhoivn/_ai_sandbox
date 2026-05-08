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
HUD_CAM_W = MAP_W * 2
HUD_CAM_H = MAP_H * 3 // 2
HUD_W = HUD_CAM_W + MATRIX['BARDO'].get('HUD_PANEL_WIDTH', 300)
HUD_H = HUD_CAM_H
STRUCT_SIZE = MATRIX['BARDO']['CAKKHU_STRUCT_SIZE']

# Biến toàn cục cho IPC
citta_logs = []
citta_tension = 0
citta_reserve = 0
citta_size = 0
citta_gen = 0
citta_active_cells = 0

# Cờ hiển thị 5 Kênh
ch_food = True
ch_necro = True
ch_toxin = True
ch_ant = True
ch_water = True
ch_rose = False # [EVO-83] Bật tắt hiển thị quỹ đạo Rose Curve

citta_0_history = []
citta_0_k_sensor = 0
citta_0_k_measured = 0

f0_process = None
eye_process = None
vision_process = None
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
    global citta_tension, citta_active_cells, citta_reserve, citta_size, citta_gen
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
            citta_reserve = packet[21]
            citta_tension = packet[22]
            citta_size = packet[23]
            citta_gen = packet[24]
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
    if vision_process:
        vision_process.terminate()

atexit.register(cleanup_on_exit)

import urllib.request

def signal_handler(signum, frame):
    cleanup_on_exit()
    sys.exit(0)

signal.signal(signal.SIGINT, signal_handler)
signal.signal(signal.SIGTERM, signal_handler)

def main():
    global f0_process, eye_process, vision_process, citta_logs, current_input, citta_tension, citta_reserve, citta_size, citta_gen, ch_food, ch_necro, ch_toxin, ch_ant, ch_water, ch_rose
    global citta_0_history, citta_0_k_sensor, citta_0_k_measured
    
    # 1. Khởi động các module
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

    camera_source = sys.argv[1] if len(sys.argv) > 1 else 0

    # [EVO-76] Tạo Loka Matrix (5 channels: Rupa, Ojas, Water, Phero, Spawn)
    loka_path = '/dev/shm/citta_loka.bin'
    LOKA_SIZE = MAP_W * MAP_H * 5
    with open(loka_path, 'wb') as f:
        f.write(b'\x00' * LOKA_SIZE)

    # 3.1 Khởi chạy Native Vision C++ (Bãi thử A)
    vision_path = os.path.join(ROOT_DIR, 'build', 'native_vision')
    if os.path.exists(vision_path):
        vision_process = subprocess.Popen([vision_path, str(camera_source)], stdout=subprocess.PIPE, text=False)
    else:
        print(f"⚠️ CẢNH BÁO: {vision_path} không tồn tại. Đứa trẻ đang mù lòa.")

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
    
    alaya_mmap = None

    # 5. Vòng lặp luân hồi (Samsara Loop)
    while f0_process.poll() is None:
        # [Native Vision] Python Daemon không còn đọc camera nữa
        time.sleep(0.016) # ~60 FPS update HUD
        
        # [EVO-76] Đọc Loka Matrix 5 kênh (RGBAW)
        loka_rgba = None
        water_data = None
        if loka_mmap is None and os.path.exists(loka_path):
            try:
                loka_fd = os.open(loka_path, os.O_RDWR)
                loka_mmap = mmap.mmap(loka_fd, LOKA_SIZE, mmap.MAP_SHARED, mmap.PROT_READ | mmap.PROT_WRITE)
                os.close(loka_fd)
            except Exception:
                pass
                
        if loka_mmap is not None:
            loka_matrix = np.ndarray(shape=(MAP_H, MAP_W, 5), dtype=np.uint8, buffer=loka_mmap)
            # Trích xuất 5 kênh bằng Numpy Slice (thay thế cv2.split)
            r = loka_matrix[:, :, 0]
            g = loka_matrix[:, :, 1]
            b = loka_matrix[:, :, 2]
            a = loka_matrix[:, :, 3]
            w = loka_matrix[:, :, 4]
            membrane_rgba = np.stack((r, g, np.zeros_like(b), a), axis=-1)
            water_data = b.copy()
            
        # [EVO-83] Đọc tọa độ Cell 0 từ Alaya
        if alaya_mmap is None and os.path.exists(cakkhu_bardo_path):
            try:
                alaya_fd = os.open(cakkhu_bardo_path, os.O_RDONLY)
                alaya_mmap = mmap.mmap(alaya_fd, 0, mmap.MAP_SHARED, mmap.PROT_READ)
                os.close(alaya_fd)
            except Exception:
                pass
                
        if alaya_mmap is not None:
            try:
                import struct
                alaya_mmap.seek(0)
                data = alaya_mmap.read(14) # Kích thước struct AlayaState là 14 bytes
                if len(data) == 14:
                    x, y, mass, is_pacemaker, last_step, radius, reserve, tension, scar, gen = struct.unpack('<HHhBBBBBBB', data[:13])
                    citta_0_history.append((x, y))
                    if len(citta_0_history) > 256:
                        citta_0_history.pop(0)
                    
                    # Tính k_sensor (Q4.4 format => int value, but here we just show the float equivalent)
                    citta_0_k_sensor = reserve / (last_step + gen + 1.0)
            except Exception as e:
                pass
            
        # [HUD] Frame nền đen tuyệt đối, nếu dùng HTTP sẽ để hud_renderer tự bốc ảnh từ RAMDisk
        base_frame = np.zeros((MAP_H, MAP_W, 3), dtype=np.uint8)
        
        # Vẽ HUD và Logs
        hud = renderer.render(base_frame, membrane_rgba, water_data, citta_active_cells, citta_tension, citta_reserve, citta_size, citta_gen, citta_logs, current_input, debug_sobel, ch_food, ch_necro, ch_toxin, ch_ant, ch_water, ch_rose, citta_0_history, citta_0_k_sensor, camera_source)
        
        renderer.show('Citta HUD (Kho Hanh)', hud)
        
        # Lắng nghe gõ phím thông qua renderer
        key = renderer.waitKey(1)
        if key == 27 or key == ord('`'):
            break
        elif key == ord('c'):
            os.makedirs("state/snapshots", exist_ok=True)
            filename = f"state/snapshots/citta_capture_{int(time.time())}.jpg"
            renderer.save_image(filename, hud)
            citta_logs.append(f"DA CHUP ANH: {filename}")
        elif key == ord('s'):
            debug_sobel = not debug_sobel
            citta_logs.append(f"SOBEL DEBUG: {'ON' if debug_sobel else 'OFF'}")
        elif key == ord('1'):
            ch_food = not ch_food
            citta_logs.append(f"Kenh Ojas: {'ON' if ch_food else 'OFF'}")
        elif key == ord('2'):
            ch_necro = not ch_necro
            citta_logs.append(f"Kenh Nhay: {'ON' if ch_necro else 'OFF'}")
        elif key == ord('3'):
            ch_toxin = not ch_toxin
            citta_logs.append(f"Kenh Tao Doc: {'ON' if ch_toxin else 'OFF'}")
        elif key == ord('4'):
            ch_ant = not ch_ant
            citta_logs.append(f"Kenh Amip: {'ON' if ch_ant else 'OFF'}")
        elif key == ord('5'):
            ch_water = not ch_water
            citta_logs.append(f"Kenh Suong: {'ON' if ch_water else 'OFF'}")
        elif key == ord('6'):
            ch_rose = not ch_rose
            citta_logs.append(f"Quy Dao Rose: {'ON' if ch_rose else 'OFF'}")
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

    # [EVO-72 §Round 1] Dọn dẹp con trỏ numpy tham chiếu tới mmap trước khi đóng để tránh BufferError
    r_data = None
    import gc
    gc.collect() # Force garbage collection để giải phóng toàn bộ memory views
        
    renderer.destroy_all()

if __name__ == "__main__":
    main()
