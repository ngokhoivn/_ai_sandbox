import cv2
import subprocess
import threading
import numpy as np
import time
import sys
import os
import struct
import importlib.util
import json

ROOT_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
with open(os.path.join(ROOT_DIR, 'samsara_matrix.json'), 'r') as f:
    MATRIX = json.load(f)

# ════════════════════════════════════════════════════════════════
# [G9] Bản Đồ Ngư Trường — Quét pheromone map tìm đỉnh sáng
# Số Queen = số đỉnh cục bộ (emergent, không hardcode)
# ZONE_SIZE = 2 × scatter_radius (dẫn xuất từ cakkhu_stub.c:122)
# ════════════════════════════════════════════════════════════════
SCATTER_RADIUS = 30
ZONE_SIZE = 2 * SCATTER_RADIUS  # = 60

MAP_W = MATRIX['BARDO']['CAKKHU_W']
MAP_H = MATRIX['BARDO']['CAKKHU_H']
HUD_W = MATRIX['BARDO']['HUD_W']
HUD_H = MATRIX['BARDO']['HUD_H']
STRUCT_SIZE = MATRIX['BARDO']['CAKKHU_STRUCT_SIZE']
PHEROMONE_SIZE = MAP_W * MAP_H

FISHING_GRID = MAP_W // ZONE_SIZE  # = 6
ZENO_THRESHOLD = 63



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

PHEROMONE_EMISSION_RATE = float(MATRIX['BARDO']['PHEROMONE_EMISSION_RATE'])
PHEROMONE_BLUR_KERNEL = int(MATRIX['BARDO']['PHEROMONE_BLUR_KERNEL'])
BRIGHTNESS_ATTENUATION_SHIFT = int(MATRIX['BARDO']['BRIGHTNESS_ATTENUATION_SHIFT'])

# Mắt Thần (cakkhu_eye) PHẢI khởi động trước để tạo các file SHM (/dev/shm/citta_eye_bardo.bin)!
eye_path = os.path.join(ROOT_DIR, 'build', 'cakkhu_eye')
eye_process = None
if os.path.exists(eye_path):
    eye_process = subprocess.Popen([eye_path], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=False)

# Chờ Mắt Thần tạo xong thực thể vật lý (SHM)
time.sleep(0.5)

# Đảm bảo Bardo Cakkhu (Nơi chứa thân xác bầy kiến thật) tồn tại
cakkhu_bardo_path = '/dev/shm/citta_alaya.bin'
if not os.path.exists(cakkhu_bardo_path):
    with open(cakkhu_bardo_path, 'wb') as f:
        f.write(b'\x00' * (STRUCT_SIZE * 1024 * 1024)) # 6MB/8MB for CakkhuStates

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
            _pre_frame = cv2.resize(_fc, (MAP_W, MAP_H))
    elif cap and cap.isOpened():
        _ret, _fc = cap.read()
        if _ret and _fc is not None:
            _fc = cv2.flip(_fc, -1)
            _pre_frame = cv2.resize(_fc, (MAP_W, MAP_H))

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
                    _px = int(_lm.x * MAP_W)
                    _py = int(_lm.y * MAP_H)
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
        _f.write(struct.pack('<HH', MAP_W//2, MAP_H//2))

# Spawn Lõi CittaCore (f0)
f0_path = os.path.join(ROOT_DIR, 'build', 'f0')
if not os.path.exists(f0_path):
    print(f"LỖI CHÍ MẠNG: {f0_path} không tồn tại! Chạy AGNI.sh trước.")
    sys.exit(1)

f0_process = subprocess.Popen([f0_path], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=False, preexec_fn=os.setpgrp)

citta_logs = []
current_input = ""
citta_tension = 0
citta_active_cells = 0

def parse_hex_or_int(val):
    return int(val, 16) if isinstance(val, str) and val.startswith("0x") else int(val)

GATEWAY_EMIT = parse_hex_or_int(MATRIX['OPCODE'].get('GATEWAY_EMIT', '0x55'))
TELEMETRY_TENSION = parse_hex_or_int(MATRIX['OPCODE'].get('TELEMETRY_TENSION', '0x56'))

def f0_stdout_reader():
    global citta_tension, citta_active_cells, citta_logs
    while f0_process.poll() is None:
        frame = f0_process.stdout.read(32)  # [BYPASS_STDOUT] domain/opcode filter bên dưới (INV-MAYA-054)
        if not frame or len(frame) < 32:
            break
        
        # [GIẢI PHẪU 28/04/2026] CHỈ parse heartbeat packets (domain=0x55, opcode=0x56)
        # Bỏ qua firewall packets xen kẽ
        if frame[0] != GATEWAY_EMIT or frame[1] != TELEMETRY_TENSION:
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

t_sim = 0
last_frame_gray = None

def main():
    global t_sim, last_frame_gray, current_input, use_simulated
    
    # [FIX-ROUND-8] Đọc boot_active_segments đúng 1 lần từ SHM
    main.active_segments = 1
    if os.path.exists('/dev/shm/queen_spawn.bin'):
        with open('/dev/shm/queen_spawn.bin', 'rb') as f:
            b = f.read(1)
            if b: main.active_segments = b[0]

    # [G9v2] MediaPipe = Đèn Chiếu Khuôn Mặt (không ép Queen position)
    import importlib.util
    main._mp_available = importlib.util.find_spec("mediapipe") is not None
    if main._mp_available:
        print("[G9v2] MediaPipe detected. Face Spotlight ACTIVE.")
    else:
        print("[G9v2] MediaPipe not found. Blind mode (no face spotlight).")

    while True:
        frame = None
        if not use_simulated:
            if use_urllib:
                # [A50 - APOPTOSIS] Khong dung try/catch. Neu A10 chet, Citta phai hoc mau va chet theo!
                img_resp = urllib.request.urlopen(camera_source, timeout=2)
                imgnp = np.array(bytearray(img_resp.read()), dtype=np.uint8)
                if imgnp.size > 0:
                    frame_cap = cv2.imdecode(imgnp, -1)
                else:
                    frame_cap = None
                if frame_cap is not None:
                    # Xoay kép 180 độ (lật ngang + lật dọc) cho Samsung A10
                    frame_cap = cv2.flip(frame_cap, -1)
                    
                    # Zoom x2 (Crop center)
                    h, w = frame_cap.shape[:2]
                    crop_h, crop_w = h // 2, w // 2
                    sy, sx = (h - crop_h) // 2, (w - crop_w) // 2
                    frame_cap = frame_cap[sy:sy+crop_h, sx:sx+crop_w]
                    
                    frame = cv2.resize(frame_cap, (HUD_W, HUD_H))
                else:
                    pass # Chấp nhận rớt frame tạm thời, không khóa vĩnh viễn
            elif cap:
                ret, frame_cap = cap.read()
                if not ret:
                    pass # Chấp nhận rớt frame tạm thời, không khóa vĩnh viễn
                else:
                    frame_cap = cv2.flip(frame_cap, -1)
                    
                    # Zoom x2 (Crop center)
                    h, w = frame_cap.shape[:2]
                    crop_h, crop_w = h // 2, w // 2
                    sy, sx = (h - crop_h) // 2, (w - crop_w) // 2
                    frame_cap = frame_cap[sy:sy+crop_h, sx:sx+crop_w]
                    
                    frame = cv2.resize(frame_cap, (HUD_W, HUD_H))
                    
        if frame is None or use_simulated:
            frame = np.zeros((HUD_H, HUD_W, 3), dtype=np.uint8)
            # [G9] Không có camera = Bóng tối. Sinh vật phải Ngủ đông (Q2).
            time.sleep(0.033)

        resized = cv2.resize(frame, (MAP_W, MAP_H))

        # [G9] Bản Đồ Ngư Trường - ĐÃ BỊ XÓA (tránh ghi đè SHM runtime gây Queen Jumping Bug)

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
                        px = int(lm.x * MAP_W)
                        py = int(lm.y * MAP_H)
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

        # R = face_mask (Địa hình tĩnh - đồi núi)
        # G = gray (Chuyển động có habituation)
        # B = Pheromone (Mật độ kiến khuếch tán) + Ánh sáng gốc
        
        ant_density = np.zeros((MAP_H, MAP_W), dtype=np.float32)
        cakkhu_bardo_path = '/dev/shm/citta_alaya.bin'
        if citta_active_cells > 0 and os.path.exists(cakkhu_bardo_path):
            bytes_to_read = citta_active_cells * STRUCT_SIZE
            alive_count = 0  # [FIX] Đếm số kiến còn sống thực tế
            if os.path.getsize(cakkhu_bardo_path) >= bytes_to_read:
                with open(cakkhu_bardo_path, 'rb') as f:
                    cell_data = f.read(bytes_to_read)
                    for i in range(citta_active_cells):
                        offset = i * STRUCT_SIZE
                        if offset + STRUCT_SIZE <= len(cell_data):
                            cx, cy, mass, is_queen, _pad = struct.unpack('<HHhBB', cell_data[offset:offset+STRUCT_SIZE])
                            if mass != 0:
                                alive_count += 1
                                if 0 <= cx < MAP_W and 0 <= cy < MAP_H:
                                    ant_density[cy, cx] += PHEROMONE_EMISSION_RATE

        pheromone_blurred = cv2.GaussianBlur(ant_density, (PHEROMONE_BLUR_KERNEL, PHEROMONE_BLUR_KERNEL), 0)
        
        # [SB-A] Kênh B: Pheromone THUẦN KHIẾT (mùi đồng loại). CẤM trộn raw_gray (F1).
        b_channel = np.clip(pheromone_blurred, 0, 255).astype(np.uint8)
        
        # [SB-A] Kênh R: face_mask NHỊ PHÂN (0/255) — chỉ dạy học, KHÔNG phải Ojas (F2).
        face_binary = (face_mask > 0).astype(np.uint8) * 255
        
        rgb_int32 = cv2.merge([face_binary, gray, b_channel]).astype(np.int32)

        if eye_process and eye_process.poll() is None:
            eye_process.stdin.write(rgb_int32.tobytes())
            eye_process.stdin.flush()

        # Vẽ Bản đồ Mồi (Ojas) do Mắt Thần tiết ra (Màu Xanh nhạt)
        pheromone_path = '/dev/shm/citta_pheromone.bin'
        ojas_path = '/dev/shm/citta_ojas.bin'
        if os.path.exists(pheromone_path):
            with open(pheromone_path, 'rb') as f:
                map_bytes = f.read(PHEROMONE_SIZE)
                if len(map_bytes) == PHEROMONE_SIZE:
                    ph_array = np.frombuffer(map_bytes, dtype=np.uint8).reshape((MAP_H, MAP_W))
                    ph_ant_resized = cv2.resize(ph_array, (HUD_W, HUD_H), interpolation=cv2.INTER_NEAREST)
                    frame[:, :, 0] = np.clip((frame[:, :, 0] >> 2).astype(np.int16) + ph_ant_resized, 0, 255).astype(np.uint8) # Mùi kiến -> BLUE

        if os.path.exists(ojas_path):
            with open(ojas_path, 'rb') as f:
                ojas_bytes = f.read(PHEROMONE_SIZE)
                if len(ojas_bytes) == PHEROMONE_SIZE:
                    ojas_array = np.frombuffer(ojas_bytes, dtype=np.uint8).reshape((MAP_H, MAP_W))
                    ojas_resized = cv2.resize(ojas_array, (HUD_W, HUD_H), interpolation=cv2.INTER_NEAREST)
                    frame[:, :, 2] = frame[:, :, 2] >> 2 # Kênh Red tối đi
                    frame[:, :, 1] = np.clip((frame[:, :, 1] >> 2).astype(np.int16) + ojas_resized, 0, 255).astype(np.uint8) # Thức ăn thuần -> GREEN

        # [EVO-42] Tái sinh Grazing Pressure (mỗi frame camera)
        grazing_path = '/dev/shm/citta_grazing.bin'
        if os.path.exists(grazing_path):
            with open(grazing_path, 'r+b') as f:
                g_buf = bytearray(f.read(PHEROMONE_SIZE))
                if len(g_buf) == PHEROMONE_SIZE:
                    g_arr = np.frombuffer(g_buf, dtype=np.uint8).copy()
                    # Tái sinh: giảm áp lực ở khắp nơi
                    regen_rate = MATRIX.get('GRAZING', {}).get('GRAZING_REGEN_RATE', 1)
                    regen = np.clip(g_arr.astype(np.int16) - regen_rate, 0, 255).astype(np.uint8)
                    f.seek(0)
                    f.write(regen.tobytes())
                    
                    # Vẽ HUD màu đỏ cho Vùng Độc (Grazing cao)
                    grazing_resized = cv2.resize(regen.reshape((MAP_H, MAP_W)), (HUD_W, HUD_H), interpolation=cv2.INTER_NEAREST)
                    frame[:, :, 2] = np.clip(frame[:, :, 2].astype(np.int16) + grazing_resized, 0, 255).astype(np.uint8)

        # Vẽ BẦY KIẾN THẬT TỪ C++ CORE
        cakkhu_bardo_path = '/dev/shm/citta_alaya.bin'
        if citta_active_cells > 0 and os.path.exists(cakkhu_bardo_path):
            bytes_to_read = citta_active_cells * STRUCT_SIZE
            if os.path.getsize(cakkhu_bardo_path) >= bytes_to_read:
                with open(cakkhu_bardo_path, 'rb') as f:
                    cell_data = f.read(bytes_to_read)
                    for i in range(citta_active_cells):
                        offset = i * STRUCT_SIZE
                        if offset + STRUCT_SIZE <= len(cell_data):
                            cx, cy, mass, is_queen, _pad = struct.unpack('<HHhBB', cell_data[offset:offset+STRUCT_SIZE])
                            if mass != 0:
                                alive_count += 1
                                screen_x = int(cx * HUD_W / MAP_W)
                                screen_y = int(cy * HUD_H / MAP_H)
                                if 0 <= screen_x < HUD_W and 0 <= screen_y < HUD_H:
                                    if is_queen >= 2:
                                        # [AIP₅] Nữ Hoàng 5 Chiều - Màu tím, to và có nhãn
                                        cv2.circle(frame, (screen_x, screen_y), 5, (255, 0, 255), -1)
                                        cv2.putText(frame, "QUEEN 5D", (screen_x-15, screen_y-10), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 0, 255), 1)
                                    else:
                                        # Toàn bộ ong thợ (kể cả mang thai hay bị sẹo) đều là chấm đỏ li ti
                                        cv2.circle(frame, (screen_x, screen_y), 1, (0, 0, 255), -1)

        hud = np.zeros((HUD_H, 1100, 3), dtype=np.uint8)
        
        # [DEBUG] Lớp Sobel Edge — Hiển thị viền cạnh mà kiến coi là Thức Ăn
        if getattr(main, '_debug_sobel', False):
            debug_gray = cv2.cvtColor(resized, cv2.COLOR_BGR2GRAY)
            sobel_x = cv2.Sobel(debug_gray, cv2.CV_16S, 1, 0, ksize=3)
            sobel_y = cv2.Sobel(debug_gray, cv2.CV_16S, 0, 1, ksize=3)
            sobel_mag = cv2.convertScaleAbs(sobel_x) + cv2.convertScaleAbs(sobel_y)
            sobel_resized = cv2.resize(sobel_mag, (HUD_W, HUD_H), interpolation=cv2.INTER_NEAREST)
            # Phủ viền xanh lá lên frame (chỉ phần viền có cường độ > 20)
            edge_mask = sobel_resized > 20
            frame[edge_mask, 1] = np.clip(frame[edge_mask, 1].astype(np.int16) + sobel_resized[edge_mask] // 2, 0, 255).astype(np.uint8)
            cv2.putText(frame, "[SOBEL DEBUG ON]", (10, 30), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 0), 2)
        
        hud[0:HUD_H, 0:HUD_W] = frame

        cv2.putText(hud, "=== CITTA STATS ===", (820, 30), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 255), 2)
        
        # Fallback if alive_count is not defined
        if 'alive_count' not in locals():
            alive_count = citta_active_cells
            
        cv2.putText(hud, f"Kien C++: {alive_count:,} hat", (820, 60), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)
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
            os.makedirs("state/snapshots", exist_ok=True)
            filename = f"state/snapshots/citta_capture_{int(time.time())}.jpg"
            cv2.imwrite(filename, frame)
            citta_logs.append(f"DA CHUP ANH: {filename}")
        elif key == ord('s'):
            main._debug_sobel = not getattr(main, '_debug_sobel', False)
            citta_logs.append(f"SOBEL DEBUG: {'ON' if main._debug_sobel else 'OFF'}")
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

import atexit
import signal

def cleanup_on_exit():
    # [GRACEFUL SHUTDOWN] Bơm thuốc độc 0xFF trước khi giết
    if f0_process.poll() is None:
        poison_pill = bytes([0xFF, 0x00, 0x00, 0x00])
        f0_process.stdin.write(poison_pill)
        f0_process.stdin.flush()
        import time
        time.sleep(0.1)  # Chờ C++ ghi EEPROM (100ms)
    if f0_process.poll() is None:
        f0_process.terminate()  # Backup kill nếu C++ không tự chết
    if eye_process: eye_process.terminate()

atexit.register(cleanup_on_exit)

def signal_handler(signum, frame):
    cleanup_on_exit()
    import sys
    sys.exit(0)

signal.signal(signal.SIGINT, signal_handler)
signal.signal(signal.SIGTERM, signal_handler)

if __name__ == "__main__":
    if f0_process.poll() is None:
        main()
    cv2.destroyAllWindows()
