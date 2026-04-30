import cv2
import subprocess
import threading
import numpy as np
import time
import sys
import os
import struct
import importlib.util

# ════════════════════════════════════════════════════════════════
# [G9] Bản Đồ Ngư Trường — Quét pheromone map tìm đỉnh sáng
# Số Queen = số đỉnh cục bộ (emergent, không hardcode)
# ZONE_SIZE = 2 × scatter_radius (dẫn xuất từ cakkhu_stub.c:122)
# ════════════════════════════════════════════════════════════════
SCATTER_RADIUS = 30
ZONE_SIZE = 2 * SCATTER_RADIUS  # = 60
MAP_WIDTH = 416
FISHING_GRID = MAP_WIDTH // ZONE_SIZE  # = 6
ZENO_THRESHOLD = 63

def scan_fishing_zones(pheromone_flat):
    """Quét bản đồ pheromone 416×416, trả về danh sách tọa độ đỉnh sáng."""
    zone_avg = [[0]*FISHING_GRID for _ in range(FISHING_GRID)]
    
    # Bước 1: Tính trung bình sáng mỗi ô (dùng numpy cho tốc độ)
    ph = np.frombuffer(pheromone_flat, dtype=np.uint8).reshape((MAP_WIDTH, MAP_WIDTH))
    for zy in range(FISHING_GRID):
        for zx in range(FISHING_GRID):
            block = ph[zy*ZONE_SIZE:(zy+1)*ZONE_SIZE, zx*ZONE_SIZE:(zx+1)*ZONE_SIZE]
            zone_avg[zy][zx] = int(block.mean())
    
    # Bước 2: Tìm đỉnh cục bộ (sáng hơn 4 ô lân cận VÀ vượt ngưỡng ZENO)
    queens = []
    for zy in range(FISHING_GRID):
        for zx in range(FISHING_GRID):
            val = zone_avg[zy][zx]
            if val < ZENO_THRESHOLD:
                continue
            up    = zone_avg[zy-1][zx] if zy > 0 else 0
            down  = zone_avg[zy+1][zx] if zy < FISHING_GRID-1 else 0
            left  = zone_avg[zy][zx-1] if zx > 0 else 0
            right = zone_avg[zy][zx+1] if zx < FISHING_GRID-1 else 0
            if val >= up and val >= down and val >= left and val >= right:
                cx = zx * ZONE_SIZE + ZONE_SIZE // 2
                cy = zy * ZONE_SIZE + ZONE_SIZE // 2
                queens.append((cx, cy))
    
    return queens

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

# [SB-A] Bảng đối chiếu Tọa độ Đạo đức tĩnh (O(1) Array)
_f0_stdout_reader_init = True
AXIS_COUNT = 7  # Cập nhật từ 5 lên 7 theo rupa_mandala.hpp
DRAWER_COUNT = 6
PACKET_OFFSET_AXIS = MATRIX['TOPOLOGY'].get('PACKET_OFFSET_AXIS', 2)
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

# ── [R1-FIX] PRE-SCAN: Spawn Queen trên Atlas Gương Mặt ──
# Chụp 1 frame, detect mặt bằng MediaPipe, ghi queen_spawn.bin TRƯỚC khi F0 boot
# Luật: CẤM try/except. Kiểm tra trước bằng guard conditions.
_pre_spawn_done = False
if not use_simulated:
    _pre_frame = None
    if use_urllib:
        _resp = urllib.request.urlopen(camera_source, timeout=2)
        _imgnp = np.array(bytearray(_resp.read()), dtype=np.uint8)
        _fc = cv2.imdecode(_imgnp, -1)
        if _fc is not None:
            _fc = cv2.flip(_fc, -1)
            _pre_frame = cv2.resize(_fc, (416, 416))
    elif cap and cap.isOpened():
        _ret, _fc = cap.read()
        if _ret and _fc is not None:
            _fc = cv2.flip(_fc, -1)
            _pre_frame = cv2.resize(_fc, (416, 416))

    _mp_spec = importlib.util.find_spec("mediapipe")
    if _pre_frame is not None and _mp_spec is not None:
        import mediapipe as mp
        _fm = mp.solutions.face_mesh.FaceMesh(
            static_image_mode=True, max_num_faces=5,
            min_detection_confidence=0.3)
        _res = _fm.process(cv2.cvtColor(_pre_frame, cv2.COLOR_BGR2RGB))
        if _res.multi_face_landmarks:
            _queens = []
            for _fl in _res.multi_face_landmarks:
                _pts = []
                for _lm in _fl.landmark:
                    _px = int(_lm.x * 416)
                    _py = int(_lm.y * 416)
                    _pts.append((_px, _py))
                _cx = sum(p[0] for p in _pts) // len(_pts)
                _cy = sum(p[1] for p in _pts) // len(_pts)
                _queens.append((_cx, _cy))
            if len(_queens) > 0:
                with open('/dev/shm/queen_spawn.bin', 'wb') as _f:
                    _f.write(struct.pack('B', len(_queens)))
                    for _qx, _qy in _queens:
                        _f.write(struct.pack('<HH', _qx, _qy))
                _pre_spawn_done = True
                print(f"[R1-FIX] Pre-scan: {len(_queens)} Queen(s) trên Atlas Gương Mặt: {_queens}")
        _fm.close()

if not _pre_spawn_done:
    print("[R1-FIX] Không detect được mặt. Queen fallback tâm bản đồ (208,208).")
    with open('/dev/shm/queen_spawn.bin', 'wb') as _f:
        _f.write(struct.pack('B', 1))
        _f.write(struct.pack('<HH', 208, 208))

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

        # [DEBUG] In liên tục
        q_reserve = frame[21] if len(frame) > 22 else 0
        q_tension_phys = frame[22] if len(frame) > 22 else 0
        q_d0 = frame[PACKET_OFFSET_DRAWER] if len(frame) > PACKET_OFFSET_DRAWER else 0
        
        if not hasattr(f0_stdout_reader, '_dbg_tick'):
            f0_stdout_reader._dbg_tick = 0
            
        f0_stdout_reader._dbg_tick += 1
        if f0_stdout_reader._dbg_tick % 10 == 0:
            print(f"[DBG-PY] Cells={citta_active_cells} | 5D_Tension={citta_tension} | "
                  f"Ojas_d0={q_d0} | Reserve={q_reserve} | Phys_Tension={q_tension_phys}", flush=True)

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

# [DEPRECATED] inject_ojas_to_f0 — đã xóa hàm, chỉ còn comment xác nhận. Xóa block này.
# [DEPRECATED] Ojas duy nhất hợp lệ: Pheromone Map spatial (Sobel/YOLO).


t_sim = 0
last_frame_gray = None

# [DEPRECATED] shadow_ojas — đã xóa biến, chỉ còn comment xác nhận. Xóa dòng này.

def main():
    global t_sim, last_frame_gray, current_input, use_simulated
    
    main.active_segments = 1  # [DEPRECATED] Hardcode = 1. Phải đọc từ queen_spawn.bin byte[0] sau khi boot.
    # [G9v2] MediaPipe = Đèn Chiếu Khuôn Mặt (không ép Queen position)
    import importlib.util
    main._mp_available = importlib.util.find_spec("mediapipe") is not None
    if main._mp_available:
        print("[G9v2] MediaPipe detected. Face Spotlight ACTIVE.")
    else:
        print("[G9v2] MediaPipe not found. Blind mode (no face spotlight).")
    # [DEPRECATED] print("[G9v2] Fishing Zone Queen scanner ACTIVE.")  # Scanner đang gây Queen desync, không phải tính năng.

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

        # [DEPRECATED] Block scan_fishing_zones() RUNTIME — VI PHẠM KIẾN TRÚC:
        # Ghi đè queen_spawn.bin sau khi C++ đã lock active_segments lúc boot.
        # Python desync với C++ → Queen Jumping Bug.
        # Xóa block này sau khi xác nhận nirvana ổn định.
        # pheromone_path_g9 = '/dev/shm/citta_pheromone.bin'
        # if os.path.exists(pheromone_path_g9) and not use_simulated and os.path.getsize(pheromone_path_g9) >= MAP_WIDTH * MAP_WIDTH:
        #     with open(pheromone_path_g9, 'rb') as f:
        #         ph_bytes = f.read(MAP_WIDTH * MAP_WIDTH)
        #     if len(ph_bytes) == MAP_WIDTH * MAP_WIDTH:
        #         queens = scan_fishing_zones(ph_bytes)
        #         if len(queens) > 0:
        #             with open('/dev/shm/queen_spawn.bin', 'wb') as f:  # GHI ĐÈ BOOT ASSET!
        #                 f.write(struct.pack('B', len(queens)))
        #                 for x, y in queens:
        #                     f.write(struct.pack('<HH', x, y))
        #             main.active_segments = len(queens)  # LỆCH VỚI C++!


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

        face_mask = np.zeros_like(gray)
        # [G9v2] MediaPipe Đèn Chiếu: Tăng sáng vùng khuôn mặt trên gray
        # MediaPipe phát hiện mặt → vẽ convex hull → tăng sáng vùng đó
        # Đàn kiến sẽ tự bò về vùng sáng (A45: chỉ cường độ, không ngữ nghĩa)
        if hasattr(main, '_mp_available') and main._mp_available and not use_simulated:
            if not hasattr(main, '_face_mesh'):
                import mediapipe as mp
                main._face_mesh = mp.solutions.face_mesh.FaceMesh(
                    static_image_mode=False, max_num_faces=5,
                    min_detection_confidence=0.5)
            face_results = main._face_mesh.process(cv2.cvtColor(resized, cv2.COLOR_BGR2RGB))
            if face_results.multi_face_landmarks:
                mp_drawing = mp.solutions.drawing_utils
                mp_drawing_styles = mp.solutions.drawing_styles
                for face_lm in face_results.multi_face_landmarks:
                    # Vẽ Debug Lưới Lên HUD
                    mp_drawing.draw_landmarks(
                        image=frame,
                        landmark_list=face_lm,
                        connections=mp.solutions.face_mesh.FACEMESH_TESSELATION,
                        landmark_drawing_spec=None,
                        connection_drawing_spec=mp_drawing_styles.get_default_face_mesh_tesselation_style())
                    
                    # Lấy convex hull từ tất cả landmarks → vùng mặt
                    pts = []
                    for lm in face_lm.landmark:
                        px = int(lm.x * 416)
                        py = int(lm.y * 416)
                        px = max(0, min(415, px))
                        py = max(0, min(415, py))
                        pts.append([px, py])
                    hull = cv2.convexHull(np.array(pts))
                    # [SB-A] Atlas Terrain: Đồi Gradient thay mặt phẳng
                    # DistanceTransform tạo chóp nhọn tại tâm khuôn mặt
                    # Đảm bảo KHÔNG có vùng phẳng → Queen luôn cảm nhận gradient (A34) và leo đồi
                    local_face_mask = np.zeros_like(gray)
                    cv2.fillConvexPoly(local_face_mask, hull, 255)
                    dist = cv2.distanceTransform(local_face_mask, cv2.DIST_L2, 5)
                    cv2.normalize(dist, local_face_mask, 0, 180, cv2.NORM_MINMAX, dtype=cv2.CV_8U)
                    face_mask = cv2.add(face_mask, local_face_mask)

        # Truyền 2 luồng cảm giác tách biệt cho C++:
        # R = face_mask (Địa hình tĩnh - đồi núi)
        # G = gray (Chuyển động có habituation)
        # B = 0
        b_channel = np.zeros_like(gray)
        rgb_int32 = cv2.merge([face_mask, gray, b_channel]).astype(np.int32)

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
                                    seg_size = citta_active_cells // main.active_segments if getattr(main, 'active_segments', 1) > 0 else citta_active_cells
                                    is_queen = (seg_size > 0 and i % seg_size == 0 and i // seg_size < getattr(main, 'active_segments', 1))
                                    if is_queen:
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
