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
        
    def render(self, frame, ant_density, grazing_regen, ojas_array, ph_array, 
               citta_active_cells, citta_tension, citta_logs, current_input, debug_sobel):
        
        # [A21] Tối ưu: Chỉ resize nếu kích thước thực tế khác HUD_W/H
        if frame.shape[1] != self.HUD_W or frame.shape[0] != self.HUD_H:
            frame = cv2.resize(frame, (self.HUD_W, self.HUD_H))
        
        # 1. Overlay Mùi (Pheromone) -> BLUE
        if ph_array is not None:
            if ph_array.shape[1] != self.HUD_W:
                ph_ant_resized = cv2.resize(ph_array, (self.HUD_W, self.HUD_H), interpolation=cv2.INTER_NEAREST)
            else:
                ph_ant_resized = ph_array
            frame[:, :, 0] = np.clip((frame[:, :, 0] >> 2).astype(np.int16) + ph_ant_resized, 0, 255).astype(np.uint8)
            
        # 2. Overlay Thức Ăn (Ojas) -> GREEN
        if ojas_array is not None:
            if ojas_array.shape[1] != self.HUD_W:
                ojas_resized = cv2.resize(ojas_array, (self.HUD_W, self.HUD_H), interpolation=cv2.INTER_NEAREST)
            else:
                ojas_resized = ojas_array
            frame[:, :, 2] = frame[:, :, 2] >> 2 # Kênh Red tối đi để ưu tiên Green
            frame[:, :, 1] = np.clip((frame[:, :, 1] >> 2).astype(np.int16) + ojas_resized, 0, 255).astype(np.uint8)

        # 3. [EVO-42] Overlay Vùng Độc Chăn thả (Grazing) -> WHITE
        if grazing_regen is not None:
            graz_map = grazing_regen.reshape((self.MAP_H, self.MAP_W))
            if self.MAP_W != self.HUD_W:
                grazing_resized = cv2.resize(graz_map, (self.HUD_W, self.HUD_H), interpolation=cv2.INTER_NEAREST)
            else:
                grazing_resized = graz_map
            frame[:, :, 0] = np.clip(frame[:, :, 0].astype(np.int16) + grazing_resized, 0, 255).astype(np.uint8)
            frame[:, :, 1] = np.clip(frame[:, :, 1].astype(np.int16) + grazing_resized, 0, 255).astype(np.uint8)
            frame[:, :, 2] = np.clip(frame[:, :, 2].astype(np.int16) + grazing_resized, 0, 255).astype(np.uint8)

        # 4. Vẽ bầy kiến từ C++ Core
        cakkhu_bardo_path = '/dev/shm/citta_alaya.bin'
        alive_count = 0
        if citta_active_cells > 0 and os.path.exists(cakkhu_bardo_path):
            bytes_to_read = citta_active_cells * self.STRUCT_SIZE
            if os.path.getsize(cakkhu_bardo_path) >= bytes_to_read:
                with open(cakkhu_bardo_path, 'rb') as f:
                    cell_data = f.read(bytes_to_read)
                    for i in range(citta_active_cells):
                        offset = i * self.STRUCT_SIZE
                        if offset + self.STRUCT_SIZE <= len(cell_data):
                            cx, cy, mass, is_queen, _pad = struct.unpack('<HHhBB', cell_data[offset:offset+self.STRUCT_SIZE])
                            if mass != 0:
                                alive_count += 1
                                # [A21] Đồng nhất 1:1 từ Cakkhu - Phóng đại theo tỷ lệ HUD/MAP
                                screen_x = int(cx * self.HUD_W / self.MAP_W)
                                screen_y = int(cy * self.HUD_H / self.MAP_H)
                                
                                if 0 <= screen_x < self.HUD_W and 0 <= screen_y < self.HUD_H:
                                    if is_queen >= 2:
                                        # Nữ hoàng (Queen) - Màu tím, bán kính 5 (Giống file cũ)
                                        cv2.circle(frame, (screen_x, screen_y), 5, (255, 0, 255), -1)
                                        cv2.putText(frame, "QUEEN", (screen_x-15, screen_y-10), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 0, 255), 1)
                                    else:
                                        # Ong thợ (Worker) - Đỏ (Khỏe), Vàng (Đau)
                                        # Bán kính 2 (Giống hệt file cũ để đảm bảo kích thước bạn muốn)
                                        color = (0, 0, 255) if mass > 0 else (0, 255, 255)
                                        cv2.circle(frame, (screen_x, screen_y), 2, color, -1)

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

        cv2.putText(hud, "=== KARMA LOGS ===", (panel_x, 130), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 255), 2)
        y_offset = 160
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
