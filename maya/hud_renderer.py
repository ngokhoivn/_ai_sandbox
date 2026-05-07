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
        
    def render(self, frame, membrane_rgba, water_data, citta_active_cells, citta_tension, citta_reserve, citta_size, citta_gen, citta_logs, current_input, debug_sobel):
        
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
            
            # 1. Thức ăn (Membrane R - 0) -> Biến thành Xanh Lục (Frame 1)
            frame[:, :, 1] = np.clip(frame[:, :, 1].astype(np.int16) + membrane_resized[:, :, 0], 0, 255).astype(np.uint8)
            
            # 2. Kiến thợ / Pheromone (Membrane A - 3) -> Biến thành màu Đỏ máu (Frame 2) (Opaque)
            ant_mask = membrane_resized[:, :, 3] > 0
            frame[ant_mask, 0] = 0
            frame[ant_mask, 1] = 0
            frame[ant_mask, 2] = 255
            
            # 3. Hoại tử / Xác chết (Membrane G - 1) -> Biến thành màu Trắng tro xương (Cộng vào cả 3 kênh)
            necromone = membrane_resized[:, :, 1]
            frame[:, :, 0] = np.clip(frame[:, :, 0].astype(np.int16) + necromone, 0, 255).astype(np.uint8)
            frame[:, :, 1] = np.clip(frame[:, :, 1].astype(np.int16) + necromone, 0, 255).astype(np.uint8)
            frame[:, :, 2] = np.clip(frame[:, :, 2].astype(np.int16) + necromone, 0, 255).astype(np.uint8)
            
            # 4. Nữ Hoàng / Độc Tố (Membrane B - 2) -> Biến thành màu Vàng (Frame 1, 2) (Để nhường Xanh Dương cho Nước)
            b_toxin = membrane_resized[:, :, 2]
            frame[:, :, 1] = np.clip(frame[:, :, 1].astype(np.int16) + b_toxin, 0, 255).astype(np.uint8)
            frame[:, :, 2] = np.clip(frame[:, :, 2].astype(np.int16) + b_toxin, 0, 255).astype(np.uint8)

        # 5. Kênh W (Water) -> Biến thành màu Xanh Dương (Frame 0)
        if water_data is not None:
            if water_data.shape[1] != self.HUD_W:
                water_resized = cv2.resize(water_data, (self.HUD_W, self.HUD_H), interpolation=cv2.INTER_NEAREST)
            else:
                water_resized = water_data
            frame[:, :, 0] = np.clip(frame[:, :, 0].astype(np.int16) + water_resized, 0, 255).astype(np.uint8)
            
        alive_count = citta_active_cells # Python không được quyền đọc Struct để đếm. Lấy từ F0.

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
        cv2.putText(hud, "=== CITTA STATS ===", (panel_x, 30), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 255), 2)
        cv2.putText(hud, f"Kien C++: {alive_count:,} hat", (panel_x, 60), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)
        cv2.putText(hud, f"Luc Cang: {citta_tension}", (panel_x, 90), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 0, 255) if citta_tension > 50 else (0, 255, 0), 1)

        # [NEW] Vẽ thêm các chỉ số Nhiệt Động Học
        cv2.putText(hud, f"Da Day (Res): {citta_reserve}/255", (panel_x, 115), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 255), 1)
        cv2.putText(hud, f"Beo Phi (Siz): {citta_size}/255", (panel_x, 140), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (255, 0, 255), 1)
        cv2.putText(hud, f"The He (Gen): F{citta_gen}", (panel_x, 165), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (200, 200, 200), 1)

        cv2.putText(hud, "=== KARMA LOGS ===", (panel_x, 200), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 255), 2)
        y_offset = 230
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
