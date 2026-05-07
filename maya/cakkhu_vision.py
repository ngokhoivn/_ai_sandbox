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
        
        # [Kỷ Nguyên Mắt Ruồi] Không còn FaceMesh, không còn Semantic AI.
        self.face_mesh_live = None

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

    def pre_scan_seed(self):
        _pre_spawn_done = False
        if not self.use_simulated:
            ret, _fc = self.fetch_raw_frame()
            if ret and _fc is not None:
                _pre_frame = cv2.resize(_fc, (self.MAP_W, self.MAP_H))
                # --- MẮT RUỒI (FLY EYE) LỌC MÀU ---
                # Dùng YCrCb cho da vì nó chịu bóng đổ và ánh sáng màn hình tốt hơn HSV
                ycrcb = cv2.cvtColor(_pre_frame, cv2.COLOR_BGR2YCrCb)
                lower_skin = np.array([0, 133, 77], dtype=np.uint8)
                upper_skin = np.array([255, 173, 127], dtype=np.uint8)
                skin_mask = cv2.inRange(ycrcb, lower_skin, upper_skin)
                
                # Dùng HSV để bắt Tóc (Vùng tối)
                hsv = cv2.cvtColor(_pre_frame, cv2.COLOR_BGR2HSV)
                lower_hair = np.array([0, 0, 0], dtype=np.uint8)
                upper_hair = np.array([180, 255, 50], dtype=np.uint8)
                hair_mask = cv2.inRange(hsv, lower_hair, upper_hair)
                
                combined_mask = cv2.bitwise_or(skin_mask, hair_mask)
                
                # Tìm Lục Địa lớn nhất (Largest Contour)
                contours, _ = cv2.findContours(combined_mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
                _seeds = []
                for cnt in contours:
                    if cv2.contourArea(cnt) > 500: # Lọc nhiễu
                        M = cv2.moments(cnt)
                        if M["m00"] != 0:
                            cx = int(M["m10"] / M["m00"])
                            cy = int(M["m01"] / M["m00"])
                            _seeds.append((cx, cy))
                
                if len(_seeds) > 0:
                    try:
                        with open('/dev/shm/citta_loka.bin', 'r+b') as _f:
                            import mmap
                            mm = mmap.mmap(_f.fileno(), self.MAP_W * self.MAP_H * 5, access=mmap.ACCESS_WRITE)
                            for _qx, _qy in _seeds[:5]:
                                idx = (_qy * self.MAP_W + _qx) * 5
                                mm[idx + 4] = 255 # LOKA_W_SPAWN
                            mm.flush()
                            mm.close()
                    except Exception as e:
                        print(f"[FLY-EYE] Lỗi ghi Spawn Seed: {e}")
                    _pre_spawn_done = True
                    print(f"[FLY-EYE] Pre-scan: {len(_seeds)} Seed(s) nặn từ Lục Địa Vật Lý: {_seeds}")

        if not _pre_spawn_done:
            print("[FLY-EYE] Không tìm thấy Lục Địa Da. Seed fallback tâm bản đồ.")
            try:
                with open('/dev/shm/citta_loka.bin', 'r+b') as _f:
                    import mmap
                    mm = mmap.mmap(_f.fileno(), self.MAP_W * self.MAP_H * 5, access=mmap.ACCESS_WRITE)
                    idx = ((self.MAP_H // 2) * self.MAP_W + (self.MAP_W // 2)) * 5
                    mm[idx + 4] = 255
                    mm.flush()
                    mm.close()
            except Exception as e:
                pass

    def process_frame(self, frame):
        # Trả về resized_frame, face_mask_binary, gray_frame
        resized = cv2.resize(frame, (self.MAP_W, self.MAP_H))
        gray = cv2.cvtColor(resized, cv2.COLOR_BGR2GRAY)
        
        # --- MẮT RUỒI (FLY EYE) ---
        # 1. Lục Địa Da (YCrCb Skin Threshold - Kháng nhiễu ánh sáng màn hình)
        ycrcb = cv2.cvtColor(resized, cv2.COLOR_BGR2YCrCb)
        lower_skin = np.array([0, 133, 77], dtype=np.uint8)
        upper_skin = np.array([255, 173, 127], dtype=np.uint8)
        skin_mask = cv2.inRange(ycrcb, lower_skin, upper_skin)
        
        # 2. Rừng Tóc (HSV Hair Threshold - Bắt vùng tối Value thấp)
        hsv = cv2.cvtColor(resized, cv2.COLOR_BGR2HSV)
        lower_hair = np.array([0, 0, 0], dtype=np.uint8)
        upper_hair = np.array([180, 255, 50], dtype=np.uint8)
        hair_mask = cv2.inRange(hsv, lower_hair, upper_hair)
        
        # 3. Dãy Núi Kết Cấu (Sobel Magnitude + Gaussian Blur để khử nhiễu hột từ Webcam)
        blurred_gray = cv2.GaussianBlur(gray, (5, 5), 0)
        sobelx = cv2.Sobel(blurred_gray, cv2.CV_64F, 1, 0, ksize=3)
        sobely = cv2.Sobel(blurred_gray, cv2.CV_64F, 0, 1, ksize=3)
        sobel_mag = np.sqrt(sobelx**2 + sobely**2)
        edge_mask = (sobel_mag > 60).astype(np.uint8) * 255
        
        # Kết hợp thành Khối Ojas: Da + Tóc + Viền
        combined_mask = cv2.bitwise_or(skin_mask, hair_mask)
        combined_mask = cv2.bitwise_or(combined_mask, edge_mask)
        
        # Dãn nở lấp lỗ hổng (Morphological Close)
        kernel = np.ones((5, 5), np.uint8)
        closed_mask = cv2.morphologyEx(combined_mask, cv2.MORPH_CLOSE, kernel)
        
        face_binary = (closed_mask > 0).astype(np.uint8) * 255
        return resized, face_binary, gray

    def cleanup(self):
        if self.cap:
            self.cap.release()
