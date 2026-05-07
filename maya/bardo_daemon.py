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

atexit.register(cleanup_on_exit)

def signal_handler(signum, frame):
    cleanup_on_exit()
    sys.exit(0)

signal.signal(signal.SIGINT, signal_handler)
signal.signal(signal.SIGTERM, signal_handler)

def main():
    global f0_process, eye_process, citta_logs, current_input, citta_tension, citta_reserve, citta_size, citta_gen, ch_food, ch_necro, ch_toxin, ch_ant, ch_water
    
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

    # [EVO-63] (Round 6) TỬ CUNG MẸ (Mother's Womb Incubator)
    # Khởi tạo màng bọc Membrane với Ojas dồi dào (255) TRƯỚC KHI spawn f0.
    # Ngăn chặn Race Condition: f0 chạy hàng triệu ticks trong lúc Mắt (cakkhu_eye) 
    # mất 50-100ms để khởi động, dẫn đến chết đói toàn bộ quần thể ngay khi vừa sinh ra.
    # [EVO-64] ĐỒNG CỎ RẢI RÁC: Đưa vào Bin Rupa (Xác/Tĩnh) thay vì Membrane
    # Membrane sẽ chỉ chứa Ojas Động (Khuôn mặt)
    rupa_path = '/dev/shm/citta_rupa.bin'
    with open(rupa_path, 'wb') as f:
        r_data = np.zeros((MAP_H, MAP_W), dtype=np.uint8)
        PATCH_COUNT = MATRIX['GRAZING']['MEADOW_PATCH_COUNT']
        PATCH_SIZE = MATRIX['GRAZING']['MEADOW_PATCH_SIZE']
        OJAS_MIN = MATRIX['GRAZING']['MEADOW_OJAS_MIN']
        OJAS_MAX = MATRIX['GRAZING']['MEADOW_OJAS_MAX']
        for _ in range(PATCH_COUNT):
            px = np.random.randint(PATCH_SIZE, MAP_W - PATCH_SIZE)
            py = np.random.randint(PATCH_SIZE, MAP_H - PATCH_SIZE)
            ojas_val = np.random.randint(OJAS_MIN, OJAS_MAX + 1)
            half = PATCH_SIZE // 2
            r_data[py-half:py+half, px-half:px+half] = ojas_val
        f.write(r_data.tobytes())

    water_path = '/dev/shm/citta_water.bin'
    with open(water_path, 'wb') as f:
        f.write(b'\x00' * (MAP_W * MAP_H))

    membrane_path = '/dev/shm/citta_membrane.bin'
    with open(membrane_path, 'wb') as f:
        f.write(b'\x00' * (MAP_W * MAP_H * 4))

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

    membrane_mmap = None
    membrane_path = '/dev/shm/citta_membrane.bin'
    
    rupa_mmap = None
    rupa_path = '/dev/shm/citta_rupa.bin'

    water_mmap = None
    water_path = '/dev/shm/citta_water.bin'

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
        if membrane_mmap is None and os.path.exists(membrane_path):
            try:
                mem_fd = os.open(membrane_path, os.O_RDONLY)
                membrane_mmap = mmap.mmap(mem_fd, MAP_W * MAP_H * 4, mmap.MAP_SHARED, mmap.PROT_READ)
                os.close(mem_fd)
            except Exception:
                pass
                
        if membrane_mmap is not None:
            membrane_rgba = np.frombuffer(membrane_mmap, dtype=np.uint8).reshape((MAP_H, MAP_W, 4)).copy()

        # [EVO-66] Đọc màng Nước (Water - Kênh W)
        water_data = None
        if water_mmap is None and os.path.exists(water_path):
            try:
                w_fd = os.open(water_path, os.O_RDONLY)
                water_mmap = mmap.mmap(w_fd, MAP_W * MAP_H, mmap.MAP_SHARED, mmap.PROT_READ)
                os.close(w_fd)
            except Exception:
                pass

        if water_mmap is not None:
            water_data = np.frombuffer(water_mmap, dtype=np.uint8).reshape((MAP_H, MAP_W)).copy()
            
        # [EVO-63 Round 23] GRAZING REFILL: Giám sát tổng Ojas Tĩnh trong Rupa
        # Đọc mmap rupa nếu chưa có
        if rupa_mmap is None and os.path.exists(rupa_path):
            try:
                r_fd = os.open(rupa_path, os.O_RDWR)
                rupa_mmap = mmap.mmap(r_fd, MAP_W * MAP_H, mmap.MAP_SHARED, mmap.PROT_READ | mmap.PROT_WRITE)
                r_data = np.frombuffer(rupa_mmap, dtype=np.uint8).reshape((MAP_H, MAP_W))
                os.close(r_fd)
            except: pass

        if rupa_mmap is not None:
            total_ojas = int(np.sum(r_data))
            REFILL_THRESHOLD = 50000 
            if total_ojas < REFILL_THRESHOLD:
                PATCH_SIZE = MATRIX['GRAZING']['MEADOW_PATCH_SIZE']
                OJAS_MIN = MATRIX['GRAZING']['MEADOW_OJAS_MIN']
                OJAS_MAX = MATRIX['GRAZING']['MEADOW_OJAS_MAX']
                for _ in range(5):
                    rx = np.random.randint(PATCH_SIZE, MAP_W - PATCH_SIZE)
                    ry = np.random.randint(PATCH_SIZE, MAP_H - PATCH_SIZE)
                    ojas_val = np.random.randint(OJAS_MIN, OJAS_MAX + 1)
                    half = PATCH_SIZE // 2
                    r_data[ry-half:ry+half, rx-half:rx+half] = np.clip(
                        r_data[ry-half:ry+half, rx-half:rx+half].astype(np.int16) + ojas_val, 0, 255
                    ).astype(np.uint8)
                citta_logs.append(f"SAO BANG ROT: Ojas = {total_ojas}")
        
        # Gửi dữ liệu vào Mắt thần C++ (Chỉ gửi rupa_mask và grayscale)
        # B_channel (Mùi kiến) đã chuyển về C++, Python gửi mảng 0
        b_channel_stub = np.zeros_like(gray)
        rgb_int32 = cv2.merge([face_binary, gray, b_channel_stub]).astype(np.int32)
        if eye_process and eye_process.poll() is None:
            eye_process.stdin.write(rgb_int32.tobytes())
            eye_process.stdin.flush()
        
        # [EVO-42] Tái sinh mặt đất: C++ sẽ tự làm
        
        # Vẽ HUD và Logs
        hud = renderer.render(resized, membrane_rgba, water_data, citta_active_cells, citta_tension, citta_reserve, citta_size, citta_gen, citta_logs, current_input, debug_sobel, ch_food, ch_necro, ch_toxin, ch_ant, ch_water)
        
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
        
    vision.cleanup()
    if membrane_mmap:
        membrane_mmap.close()
    if rupa_mmap:
        rupa_mmap.close()
    cv2.destroyAllWindows()

if __name__ == "__main__":
    main()
