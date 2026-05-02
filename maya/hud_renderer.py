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
        
        # Resize frame gốc lên kích thước HUD trước khi chiếu Overlay
        frame = cv2.resize(frame, (self.HUD_W, self.HUD_H))
        
        # 1. Overlay Mùi (Pheromone) -> BLUE
        if ph_array is not None:
            ph_ant_resized = cv2.resize(ph_array, (self.HUD_W, self.HUD_H), interpolation=cv2.INTER_NEAREST)
            frame[:, :, 0] = np.clip((frame[:, :, 0] >> 2).astype(np.int16) + ph_ant_resized, 0, 255).astype(np.uint8)
            
        # 2. Overlay Thức Ăn (Ojas) -> GREEN
        if ojas_array is not None:
            ojas_resized = cv2.resize(ojas_array, (self.HUD_W, self.HUD_H), interpolation=cv2.INTER_NEAREST)
            frame[:, :, 2] = frame[:, :, 2] >> 2 # Kênh Red tối đi để ưu tiên Green
            frame[:, :, 1] = np.clip((frame[:, :, 1] >> 2).astype(np.int16) + ojas_resized, 0, 255).astype(np.uint8)

        # 3. Overlay Vùng Độc Chăn thả (Grazing) -> RED
        if grazing_regen is not None:
            grazing_resized = cv2.resize(grazing_regen.reshape((self.MAP_H, self.MAP_W)), (self.HUD_W, self.HUD_H), interpolation=cv2.INTER_NEAREST)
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
                                screen_x = int(cx * self.HUD_W / self.MAP_W)
                                screen_y = int(cy * self.HUD_H / self.MAP_H)
                                if 0 <= screen_x < self.HUD_W and 0 <= screen_y < self.HUD_H:
                                    if is_queen >= 2:
                                        # [AIP5] Nữ Hoàng 5 Chiều - Màu tím
                                        cv2.circle(frame, (screen_x, screen_y), 5, (255, 0, 255), -1)
                                        cv2.putText(frame, "QUEEN 5D", (screen_x-15, screen_y-10), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 0, 255), 1)
                                    else:
                                        # Ong thợ - Chấm đỏ li ti
                                        cv2.circle(frame, (screen_x, screen_y), 1, (0, 0, 255), -1)

        # 5. Khởi tạo màn hình chính (HUD)
        hud = np.zeros((self.HUD_H, 1100, 3), dtype=np.uint8)
        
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
        cv2.putText(hud, "=== CITTA STATS ===", (820, 30), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 255), 2)
        cv2.putText(hud, f"Kien C++: {alive_count:,} hat", (820, 60), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)
        cv2.putText(hud, f"Luc Cang: {citta_tension}", (820, 90), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 0, 255) if citta_tension > 50 else (0, 255, 0), 1)

        cv2.putText(hud, "=== KARMA LOGS ===", (820, 130), cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 255), 2)
        y_offset = 160
        for log in citta_logs[-15:]:
            display_log = log[:35] + ".." if len(log) > 35 else log
            cv2.putText(hud, display_log, (820, y_offset), cv2.FONT_HERSHEY_SIMPLEX, 0.45, (200, 200, 200), 1)
            y_offset += 20

        # Input Box
        cv2.rectangle(hud, (810, 540), (1090, 590), (30, 30, 30), -1)
        cv2.putText(hud, "[TAT RAC]:", (820, 560), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 255), 1)
        cv2.putText(hud, f"{current_input}_", (820, 580), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 0, 255), 2)
        
        return hud
