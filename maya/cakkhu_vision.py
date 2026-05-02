import cv2
import numpy as np
import urllib.request
import struct
import importlib.util

class CakkhuVision:
    def __init__(self, MAP_W, MAP_H):
        self.MAP_W = MAP_W
        self.MAP_H = MAP_H
        self.cap = None
        self.use_urllib = False
        self.camera_source = None
        self.use_simulated = False

    def initialize_camera(self, camera_source):
        self.camera_source = camera_source
        if isinstance(camera_source, str) and camera_source.startswith("http"):
            self.use_urllib = True
            print(f"\n[GATEWAY] Sử dụng URLLIB bóc tách ảnh thô từ {camera_source}")
        else:
            if isinstance(camera_source, str) and camera_source.isdigit():
                self.camera_source = int(camera_source)
            self.cap = cv2.VideoCapture(self.camera_source)

        self.use_simulated = (not self.use_urllib) and (self.cap is None or not self.cap.isOpened())
        
        # Initialize FaceMesh once for process_frame to use
        self.face_mesh_live = None
        _mp_spec = importlib.util.find_spec("mediapipe")
        if _mp_spec is not None and not self.use_simulated:
            import mediapipe as mp
            self.face_mesh_live = mp.solutions.face_mesh.FaceMesh(
                static_image_mode=False, max_num_faces=5,
                min_detection_confidence=0.3, min_tracking_confidence=0.3)

        if self.use_simulated:
            print("\n[GATEWAY] ⚠️ KHÔNG MỞ ĐƯỢC CAMERA GỐC! CHUYỂN SANG CHẾ ĐỘ GIẢ LẬP...")
        else:
            print("\n[GATEWAY] Mắt đã mở. Đang bơm máu vào CittaCore...")

    def fetch_raw_frame(self):
        if self.use_simulated:
            # Không có camera: Trả về màn đêm tĩnh mịch tuyệt đối (Bóng tối Vô vi)
            frame = np.zeros((self.MAP_H, self.MAP_W, 3), dtype=np.uint8)
            __import__('time').sleep(0.033)
            return True, frame

        fc = None
        if self.use_urllib:
            try:
                resp = urllib.request.urlopen(self.camera_source, timeout=2)
                imgnp = np.array(bytearray(resp.read()), dtype=np.uint8)
                fc = cv2.imdecode(imgnp, -1)
            except Exception as e:
                return False, None
        elif self.cap and self.cap.isOpened():
            ret, raw_fc = self.cap.read()
            if ret:
                fc = raw_fc

        if fc is not None:
            # [EVO-44] Digital Zoom x2: Crop center 50% để phóng to gương mặt
            h, w = fc.shape[:2]
            y1, y2 = h // 4, h * 3 // 4
            x1, x2 = w // 4, w * 3 // 4
            fc = fc[y1:y2, x1:x2]
            fc = cv2.resize(fc, (w, h), interpolation=cv2.INTER_LINEAR)
            
            fc = cv2.flip(fc, -1)
            return True, fc
        return False, None

    def pre_scan_queen(self):
        _pre_spawn_done = False
        if not self.use_simulated:
            ret, _fc = self.fetch_raw_frame()
            if ret and _fc is not None:
                _pre_frame = cv2.resize(_fc, (self.MAP_W, self.MAP_H))
                _mp_spec = importlib.util.find_spec("mediapipe")
                if _mp_spec is not None:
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
                                _px = int(_lm.x * self.MAP_W)
                                _py = int(_lm.y * self.MAP_H)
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
            print("[R1-FIX] Không detect được mặt. Queen fallback tâm bản đồ.")
            with open('/dev/shm/queen_spawn.bin', 'wb') as _f:
                _f.write(struct.pack('B', 1))
                _f.write(struct.pack('<HH', self.MAP_W//2, self.MAP_H//2))

    def process_frame(self, frame):
        # Trả về resized_frame, face_mask_binary, gray_frame
        resized = cv2.resize(frame, (self.MAP_W, self.MAP_H))
        gray = cv2.cvtColor(resized, cv2.COLOR_BGR2GRAY)
        
        # Face detection logic cho mỗi frame
        face_mask = np.zeros((self.MAP_H, self.MAP_W), dtype=np.uint8)
        if hasattr(self, 'face_mesh_live') and self.face_mesh_live is not None and not self.use_simulated:
            results = self.face_mesh_live.process(cv2.cvtColor(resized, cv2.COLOR_BGR2RGB))
            if results.multi_face_landmarks:
                for face_landmarks in results.multi_face_landmarks:
                    pts = []
                    for landmark in face_landmarks.landmark:
                        px = int(landmark.x * self.MAP_W)
                        py = int(landmark.y * self.MAP_H)
                        pts.append([px, py])
                    hull = cv2.convexHull(np.array(pts))
                    cv2.fillConvexPoly(face_mask, hull, 255)
        
        face_binary = (face_mask > 0).astype(np.uint8) * 255
        return resized, face_binary, gray

    def cleanup(self):
        if hasattr(self, 'face_mesh_live') and self.face_mesh_live is not None:
            self.face_mesh_live.close()
        if self.cap:
            self.cap.release()
