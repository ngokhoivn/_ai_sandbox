import cv2
import subprocess
import threading
import numpy as np
import time
import sys
import os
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

# Spawn Lõi CittaCore (f0) và Mắt Thần (cakkhu_eye)
f0_path = os.path.join(ROOT_DIR, 'build', 'f0')
eye_path = os.path.join(ROOT_DIR, 'build', 'cakkhu_eye')

if not os.path.exists(f0_path):
    print(f"LỖI CHÍ MẠNG: {f0_path} không tồn tại! Chạy AGNI.sh trước.")
    sys.exit(1)

f0_process = subprocess.Popen([f0_path], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=False)

eye_process = None
if os.path.exists(eye_path):
    eye_process = subprocess.Popen([eye_path], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=False)

citta_logs = []
current_input = ""
citta_tension = 0
citta_active_cells = 0

def f0_stdout_reader():
    global citta_tension, citta_active_cells, citta_logs
    while f0_process.poll() is None:
        frame = f0_process.stdout.read(32)
        if not frame or len(frame) < 32:
            break
        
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

def build_text_frame(text):
    friction = peshana_crush(text.encode('utf-8'))
    frame = bytearray(32)
    frame[0] = MATRIX['DOMAIN'].get('VIKALPA', 0x50)
    frame[1] = MATRIX['OPCODE'].get('INJECT', 0x01)
    frame[PACKET_OFFSET_AXIS] = friction
    return bytes(frame)

def inject_ojas_to_f0(ojas_value):
    if f0_process.poll() is not None: return
    frame = bytearray(32)
    frame[0] = MATRIX['DOMAIN'].get('CAKSU', 0x10)
    frame[1] = MATRIX['OPCODE'].get('INJECT', 0x01)
    frame[PACKET_OFFSET_AXIS] = min(ojas_value, 255)
    f0_process.stdin.write(bytes(frame))
    f0_process.stdin.flush()

camera_source = sys.argv[1] if len(sys.argv) > 1 else 0

if isinstance(camera_source, str) and camera_source.isdigit():
    camera_source = int(camera_source)

cap = cv2.VideoCapture(camera_source)

use_simulated = cap is None or not cap.isOpened()
if use_simulated:
    print("\n[GATEWAY] ⚠️ KHONG MO DUOC CAMERA GOC! CHUYEN SANG CHE DO GIA LAP...")
else:
    print("\n[GATEWAY] Mat da mo. Dang bom mau vao CittaCore...")

t_sim = 0
last_frame_gray = None
shadow_ojas = 0

def main():
    global t_sim, last_frame_gray, shadow_ojas, current_input, use_simulated
    
    while True:
        frame = None
        if not use_simulated:
            if cap:
                ret, frame_cap = cap.read()
                if not ret:
                    use_simulated = True
                else:
                    frame = cv2.resize(frame_cap, (800, 600))
                    
        if frame is None or use_simulated:
            frame = np.zeros((600, 800, 3), dtype=np.uint8)
            cx = int(400 + 150 * np.sin(t_sim * 0.1))
            cy = int(300 + 100 * np.sin(t_sim * 0.2))
            cv2.circle(frame, (cx, cy), 30, (255, 255, 255), -1)
            t_sim += 1
            time.sleep(0.033)

        resized = cv2.resize(frame, (416, 416))
        rgb = cv2.cvtColor(resized, cv2.COLOR_BGR2RGB)
        rgb_int32 = rgb.astype(np.int32)

        if eye_process and eye_process.poll() is None:
            eye_process.stdin.write(rgb_int32.tobytes())
            eye_process.stdin.flush()

        gray = cv2.cvtColor(resized, cv2.COLOR_BGR2GRAY)
        if last_frame_gray is not None:
            diff = cv2.absdiff(gray, last_frame_gray)
            diff_sum = int(np.sum(diff))
            ojas = int((diff_sum / 44130240.0) * 255.0 * 5.0)
            if ojas > 255: ojas = 255
            
            if ojas > 3:
                similarity = 255 - abs(ojas - shadow_ojas)
                attenuation = similarity >> 3
                ojas = max(0, ojas - attenuation)
                shadow_ojas = ojas
                inject_ojas_to_f0(ojas)
                    
        last_frame_gray = gray

        pheromone_path = '/dev/shm/citta_pheromone.bin'
        if os.path.exists(pheromone_path):
            with open(pheromone_path, 'rb') as f:
                map_bytes = f.read(173056)
                if len(map_bytes) == 173056:
                    ph_array = np.frombuffer(map_bytes, dtype=np.uint8).reshape((416, 416))
                    noise = np.random.randint(0, 255, (416, 416), dtype=np.uint8)
                    ants_array = np.where(noise < ph_array, 255, 0).astype(np.uint8)
                    ants_resized = cv2.resize(ants_array, (800, 600), interpolation=cv2.INTER_NEAREST)
                    frame[ants_resized > 0] = [0, 0, 255]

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
