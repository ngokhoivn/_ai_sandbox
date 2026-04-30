import cv2
import numpy as np

gray = np.zeros((416, 416), dtype=np.uint8)
hull = np.array([[100, 100], [300, 100], [300, 300], [100, 300]])
face_mask = np.zeros_like(gray)
cv2.fillConvexPoly(face_mask, hull, 255)
dist = cv2.distanceTransform(face_mask, cv2.DIST_L2, 5)
cv2.normalize(dist, face_mask, 0, 120, cv2.NORM_MINMAX, dtype=cv2.CV_8U)

# Check max and center
print("Max value:", np.max(face_mask))
print("Value at center:", face_mask[200, 200])
print("Value near edge:", face_mask[110, 200])
