import cv2
import subprocess
import threading
import asyncio
import websockets
import json
import re
import numpy as np

# Khởi chạy Lõi Nhục Thể
citta_process = subprocess.Popen(
    ['./build/cakkhu_eye'],
    stdin=subprocess.PIPE,
    stdout=subprocess.PIPE,
    text=False
)

pheromone_x = 0
pheromone_y = 0
pheromone_map_hex = ""

# Tuyến 1: Lắng nghe Tiếng Ré của Lõi (STDOUT)
def citta_stdout_reader():
    global pheromone_x, pheromone_y, pheromone_map_hex
    for line in iter(citta_process.stdout.readline, b''):
        text = line.decode('utf-8', errors='ignore')
        print(text, end='')
        match = re.search(r'X = (\d+), Y = (\d+)', text)
        if match:
            pheromone_x = int(match.group(1))
            pheromone_y = int(match.group(2))

threading.Thread(target=citta_stdout_reader, daemon=True).start()

# Tuyến 2: WebSocket đẩy Pheromone lên WebGL
async def ws_handler(websocket):
    global pheromone_map_hex
    while True:
        try:
            with open('/dev/shm/citta_pheromone.bin', 'rb') as f:
                map_bytes = f.read()
                pheromone_map_hex = map_bytes.hex()
        except FileNotFoundError:
            pheromone_map_hex = ""
        await websocket.send(json.dumps({'x': pheromone_x, 'y': pheromone_y, 'map_hex': pheromone_map_hex}))
        await asyncio.sleep(0.02)  # 50Hz

async def start_ws():
    async with websockets.serve(ws_handler, "127.0.0.1", 8765):
        await asyncio.Future()

threading.Thread(target=lambda: asyncio.run(start_ws()), daemon=True).start()

import sys
camera_source = sys.argv[1] if len(sys.argv) > 1 else 0

import urllib.request
import numpy as np

# Tuyến 3: Bơm Máu Nhục Thể (OpenCV -> C++ STDIN)
cap = None
mjpeg_stream = None
mjpeg_bytes = b''

if isinstance(camera_source, str) and camera_source.startswith('http'):
    print(f"\n[GATEWAY] Dung urllib bóc tách MJPEG truc tiep tu IP: {camera_source}")
    try:
        mjpeg_stream = urllib.request.urlopen(camera_source, timeout=5)
    except Exception as e:
        print(f"\n[GATEWAY] ⚠️ KHONG THE KET NOI DEN HTTP IP: {e}")
else:
    cap = cv2.VideoCapture(camera_source)

use_simulated = (mjpeg_stream is None) and (cap is None or not cap.isOpened())
if use_simulated:
    print("\n[GATEWAY] ⚠️ KHONG MO DUOC CAMERA GOC! CHUYEN SANG CHE DO GIA LAP (HINH TRON SO 8)...")
else:
    print("\n[GATEWAY] Mat da mo voi Camera That. Dang bom mau vao CittaCore...")

t_sim = 0
import time
import json

last_frame_gray = None
# [S6] Habituation: Bóng ký ức Ojas tick trước (tầng Maya)
# A45: Lõi mù chữ — Habituation CẤM nằm trong Lõi Citta
# Anti-Semantic: Chỉ so sánh giá trị số (0-255), không ngữ nghĩa
# INV-MAYA-EC: Hàm thuần, không feedback từ Lõi
maya_shadow_ojas = 0

while True:
    frame = None
    if not use_simulated:
        if mjpeg_stream:
            # Bóc tách từng frame JPEG từ luồng MJPEG
            try:
                chunk = mjpeg_stream.read(8192)
                if not chunk:
                    raise Exception("Stream closed")
                mjpeg_bytes += chunk
                a = mjpeg_bytes.find(b'\xff\xd8')
                b = mjpeg_bytes.find(b'\xff\xd9')
                
                if a != -1 and b != -1:
                    if a < b:
                        jpg = mjpeg_bytes[a:b+2]
                        mjpeg_bytes = mjpeg_bytes[b+2:]
                        frame = cv2.imdecode(np.frombuffer(jpg, dtype=np.uint8), cv2.IMREAD_COLOR)
                    else:
                        mjpeg_bytes = mjpeg_bytes[a:] # Bỏ qua rác trước marker bắt đầu
                        
                if frame is None:
                    continue # Chưa đủ một frame, tiếp tục tích lũy chunk
                    
            except Exception as e:
                print(f"\n[GATEWAY] Mat ket noi MJPEG HTTP: {e}. Chuyen sang Gia Lap...")
                use_simulated = True
                continue
        elif cap:
            ret, frame = cap.read()
            if not ret:
                print("\n[GATEWAY] Camera that bi ngat! Chuyen sang Gia Lap...")
                use_simulated = True
                continue
                
    if frame is None or use_simulated:
        # Giả lập điểm sáng bay lượn (Hình số 8) bằng thuật toán Lượng Giác
        frame = np.zeros((416, 416, 3), dtype=np.uint8)
        cx = int(208 + 150 * np.sin(t_sim * 0.1))
        cy = int(208 + 100 * np.sin(t_sim * 0.2))
        cv2.circle(frame, (cx, cy), 30, (255, 255, 255), -1) # Điểm sáng Pheromone
        t_sim += 1
        time.sleep(0.033) # Giả lập 30 FPS

    resized = cv2.resize(frame, (416, 416))
    rgb = cv2.cvtColor(resized, cv2.COLOR_BGR2RGB)
    rgb_int32 = rgb.astype(np.int32)

    try:
        citta_process.stdin.write(rgb_int32.tobytes())
        citta_process.stdin.flush()
    except BrokenPipeError:
        break

    # ========== CAMERA MOTION DETECTOR (OJAS TENSION) ==========
    gray = cv2.cvtColor(resized, cv2.COLOR_BGR2GRAY)
    if last_frame_gray is not None:
        diff = cv2.absdiff(gray, last_frame_gray)
        # diff.sum() cho 416x416 ảnh grayscale. Tối đa là 416*416*255 = 44,130,240
        # Ngưỡng ojas là 0-255.
        diff_sum = int(np.sum(diff))
        ojas = int((diff_sum / 44130240.0) * 255.0 * 5.0) # Nhân 5.0 để nhạy hơn
        if ojas > 255: ojas = 255
        
        if ojas > 3:
            # ===== S6: HABITUATION DECAY =====
            # Nếu Ojas giống tick trước → giảm biên độ (nhờn thuốc)
            # Nếu Ojas khác tick trước → bơm đầy (giật mình)
            similarity = 255 - abs(ojas - maya_shadow_ojas)
            attenuation = similarity >> 3  # Tối đa giảm 31/255
            ojas = max(0, ojas - attenuation)
            maya_shadow_ojas = ojas
            # ===== END S6 =====

            try:
                req = urllib.request.Request('http://127.0.0.1:3000/inject', 
                    data=json.dumps({'type': 'CAKSU', 'ojas': ojas}).encode('utf-8'),
                    headers={'Content-Type': 'application/json'})
                urllib.request.urlopen(req, timeout=0.1)
            except Exception:
                pass # Bỏ qua nếu Node.js chưa sẵn sàng
                
    last_frame_gray = gray

    # Tắt hiển thị Cửa sổ OpenCV để tránh lỗi QFontDatabase và tăng tốc độ tối đa
    # Giao diện chính của Ngài là WebGL, không cần màn hình phụ này.
    # cv2.imshow('Citta Phototropism Camera', frame)
    # if cv2.waitKey(1) & 0xFF == ord('q'):
    #     break

citta_process.terminate()
# cv2.destroyAllWindows()
