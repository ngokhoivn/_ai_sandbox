import cv2
import numpy as np

t_sim = 0
last_frame_gray = None

for i in range(10):
    frame = np.zeros((600, 800, 3), dtype=np.uint8)
    cx = int(400 + 250 * np.sin(t_sim * 0.3))
    cy = int(300 + 200 * np.sin(t_sim * 0.4))
    cv2.circle(frame, (cx, cy), 100, (255, 255, 255), -1)
    t_sim += 1
    
    resized = cv2.resize(frame, (416, 416))
    gray = cv2.cvtColor(resized, cv2.COLOR_BGR2GRAY)
    if last_frame_gray is not None:
        diff = cv2.absdiff(gray, last_frame_gray)
        diff_sum = int(np.sum(diff))
        ojas = int((diff_sum / 44130240.0) * 255.0 * 5.0)
        print("ojas:", ojas)
    last_frame_gray = gray
