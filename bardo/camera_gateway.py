import cv2
import subprocess
import threading
import json
import re
import numpy as np
import urllib.request
import time

# Khởi chạy Lõi Nhục Thể
citta_process = subprocess.Popen(
    ['./build/cakkhu_eye'],
    stdin=subprocess.PIPE,
    stdout=subprocess.PIPE,
    text=False
)

citta_logs = []
current_input = ""
citta_tension = 0
citta_active_cells = 0

def sse_reader():
    global citta_tension, citta_active_cells, citta_logs
    try:
        req = urllib.request.Request('http://127.0.0.1:3000/stream')
        with urllib.request.urlopen(req) as response:
            for line in response:
                line = line.decode('utf-8').strip()
                if line.startswith('data: '):
                    data_str = line[6:]
                    if not data_str: continue
                    try:
                        data = json.loads(data_str)
                        if data.get('type') == 'TENSION_UPDATE':
                            citta_tension = data.get('tension', 0)
                            if 'activeCells' in data:
                                citta_active_cells = data['activeCells']
                        elif data.get('type') == 'CITTA_SCAR':
                            scar = data.get('scar', 'PAIN')
                            tension = data.get('tension', 0)
                            citta_logs.append(f"[SEO] {scar} (Luc: {tension})")
                            if len(citta_logs) > 15: citta_logs.pop(0)
                        elif data.get('type') == 'MAYA_HASH':
                            citta_logs.append(f"Ngai: {data.get('text', '')}")
                            if len(citta_logs) > 15: citta_logs.pop(0)
                    except json.JSONDecodeError:
                        pass
    except Exception:
        pass

threading.Thread(target=sse_reader, daemon=True).start()

# Tuyến 1: Lắng nghe Tiếng Ré của Lõi (STDOUT)
def citta_stdout_reader():
    for line in iter(citta_process.stdout.readline, b''):
        text = line.decode('utf-8', errors='ignore').strip()
        if text and "X =" not in text: # Bỏ qua tọa độ rác
            citta_logs.append(text)
            if len(citta_logs) > 15:
                citta_logs.pop(0)

threading.Thread(target=citta_stdout_reader, daemon=True).start()

import sys
camera_source = sys.argv[1] if len(sys.argv) > 1 else 0

# Tuyến 3: Bơm Máu Nhục Thể (OpenCV -> C++ STDIN)
cap = None
mjpeg_stream = None

if isinstance(camera_source, str) and camera_source.startswith('http'):
    # CHUYỂN ĐỔI URL TỪ /video SANG /shot.jpg ĐỂ KÉO ẢNH TĨNH LIÊN TỤC
    camera_source = camera_source.replace("/video", "/shot.jpg")
    print(f"\n[GATEWAY] Tước bỏ MJPEG. Kéo ảnh tĩnh (shot.jpg) liên tục từ: {camera_source}")
    mjpeg_stream = True # Đánh dấu cờ để chạy vòng lặp HTTP thay vì cv2
else:
    cap = cv2.VideoCapture(camera_source)

use_simulated = (not mjpeg_stream) and (cap is None or not cap.isOpened())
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
            # KÉO TRỰC TIẾP SHOT.JPG TỪ IP WEBCAM (KHỔ HẠNH TUYỆT ĐỐI)
            try:
                img_resp = urllib.request.urlopen(camera_source, timeout=1)
                imgnp = np.array(bytearray(img_resp.read()), dtype=np.uint8)
                frame = cv2.imdecode(imgnp, cv2.IMREAD_COLOR)
                frame = cv2.flip(frame, -1) # Lật ảnh lại cho đúng chiều
                frame = cv2.resize(frame, (800, 600)) # Ép khung Camera chuẩn 800x600
            except Exception as e:
                print(f"\n[GATEWAY] Rớt khung hình HTTP: {e}. Chuyển sang Giả Lập...")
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

    # ========== HUD KHỔ HẠNH: PHEROMONE HEATMAP & CHAT ==========
    try:
        with open('/dev/shm/citta_pheromone.bin', 'rb') as f:
            map_bytes = f.read(173056)
            if len(map_bytes) == 173056:
                ph_array = np.frombuffer(map_bytes, dtype=np.uint8).reshape((416, 416))
                
                # HIỆU ỨNG ĐÀN KIẾN VẬT LÝ (Tạo hạt bằng nhiễu ngẫu nhiên)
                noise = np.random.randint(0, 255, (416, 416), dtype=np.uint8)
                ants_array = np.where(noise < ph_array, 255, 0).astype(np.uint8)
                
                # Phóng to lưới kiến lên bằng kích thước Camera (Giữ nguyên hạt pixel vuông vức bằng INTER_NEAREST)
                ants_resized = cv2.resize(ants_array, (800, 600), interpolation=cv2.INTER_NEAREST)
                
                # Nhuộm đỏ (BGR: 0, 0, 255) những điểm có kiến và đè thẳng lên Camera
                frame[ants_resized > 0] = [0, 0, 255]
    except FileNotFoundError:
        pass

    # TẠO KHUNG HUD HOÀN CHỈNH (1100x600)
    hud = np.zeros((600, 1100, 3), dtype=np.uint8)
    hud[0:600, 0:800] = frame

    # BẢNG THỐNG KÊ (BÊN PHẢI)
    cv2.putText(hud, "=== CITTA STATS ===", (820, 30), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 255), 2)
    cv2.putText(hud, f"Kien C++: {citta_active_cells:,} hat", (820, 60), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)
    cv2.putText(hud, f"Luc Cang: {citta_tension}", (820, 90), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 0, 255) if citta_tension > 50 else (0, 255, 0), 1)

    cv2.putText(hud, "=== KARMA LOGS ===", (820, 130), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 255), 2)
    y_offset = 160
    for log in citta_logs[-15:]: # In 15 dòng log mới nhất
        display_log = log[:35] + ".." if len(log) > 35 else log
        cv2.putText(hud, display_log, (820, y_offset), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (200, 200, 200), 1)
        y_offset += 20

    # Ô CHAT (BÊN DƯỚI GÓC PHẢI)
    cv2.rectangle(hud, (810, 540), (1090, 590), (30, 30, 30), -1)
    cv2.putText(hud, "[TAT RAC]:", (820, 560), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 255), 1)
    cv2.putText(hud, f"{current_input}_", (820, 580), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 0, 255), 2)

    cv2.imshow('Citta HUD (Kho Hanh)', hud)
    key = cv2.waitKey(1) & 0xFF
    if key == 27 or key == ord('`'): # ESC hoặc dấu `
        break
    elif key == ord('c'): # Nút chụp hình
        filename = f"citta_capture_{int(time.time())}.jpg"
        cv2.imwrite(filename, frame)
        citta_logs.append(f"DA CHUP ANH: {filename}")
    elif key == 13 or key == 10: # Enter
        if current_input:
            try:
                req = urllib.request.Request('http://127.0.0.1:3000/inject', 
                    data=current_input.encode('utf-8'),
                    headers={'Content-Type': 'text/plain'})
                urllib.request.urlopen(req, timeout=0.1)
                citta_logs.append(f"Ngai: {current_input}")
            except Exception as e:
                pass
            current_input = ""
    elif key == 8 or key == 127: # Backspace
        current_input = current_input[:-1]
    elif key != 255:
        current_input += chr(key)

citta_process.terminate()
cv2.destroyAllWindows()
