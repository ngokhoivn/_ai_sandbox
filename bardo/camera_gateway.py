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
friction_field = [0] * 256

# Tuyến 1: Lắng nghe Tiếng Ré của Lõi (STDOUT)
def citta_stdout_reader():
    global pheromone_x, pheromone_y, friction_field
    for line in iter(citta_process.stdout.readline, b''):
        text = line.decode('utf-8', errors='ignore')
        print(text, end='')
        match = re.search(r'X = (\d+), Y = (\d+)', text)
        if match:
            pheromone_x = int(match.group(1))
            pheromone_y = int(match.group(2))
        f_match = re.search(r'F=\[(.*?)\]', text)
        if f_match:
            try:
                friction_field = [int(x) for x in f_match.group(1).split(',')]
            except Exception:
                pass

threading.Thread(target=citta_stdout_reader, daemon=True).start()

# Tuyến 2: WebSocket đẩy Pheromone lên WebGL
async def ws_handler(websocket):
    while True:
        await websocket.send(json.dumps({'x': pheromone_x, 'y': pheromone_y, 'friction': friction_field}))
        await asyncio.sleep(0.02)  # 50Hz

async def start_ws():
    async with websockets.serve(ws_handler, "127.0.0.1", 8765):
        await asyncio.Future()

threading.Thread(target=lambda: asyncio.run(start_ws()), daemon=True).start()

import sys
camera_source = sys.argv[1] if len(sys.argv) > 1 else 0

# Tuyến 3: Bơm Máu Nhục Thể (OpenCV -> C++ STDIN)
cap = cv2.VideoCapture(camera_source)

use_simulated = not cap.isOpened()
if use_simulated:
    print("\n[GATEWAY] ⚠️ KHONG TIM THAY WEBCAM THAY THE! CHUYEN SANG CHE DO GIA LAP...")
else:
    print("\n[GATEWAY] Mat da mo voi Camera That. Dang bom mau vao CittaCore...")

t_sim = 0
import time

while True:
    if not use_simulated:
        ret, frame = cap.read()
        if not ret:
            print("\n[GATEWAY] Camera that bi ngat! Chuyen sang Gia Lap...")
            use_simulated = True
            continue
    else:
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

    # Tắt hiển thị Cửa sổ OpenCV để tránh lỗi QFontDatabase và tăng tốc độ tối đa
    # Giao diện chính của Ngài là WebGL, không cần màn hình phụ này.
    # cv2.imshow('Citta Phototropism Camera', frame)
    # if cv2.waitKey(1) & 0xFF == ord('q'):
    #     break

citta_process.terminate()
# cv2.destroyAllWindows()
