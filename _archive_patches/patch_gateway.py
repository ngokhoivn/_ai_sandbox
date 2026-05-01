import re

with open('bardo/camera_gateway.py', 'r') as f:
    content = f.read()

# Fix 1: Stop scan_fishing_zones from overwriting active_segments and queen_spawn.bin constantly
# We just comment out the part that overwrites queen_spawn.bin in the while loop
# because C++ only reads it at boot anyway, and rewriting it just desyncs active_segments.
content = content.replace(
    """                if len(queens) > 0:
                    with open('/dev/shm/queen_spawn.bin', 'wb') as f:
                        f.write(struct.pack('B', len(queens)))
                        for x, y in queens:
                            f.write(struct.pack('<HH', x, y))
                    main.active_segments = len(queens)""",
    """                if len(queens) > 0:
                    # [INV-MAYA-061] KHÔNG ghi đè queen_spawn.bin trong runtime vì C++ chỉ đọc 1 lần lúc boot!
                    # Việc ghi đè liên tục chỉ làm Python tự desync active_segments và gây lỗi "Queen Nhảy".
                    # main.active_segments phải giữ nguyên như lúc boot!
                    pass"""
)

# Fix 2: Re-apply Numpy for rendering (The correct way)
old_render = """        if citta_active_cells > 0 and os.path.exists(cakkhu_bardo_path):
            bytes_to_read = citta_active_cells * 6
            if os.path.getsize(cakkhu_bardo_path) >= bytes_to_read:
                with open(cakkhu_bardo_path, 'rb') as f:
                    # Mỗi cell là CakkhuState (6 bytes: x(2), y(2), mass(2))
                    cell_data = f.read(bytes_to_read)
                    for i in range(citta_active_cells):
                        offset = i * 6
                        if offset + 6 <= len(cell_data):
                            cx, cy, mass = struct.unpack('<HHh', cell_data[offset:offset+6])
                            if mass != 0:
                                # Tọa độ map là 416x416, màn hình là 800x600
                                screen_x = int(cx * 800 / 416)
                                screen_y = int(cy * 600 / 416)
                                if 0 <= screen_x < 800 and 0 <= screen_y < 600:
                                    seg_size = citta_active_cells // main.active_segments if getattr(main, 'active_segments', 1) > 0 else citta_active_cells
                                    is_queen = (seg_size > 0 and i % seg_size == 0 and i // seg_size < getattr(main, 'active_segments', 1))
                                    if is_queen:
                                        # [AIP₅] Ong Chúa (Queen) - Màu tím, to và có nhãn
                                        cv2.circle(frame, (screen_x, screen_y), 5, (255, 0, 255), -1)
                                        cv2.putText(frame, "QUEEN", (screen_x-15, screen_y-10), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 0, 255), 1)
                                    else:
                                        # Ong Thợ (Worker) - Đỏ (Khỏe), Vàng (Đau/Sẹo)
                                        color = (0, 0, 255) if mass > 0 else (0, 255, 255)
                                        cv2.circle(frame, (screen_x, screen_y), 2, color, -1)"""

new_render = """        if citta_active_cells > 0 and os.path.exists(cakkhu_bardo_path):
            file_size = os.path.getsize(cakkhu_bardo_path)
            if file_size > 0:
                with open(cakkhu_bardo_path, 'rb') as f:
                    cell_data = f.read(file_size)
                    dt = np.dtype([('x', '<u2'), ('y', '<u2'), ('mass', '<i2')])
                    valid_len = (len(cell_data) // 6) * 6
                    if valid_len > 0:
                        arr = np.frombuffer(cell_data[:valid_len], dtype=dt)
                        alive_indices = np.where(arr['mass'] != 0)[0]
                        
                        total_slots = len(arr)
                        active_segs = getattr(main, 'active_segments', 1)
                        seg_size = total_slots // active_segs if active_segs > 0 else total_slots
                        
                        for i in alive_indices:
                            cx = arr['x'][i]
                            cy = arr['y'][i]
                            mass = arr['mass'][i]
                            
                            screen_x = int(cx * 800 / 416)
                            screen_y = int(cy * 600 / 416)
                            
                            if 0 <= screen_x < 800 and 0 <= screen_y < 600:
                                is_queen = (seg_size > 0 and i % seg_size == 0 and (i // seg_size) < active_segs)
                                if is_queen:
                                    cv2.circle(frame, (screen_x, screen_y), 5, (255, 0, 255), -1)
                                    cv2.putText(frame, "QUEEN", (screen_x-15, screen_y-10), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 0, 255), 1)
                                else:
                                    color = (0, 0, 255) if mass > 0 else (0, 255, 255)
                                    cv2.circle(frame, (screen_x, screen_y), 2, color, -1)"""

content = content.replace(old_render, new_render)

with open('bardo/camera_gateway.py', 'w') as f:
    f.write(content)
