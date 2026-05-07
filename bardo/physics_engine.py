import os
import numpy as np
import struct
import cv2

CAKKHU_BARDO_PATH = '/dev/shm/citta_alaya.bin'
PHEROMONE_PATH = '/dev/shm/citta_pheromone.bin'
OJAS_PATH = '/dev/shm/citta_ojas.bin'
GRAZING_PATH = '/dev/shm/citta_grazing.bin'

def calc_ant_density(citta_active_cells, map_w, map_h, struct_size, emission_rate, blur_kernel):
    ant_density = np.zeros((map_h, map_w), dtype=np.float32)
    alive_count = 0
    
    if citta_active_cells > 0 and os.path.exists(CAKKHU_BARDO_PATH):
        bytes_to_read = citta_active_cells * struct_size
        if os.path.getsize(CAKKHU_BARDO_PATH) >= bytes_to_read:
            with open(CAKKHU_BARDO_PATH, 'rb') as f:
                cell_data = f.read(bytes_to_read)
                for i in range(citta_active_cells):
                    offset = i * struct_size
                    if offset + struct_size <= len(cell_data):
                        cx, cy, mass, is_pacemaker, _pad = struct.unpack('<HHhBB', cell_data[offset:offset+struct_size])
                        if mass != 0:
                            alive_count += 1
                            if 0 <= cx < map_w and 0 <= cy < map_h:
                                ant_density[cy, cx] += emission_rate
                                
    pheromone_blurred = cv2.GaussianBlur(ant_density, (blur_kernel, blur_kernel), 0)
    b_channel = np.clip(pheromone_blurred, 0, 255).astype(np.uint8)
    
    return b_channel, alive_count

def read_pheromone_map(map_w, map_h):
    ph_size = map_w * map_h
    if os.path.exists(PHEROMONE_PATH):
        with open(PHEROMONE_PATH, 'rb') as f:
            map_bytes = f.read(ph_size)
            if len(map_bytes) == ph_size:
                return np.frombuffer(map_bytes, dtype=np.uint8).reshape((map_h, map_w))
    return None

def read_ojas_map(map_w, map_h):
    ph_size = map_w * map_h
    if os.path.exists(OJAS_PATH):
        with open(OJAS_PATH, 'rb') as f:
            ojas_bytes = f.read(ph_size)
            if len(ojas_bytes) == ph_size:
                return np.frombuffer(ojas_bytes, dtype=np.uint8).reshape((map_h, map_w))
    return None

# [EVO-43] Khuyếch tán Ojas (Ánh sáng lan tỏa) và phân hủy Parabol
def diffuse_ojas(ojas_field, face_mask, buildup_rate, decay_k, min_decay, blur_kernel):
    # 1. Bơm Ojas tại vị trí có mặt người (Face ON)
    ojas_field[face_mask > 0] += buildup_rate
    
    # [FIX #1] CHẶN tại 255 TRƯỚC KHI blur để tránh bão hòa toàn bản đồ
    np.clip(ojas_field, 0.0, 255.0, out=ojas_field)
    
    # 2. Khuyếch tán (Gió thổi lan Ojas)
    if blur_kernel > 0:
        ojas_field = cv2.GaussianBlur(ojas_field, (blur_kernel, blur_kernel), 0)
        
    # 3. Phân hủy Parabol: k * sqrt(255 - y). Càng ít Ojas, tan càng nhanh.
    decay = np.sqrt(np.maximum(255.0 - ojas_field, 0.0)) * decay_k + min_decay
    ojas_field -= decay
    
    # 4. Giới hạn [0, 255]
    np.clip(ojas_field, 0.0, 255.0, out=ojas_field)
    
    return ojas_field, ojas_field.astype(np.uint8)

# [FIX #2] Ghi Ojas đã khuếch tán trực tiếp vào SHM (bypass eye_process C++)
def write_ojas_shm(ojas_uint8, map_w, map_h):
    ph_size = map_w * map_h
    if os.path.exists(OJAS_PATH):
        with open(OJAS_PATH, 'r+b') as f:
            f.write(ojas_uint8.tobytes()[:ph_size])

# [EVO-42] Tái sinh mặt đất: Bốc hơi chất độc chăn thả (Grazing) theo thời gian
def regen_grazing(map_w, map_h, regen_rate, face_mask=None):
    ph_size = map_w * map_h
    regen = None
    if os.path.exists(GRAZING_PATH):
        with open(GRAZING_PATH, 'r+b') as f:
            g_buf = bytearray(f.read(ph_size))
            if len(g_buf) == ph_size:
                g_arr = np.frombuffer(g_buf, dtype=np.uint8).copy()
                
                # 1. Bay hơi tự nhiên (Theo rate từ Matrix)
                g_arr = np.clip(g_arr.astype(np.int16) - regen_rate, 0, 255).astype(np.uint8)
                
                # 2. [EVO-44] Rupa (Face) xóa độc lập tức khi lướt qua (Yêu cầu F0)
                if face_mask is not None:
                    # Flatten face_mask if it's 2D to match g_arr
                    mask_flat = face_mask.flatten()
                    g_arr[mask_flat > 0] = 0
                
                regen = g_arr
                f.seek(0)
                f.write(regen.tobytes())
    return regen
