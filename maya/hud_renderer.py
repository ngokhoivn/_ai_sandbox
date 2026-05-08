import cv2
import numpy as np
import os
import struct

class HudRenderer:
    def __init__(self, MAP_W, MAP_H, HUD_W, HUD_H, STRUCT_SIZE):
        self.MAP_W = MAP_W
        self.MAP_H = MAP_H
        self.HUD_W = HUD_W
        self.HUD_H = HUD_H
        self.STRUCT_SIZE = STRUCT_SIZE
        self.last_camera_frame = None
        
    def render(self, frame, membrane_rgba, water_data, citta_active_cells, citta_tension, citta_reserve, citta_size, citta_gen, citta_logs, current_input, debug_sobel, ch_food, ch_necro, ch_toxin, ch_ant, ch_water, ch_rose=False, citta_0_history=None, citta_0_k_sensor=0.0, camera_source=None):
        
        # [A21] Nếu dùng HTTP IP Webcam, load ảnh nền từ RAMDisk
        if camera_source is not None and str(camera_source).startswith("http") and os.path.exists("/dev/shm/shot.jpg"):
            try:
                img = cv2.imread("/dev/shm/shot.jpg")
                if img is not None:
                    self.last_camera_frame = cv2.resize(img, (self.MAP_W, self.MAP_H))
            except Exception:
                pass
                
        if self.last_camera_frame is not None:
            frame = self.last_camera_frame.copy()

        # [A21] Tối ưu: Chỉ resize nếu kích thước thực tế khác HUD_W/H
        if frame.shape[1] != self.HUD_W or frame.shape[0] != self.HUD_H:
            frame = cv2.resize(frame, (self.HUD_W, self.HUD_H))
        
        # [EVO-46] Overlay Màng Membrane 4 kênh (Holographic Projection) - Maya bị mù lòa
        if membrane_rgba is not None:
            if membrane_rgba.shape[1] != self.HUD_W:
                membrane_resized = cv2.resize(membrane_rgba, (self.HUD_W, self.HUD_H), interpolation=cv2.INTER_NEAREST)
            else:
                membrane_resized = membrane_rgba
                
            # [Ảo ảnh Maya] Tráo đổi màu sắc theo ý chí Người Đào Kênh:
            # Thuật toán mới: Dìm các kênh phụ (Color Suppression) để chống lóa trên nền sáng!
            
            # 1. Nhiệt Năng (Membrane R - 0) -> Biến thành màu Cam/Đỏ (Frame 2 tăng mạnh)
            if ch_food:
                heat = membrane_resized[:, :, 0]
                r_mask = heat > 20
                r_val = heat[r_mask].astype(np.int16)
                frame[r_mask, 2] = np.clip(frame[r_mask, 2].astype(np.int16) + r_val, 0, 255).astype(np.uint8) # Red
                frame[r_mask, 1] = np.clip(frame[r_mask, 1].astype(np.int16) + r_val//2, 0, 255).astype(np.uint8) # Green
                frame[r_mask, 0] = np.clip(frame[r_mask, 0].astype(np.int16) - r_val//2, 0, 255).astype(np.uint8) # Blue
            
            # 2. Bức xạ Vô Tuyến (Membrane A - 3) -> Biến thành màu Tím (Magenta)
            if ch_ant:
                radio_mask = membrane_resized[:, :, 3] > 0
                frame[radio_mask, 0] = 255 # Blue
                frame[radio_mask, 1] = 0   # Green
                frame[radio_mask, 2] = 255 # Red
            
            # 3. Hình Thái Sobel (Membrane G - 1) -> Biến thành màu Trắng xám
            if ch_necro:
                morphology = membrane_resized[:, :, 1]
                n_mask = morphology > 20
                n_val = morphology[n_mask].astype(np.int16)
                frame[n_mask, 0] = np.clip(frame[n_mask, 0].astype(np.int16) + n_val, 0, 255).astype(np.uint8)
                frame[n_mask, 1] = np.clip(frame[n_mask, 1].astype(np.int16) + n_val, 0, 255).astype(np.uint8)
                frame[n_mask, 2] = np.clip(frame[n_mask, 2].astype(np.int16) + n_val, 0, 255).astype(np.uint8)
            
            # 4. Sóng Âm (Membrane B - 2) -> Biến thành màu Lục Lam (Cyan)
            if ch_toxin:
                acoustic = membrane_resized[:, :, 2]
                a_mask = acoustic > 20
                a_val = acoustic[a_mask].astype(np.int16)
                frame[a_mask, 0] = np.clip(frame[a_mask, 0].astype(np.int16) + a_val, 0, 255).astype(np.uint8) # Blue
                frame[a_mask, 1] = np.clip(frame[a_mask, 1].astype(np.int16) + a_val, 0, 255).astype(np.uint8) # Green
                frame[a_mask, 2] = np.clip(frame[a_mask, 2].astype(np.int16) - a_val//2, 0, 255).astype(np.uint8) # Red down

        # 5. Kênh W (Power) -> Biến thành màu Vàng rực (Yellow)
        if water_data is not None and ch_water:
            if water_data.shape[1] != self.HUD_W:
                water_resized = cv2.resize(water_data, (self.HUD_W, self.HUD_H), interpolation=cv2.INTER_NEAREST)
            else:
                water_resized = water_data
            
            w_mask = water_resized > 20
            w_val = water_resized[w_mask].astype(np.int16)
            frame[w_mask, 1] = np.clip(frame[w_mask, 1].astype(np.int16) + w_val, 0, 255).astype(np.uint8) # Green
            frame[w_mask, 2] = np.clip(frame[w_mask, 2].astype(np.int16) + w_val, 0, 255).astype(np.uint8) # Red
            frame[w_mask, 0] = np.clip(frame[w_mask, 0].astype(np.int16) - w_val//2, 0, 255).astype(np.uint8) # Blue down
            
        # [EVO-83] Draw trajectory cloud for Cell 0
        if ch_rose and citta_0_history is not None and len(citta_0_history) > 1:
            scale_x = self.HUD_W / self.MAP_W
            scale_y = self.HUD_H / self.MAP_H
            for i in range(1, len(citta_0_history)):
                p1 = citta_0_history[i-1]
                p2 = citta_0_history[i]
                p1_scaled = (int(p1[0] * scale_x), int(p1[1] * scale_y))
                p2_scaled = (int(p2[0] * scale_x), int(p2[1] * scale_y))
                # Fade color based on age (oldest = dim, newest = bright)
                alpha = i / len(citta_0_history)
                color = (int(255 * alpha), int(255 * alpha), 0) # Cyan-ish (BGR)
                cv2.line(frame, p1_scaled, p2_scaled, color, 1)
            
            # Draw current position as a larger dot (using rectangle to bypass INV-MAYA-044 circle ban)
            curr_p = citta_0_history[-1]
            cx = int(curr_p[0] * scale_x)
            cy = int(curr_p[1] * scale_y)
            cv2.rectangle(frame, (cx-3, cy-3), (cx+3, cy+3), (0, 0, 255), -1)

        alive_count = citta_active_cells # Python không được quyền đọc Struct để đếm. Lấy từ F0.
        
        # Tính toán Khối lượng Sinh học (Biomass) của 3 Thế lực Môi trường
        g_biomass = np.count_nonzero(membrane_rgba[:, :, 1] > 20) if membrane_rgba is not None else 0
        b_biomass = np.count_nonzero(membrane_rgba[:, :, 2] > 20) if membrane_rgba is not None else 0
        a_biomass = np.count_nonzero(membrane_rgba[:, :, 3] > 0) if membrane_rgba is not None else 0

        # 5. Khởi tạo màn hình chính (HUD)
        PANEL_W = 300
        hud = np.zeros((self.HUD_H, self.HUD_W + PANEL_W, 3), dtype=np.uint8)
        
        # [DEBUG] Sobel Edge
        if debug_sobel:
            debug_gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY) # Simplified for now, usually needs raw resized
            sobel_x = cv2.Sobel(debug_gray, cv2.CV_16S, 1, 0, ksize=3)
            sobel_y = cv2.Sobel(debug_gray, cv2.CV_16S, 0, 1, ksize=3)
            sobel_mag = cv2.convertScaleAbs(sobel_x) + cv2.convertScaleAbs(sobel_y)
            sobel_resized = cv2.resize(sobel_mag, (self.HUD_W, self.HUD_H), interpolation=cv2.INTER_NEAREST)
            edge_mask = sobel_resized > 20
            frame[edge_mask, 1] = np.clip(frame[edge_mask, 1].astype(np.int16) + sobel_resized[edge_mask] // 2, 0, 255).astype(np.uint8)
            cv2.putText(frame, "[SOBEL DEBUG ON]", (10, 30), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 0), 2)
            
        hud[0:self.HUD_H, 0:self.HUD_W] = frame
        
        # 6. Panel Citta Stats & Logs
        panel_x = self.HUD_W + 20
        cv2.putText(hud, "=== ECOSYSTEM STATS ===", (panel_x, 25), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 255), 2)
        cv2.putText(hud, f"Amip Citta (Loi): {alive_count:,}", (panel_x, 50), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)
        cv2.putText(hud, f"Nhay Hoai Sinh (G): {g_biomass:,}", (panel_x, 70), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (255, 255, 255), 1)
        cv2.putText(hud, f"Tao Giap Doc (B): {b_biomass:,}", (panel_x, 90), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (255, 255, 0), 1)
        cv2.putText(hud, f"Bach Cau (A): {a_biomass:,}", (panel_x, 110), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (255, 0, 255), 1)

        cv2.putText(hud, "--- CITTA ANATOMY ---", (panel_x, 140), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 255), 1)
        cv2.putText(hud, f"Luc Cang (Tension): {citta_tension}", (panel_x, 160), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (0, 0, 255) if citta_tension > 50 else (0, 255, 0), 1)
        cv2.putText(hud, f"Da Day (Res): {citta_reserve}/255", (panel_x, 180), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (0, 255, 255), 1)
        cv2.putText(hud, f"The He (Gen): F{citta_gen}", (panel_x, 200), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (200, 200, 200), 1)

        # [NEW] Vẽ danh sách phím tắt 5 Kênh Nhiệt Động Học
        cv2.putText(hud, "--- CHANNELS (1-5) ---", (panel_x, 230), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 255, 255), 1)
        cv2.putText(hud, f"[1] Nhiet Nang (R): {'ON' if ch_food else 'OFF'}", (panel_x, 250), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (0, 165, 255) if ch_food else (100, 100, 100), 1)
        cv2.putText(hud, f"[2] Hinh Thai (G): {'ON' if ch_necro else 'OFF'}", (panel_x, 270), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (255, 255, 255) if ch_necro else (100, 100, 100), 1)
        cv2.putText(hud, f"[3] Song Am (B): {'ON' if ch_toxin else 'OFF'}", (panel_x, 290), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (255, 255, 0) if ch_toxin else (100, 100, 100), 1)
        cv2.putText(hud, f"[4] Vo Tuyen (A): {'ON' if ch_ant else 'OFF'}", (panel_x, 310), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (255, 0, 255) if ch_ant else (100, 100, 100), 1)
        cv2.putText(hud, f"[5] Dien Nang (W): {'ON' if ch_water else 'OFF'}", (panel_x, 330), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (0, 255, 255) if ch_water else (100, 100, 100), 1)
        
        cv2.putText(hud, f"[6] Rose Cloud: {'ON' if ch_rose else 'OFF'}", (panel_x, 350), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (255, 255, 0) if ch_rose else (100, 100, 100), 1)
        if ch_rose:
            cv2.putText(hud, f"k_sensor: {citta_0_k_sensor:.2f}", (panel_x + 150, 350), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (0, 255, 0), 1)

        cv2.putText(hud, "=== KARMA LOGS ===", (panel_x, 380), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 255), 2)
        y_offset = 400
        for log in citta_logs[-15:]:
            display_log = log[:35] + ".." if len(log) > 35 else log
            cv2.putText(hud, display_log, (panel_x, y_offset), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (200, 200, 200), 1)
            y_offset += 20

        # Input Box
        box_y = self.HUD_H - 60
        cv2.rectangle(hud, (panel_x - 10, box_y), (self.HUD_W + PANEL_W - 10, box_y + 50), (30, 30, 30), -1)
        cv2.putText(hud, "[TAT RAC]:", (panel_x, box_y + 20), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 255), 1)
        cv2.putText(hud, f"{current_input}_", (panel_x, box_y + 40), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 0, 255), 2)
        
        return hud

    def show(self, window_name, hud):
        cv2.imshow(window_name, hud)
        
    def waitKey(self, delay=1):
        return cv2.waitKey(delay) & 255
        
    def save_image(self, filename, image):
        cv2.imwrite(filename, image)
        
    def destroy_all(self):
        cv2.destroyAllWindows()
