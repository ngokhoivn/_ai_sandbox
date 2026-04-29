import cv2
import subprocess
import threading
import numpy as np
import time
import sys
import os
import struct

# Tắt cảnh báo rác của OpenCV QT Font
os.environ["QT_LOGGING_RULES"] = "qt.qpa.fonts.warning=false"

import json

# Đọc SSOT Matrix
SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
ROOT_DIR = os.path.dirname(SCRIPT_DIR)
matrix_path = os.path.join(ROOT_DIR, 'samsara_matrix.json')

if not os.path.exists(matrix_path):
    print(f"LỖI CHÍ MẠNG: {matrix_path} không tồn tại!")
    sys.exit(1)

with open(matrix_path, 'r') as f:
    MATRIX = json.load(f)

AXIS_COUNT = MATRIX['TOPOLOGY']['AXIS_COUNT']
DRAWER_COUNT = MATRIX['TOPOLOGY']['DRAWER_COUNT']
PACKET_OFFSET_AXIS = MATRIX['TOPOLOGY']['PACKET_OFFSET_AXIS']
PACKET_OFFSET_DRAWER = PACKET_OFFSET_AXIS + AXIS_COUNT

# Mắt Thần (cakkhu_eye) PHẢI khởi động trước để tạo các file SHM (/dev/shm/citta_eye_bardo.bin)!
eye_path = os.path.join(ROOT_DIR, 'build', 'cakkhu_eye')
eye_process = None
if os.path.exists(eye_path):
    eye_process = subprocess.Popen([eye_path], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=False)

# Chờ Mắt Thần tạo xong thực thể vật lý (SHM)
time.sleep(0.5)

# Đảm bảo Bardo Cakkhu (Nơi chứa thân xác bầy kiến thật) tồn tại
cakkhu_bardo_path = '/dev/shm/bardo_cakkhu.bin'
if not os.path.exists(cakkhu_bardo_path):
    with open(cakkhu_bardo_path, 'wb') as f:
        f.write(b'\x00' * (6 * 1024 * 1024)) # 6MB for CakkhuStates

# Spawn Lõi CittaCore (f0)
f0_path = os.path.join(ROOT_DIR, 'build', 'f0')
if not os.path.exists(f0_path):
    print(f"LỖI CHÍ MẠNG: {f0_path} không tồn tại! Chạy AGNI.sh trước.")
    sys.exit(1)

f0_process = subprocess.Popen([f0_path], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=False)

citta_logs = []
current_input = ""
citta_tension = 0
citta_active_cells = 0

def f0_stdout_reader():
    global citta_tension, citta_active_cells, citta_logs
    while f0_process.poll() is None:
        frame = f0_process.stdout.read(32)  # [BYPASS_STDOUT] domain/opcode filter bên dưới (INV-MAYA-054)
        if not frame or len(frame) < 32:
            break
        
        # [GIẢI PHẪU 28/04/2026] CHỈ parse heartbeat packets (domain=160=PHEROMONE, opcode=161=HEARTBEAT)
        # Firewall packets (domain=137 etc) xen kẽ trên STDOUT → ghi đè active_cells=0 nếu parse mù
        PHEROMONE_DOMAIN = MATRIX['DOMAIN'].get('PHEROMONE', 160)
        HEARTBEAT_OPCODE = MATRIX['OPCODE'].get('PHEROMONE_HEARTBEAT', 161)
        if frame[0] != PHEROMONE_DOMAIN or frame[1] != HEARTBEAT_OPCODE:
            continue  # Bỏ qua non-heartbeat packets

        # Parse Pheromone frame (32 bytes)
        axes = []
        for i in range(AXIS_COUNT):
            val = frame[PACKET_OFFSET_AXIS + i]
            axes.append(val - 256 if val > 127 else val)
        
        tension = sum(abs(a) for a in axes)
        citta_tension = min(tension, 255)
        
        nuance_off = PACKET_OFFSET_DRAWER + DRAWER_COUNT
        if nuance_off + 3 <= 32:
            citta_active_cells = (frame[nuance_off+1] << 16) | (frame[nuance_off+2] << 8) | frame[nuance_off+3]

        # [DEBUG] In 5 frame đầu
        if not hasattr(f0_stdout_reader, '_dbg_count'):
            f0_stdout_reader._dbg_count = 0
        if f0_stdout_reader._dbg_count < 5:
            print(f"[DBG-PY] frame[0:4]={list(frame[:4])} nuance_off={nuance_off} "
                  f"raw=[{frame[nuance_off+1]},{frame[nuance_off+2]},{frame[nuance_off+3]}] "
                  f"cells={citta_active_cells} tension={citta_tension}", flush=True)
            f0_stdout_reader._dbg_count += 1

        if citta_tension > 200:
            citta_logs.append(f"[TENSION SIKHARA] {citta_tension}")
            if len(citta_logs) > 15: citta_logs.pop(0)

threading.Thread(target=f0_stdout_reader, daemon=True).start()

def eye_stdout_reader():
    if not eye_process: return
    while eye_process.poll() is None:
        line = eye_process.stdout.readline()
        if not line: break
        text = line.decode('utf-8', errors='ignore').strip()
        if text and "X =" not in text:
            citta_logs.append(text)
            if len(citta_logs) > 15:
                citta_logs.pop(0)

threading.Thread(target=eye_stdout_reader, daemon=True).start()

def peshana_crush(text_bytes):
    mardana = 0
    for byte in text_bytes:
        mardana ^= byte
        mardana = ((mardana << 3) | (mardana >> 5)) & 0xFF
    return mardana

CHECKSUM_OFFSET = MATRIX['TOPOLOGY']['CHECKSUM_OFFSET']  # = 31

def stamp_checksum(frame):
    """[TH-001] Dấu Ấn Tự Sinh: XOR bytes 0..30, ghi vào byte 31."""
    checksum = 0
    for i in range(CHECKSUM_OFFSET):
        checksum ^= frame[i]
    frame[CHECKSUM_OFFSET] = checksum

def build_text_frame(text):
    friction = peshana_crush(text.encode('utf-8'))
    frame = bytearray(32)
    frame[0] = MATRIX['DOMAIN'].get('VIKALPA', 0x50)
    frame[1] = MATRIX['OPCODE'].get('INJECT', 0x01)
    frame[PACKET_OFFSET_AXIS] = friction
    stamp_checksum(frame)
    return bytes(frame)

# [G9] inject_ojas_to_f0 ĐÃ BỊ XÓA — Mồi giả toàn cục.
# Ojas duy nhất hợp lệ: Pheromone Map spatial (Sobel/YOLO).

camera_source = sys.argv[1] if len(sys.argv) > 1 else 0

use_urllib = False
if isinstance(camera_source, str) and camera_source.startswith("http"):
    import urllib.request
    use_urllib = True
    print(f"\n[GATEWAY] Su dung URLLIB boc tach anh tho tu {camera_source}")
    cap = None
else:
    if isinstance(camera_source, str) and camera_source.isdigit():
        camera_source = int(camera_source)
    cap = cv2.VideoCapture(camera_source)

use_simulated = (not use_urllib) and (cap is None or not cap.isOpened())
if use_simulated:
    print("\n[GATEWAY] ⚠️ KHONG MO DUOC CAMERA GOC! CHUYEN SANG CHE DO GIA LAP...")
else:
    print("\n[GATEWAY] Mat da mo. Dang bom mau vao CittaCore...")

t_sim = 0
last_frame_gray = None
# [G9] shadow_ojas ĐÃ BỊ XÓA — Phục vụ cho mồi giả STDIN.

def main():
    global t_sim, last_frame_gray, current_input, use_simulated
    
    # [G7] Guard-First: Kiểm tra mediapipe có sẵn 1 lần duy nhất
    import importlib.util
    main._mp_available = importlib.util.find_spec("mediapipe") is not None
    if main._mp_available:
        print("[G7] MediaPipe detected. Multi-Queen landmark bridge ACTIVE.")
    else:
        print("[G7] MediaPipe not found. Fallback: blind scatter (single colony).")

    while True:
        frame = None
        if not use_simulated:
            if use_urllib:
                # [A50 - APOPTOSIS] Khong dung try/catch. Neu A10 chet, Citta phai hoc mau va chet theo!
                img_resp = urllib.request.urlopen(camera_source, timeout=2)
                imgnp = np.array(bytearray(img_resp.read()), dtype=np.uint8)
                frame_cap = cv2.imdecode(imgnp, -1)
                if frame_cap is not None:
                    # Xoay kép 180 độ (lật ngang + lật dọc) cho Samsung A10
                    frame_cap = cv2.flip(frame_cap, -1)
                    frame = cv2.resize(frame_cap, (800, 600))
                else:
                    pass # Chấp nhận rớt frame tạm thời, không khóa vĩnh viễn
            elif cap:
                ret, frame_cap = cap.read()
                if not ret:
                    pass # Chấp nhận rớt frame tạm thời, không khóa vĩnh viễn
                else:
                    frame_cap = cv2.flip(frame_cap, -1)
                    frame = cv2.resize(frame_cap, (800, 600))
                    
        if frame is None or use_simulated:
            frame = np.zeros((600, 800, 3), dtype=np.uint8)
            # [G9] Không có camera = Bóng tối. Sinh vật phải Ngủ đông (Q2).
            time.sleep(0.033)

        resized = cv2.resize(frame, (416, 416))

        # [G7] Maya Landmark Bridge: Ghi centroid vào SHM (1 lần/frame)
        # Guard-First: kiểm tra mediapipe có sẵn trước khi dùng
        if hasattr(main, '_mp_available') and main._mp_available and not use_simulated:
            if not hasattr(main, '_face_mesh'):
                import mediapipe as mp
                main._face_mesh = mp.solutions.face_mesh.FaceMesh(
                    static_image_mode=False, max_num_faces=1,
                    min_detection_confidence=0.5)
            results = main._face_mesh.process(cv2.cvtColor(resized, cv2.COLOR_BGR2RGB))
            if results.multi_face_landmarks:
                lm = results.multi_face_landmarks[0].landmark
                # 7 nhóm giác quan — Anti-Semantic: SHM chỉ chứa (x,y)
                GROUPS = [
                    [33, 133, 160, 159],    # eye_L
                    [362, 263, 387, 386],   # eye_R
                    [1, 2, 98, 327],        # nose
                    [13, 14, 78, 308],      # mouth
                    [10, 67, 297],          # forehead
                    [152, 175, 199],        # chin
                    [234, 454],             # ear
                ]
                centroids = []
                for grp in GROUPS:
                    cx = int(sum(lm[i].x for i in grp) / len(grp) * 416)
                    cy = int(sum(lm[i].y for i in grp) / len(grp) * 416)
                    cx = max(0, min(415, cx))
                    cy = max(0, min(415, cy))
                    centroids.append((cx, cy))
                with open('/dev/shm/queen_spawn.bin', 'wb') as f:
                    f.write(struct.pack('B', len(centroids)))
                    for x, y in centroids:
                        f.write(struct.pack('<HH', x, y))


        gray = cv2.cvtColor(resized, cv2.COLOR_BGR2GRAY)

        # [H31] Habituation: Trừ viền tĩnh TRƯỚC khi gửi vào cakkhu_eye
        # Viền không đổi (tĩnh) → similarity cao → attenuation cao → gray giảm
        # Viền mới (chớp mắt/cử động) → similarity thấp → giữ nguyên
        # Biến Rắn Mắt từ "ăn xác chết viền tĩnh" thành "săn mồi chuyển động"
        if last_frame_gray is not None:
            diff = cv2.absdiff(gray, last_frame_gray)
            similarity = np.subtract(np.uint8(255), diff, dtype=np.uint16).astype(np.uint8)
            attenuation = similarity >> 3  # HABITUATION_SHIFT = 3 (rupa_mandala.hpp:73)
            gray = cv2.subtract(gray, attenuation)

        last_frame_gray = gray.copy()

        # Rebuild RGB từ gray đã suy hao (cakkhu_eye chỉ cần Sobel = grayscale)
        rgb_hab = cv2.merge([gray, gray, gray])
        rgb = cv2.cvtColor(rgb_hab, cv2.COLOR_BGR2RGB)
        rgb_int32 = rgb.astype(np.int32)

        if eye_process and eye_process.poll() is None:
            eye_process.stdin.write(rgb_int32.tobytes())
            eye_process.stdin.flush()

        # Vẽ Bản đồ Mồi (Ojas) do Mắt Thần tiết ra (Màu Xanh nhạt)
        pheromone_path = '/dev/shm/citta_pheromone.bin'
        if os.path.exists(pheromone_path):
            with open(pheromone_path, 'rb') as f:
                map_bytes = f.read(173056)
                if len(map_bytes) == 173056:
                    ph_array = np.frombuffer(map_bytes, dtype=np.uint8).reshape((416, 416))
                    ph_resized = cv2.resize(ph_array, (800, 600), interpolation=cv2.INTER_NEAREST)
                    # Chồng phổ mồi (Ojas) lên khung hình thật với cường độ vừa phải
                    frame[:, :, 1] = np.clip(frame[:, :, 1].astype(np.int16) + (ph_resized >> 2), 0, 255).astype(np.uint8)

        # Vẽ BẦY KIẾN THẬT TỪ C++ CORE
        import struct
        cakkhu_bardo_path = '/dev/shm/bardo_cakkhu.bin'
        if citta_active_cells > 0 and os.path.exists(cakkhu_bardo_path):
            bytes_to_read = citta_active_cells * 6
            if os.path.getsize(cakkhu_bardo_path) >= bytes_to_read:
                with open(cakkhu_bardo_path, 'rb') as f:
                    # Mỗi cell là CakkhuState (6 bytes: x(2), y(2), mass(2))
                    cell_data = f.read(bytes_to_read)
                    for i in range(citta_active_cells):
                        offset = i * 6
                        if offset + 6 <= len(cell_data):
                            cx, cy, mass = struct.unpack('<HHh', cell_data[offset:offset+6])
                            if mass != 0:
                                # Tọa độ map là 416x416, màn hình là 800x600
                                screen_x = int(cx * 800 / 416)
                                screen_y = int(cy * 600 / 416)
                                if 0 <= screen_x < 800 and 0 <= screen_y < 600:
                                    if i == 0:
                                        # [AIP₅] Ong Chúa (Queen) - Màu tím, to và có nhãn
                                        cv2.circle(frame, (screen_x, screen_y), 5, (255, 0, 255), -1)
                                        cv2.putText(frame, "QUEEN", (screen_x-15, screen_y-10), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 0, 255), 1)
                                    else:
                                        # Ong Thợ (Worker) - Đỏ (Khỏe), Vàng (Đau/Sẹo)
                                        color = (0, 0, 255) if mass > 0 else (0, 255, 255)
                                        cv2.circle(frame, (screen_x, screen_y), 2, color, -1)

        hud = np.zeros((600, 1100, 3), dtype=np.uint8)
        hud[0:600, 0:800] = frame

        cv2.putText(hud, "=== CITTA STATS ===", (820, 30), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 255), 2)
        cv2.putText(hud, f"Kien C++: {citta_active_cells:,} hat", (820, 60), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)
        cv2.putText(hud, f"Luc Cang: {citta_tension}", (820, 90), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 0, 255) if citta_tension > 50 else (0, 255, 0), 1)

        cv2.putText(hud, "=== KARMA LOGS ===", (820, 130), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 255), 2)
        y_offset = 160
        for log in citta_logs[-15:]:
            display_log = log[:35] + ".." if len(log) > 35 else log
            cv2.putText(hud, display_log, (820, y_offset), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (200, 200, 200), 1)
            y_offset += 20

        cv2.rectangle(hud, (810, 540), (1090, 590), (30, 30, 30), -1)
        cv2.putText(hud, "[TAT RAC]:", (820, 560), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 255), 1)
        cv2.putText(hud, f"{current_input}_", (820, 580), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 0, 255), 2)

        cv2.imshow('Citta HUD (Kho Hanh)', hud)
        key = cv2.waitKey(1) & 0xFF
        if key == 27 or key == ord('`'):
            break
        elif key == ord('c'):
            filename = f"citta_capture_{int(time.time())}.jpg"
            cv2.imwrite(filename, frame)
            citta_logs.append(f"DA CHUP ANH: {filename}")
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

if __name__ == "__main__":
    if f0_process.poll() is None:
        main()
    f0_process.terminate()
    if eye_process: eye_process.terminate()
    cv2.destroyAllWindows()
