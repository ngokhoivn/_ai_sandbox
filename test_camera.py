import cv2
import urllib.request
import numpy as np
import time

url = "http://127.0.0.1:8080/shot.jpg"
print(f"[*] Đang móc mắt qua urllib tại {url}...")

frames = 0
start_time = time.time()

while True:
    try:
        # Kéo từng ảnh thô về (vượt qua bộ lọc mjpeg bị lỗi của ffmpeg)
        img_resp = urllib.request.urlopen(url, timeout=2)
        imgnp = np.array(bytearray(img_resp.read()), dtype=np.uint8)
        frame = cv2.imdecode(imgnp, -1)
        
        if frame is None:
            continue
            
        frames += 1
        fps = frames / (time.time() - start_time)
        
        frame = cv2.resize(frame, (640, 480))
        
        # Chèn Text
        cv2.putText(frame, f"FPS: {fps:.1f}", (10, 30), cv2.FONT_HERSHEY_SIMPLEX, 1, (0, 255, 0), 2)
        cv2.putText(frame, "URLLIB CATCHER (NO FFMPEG)", (10, 70), cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 0, 255), 2)
        
        # Hiện hình
        cv2.imshow("Python Camera", frame)
        
        if cv2.waitKey(1) & 0xFF == ord('q'):
            break
            
    except Exception as e:
        print(f"[!] Lỗi: {e}")
        time.sleep(1)

cv2.destroyAllWindows()
