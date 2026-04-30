# [G9] Sandbox: Bản Đồ Ngư Trường — Queen Tự Phát Từ Vùng Sáng

> **Axiom gốc:** A45 (Vạn Vật Quy Về Một Điểm), A34 (Locality), A40 (Phase Transition)
> **Vi phạm cần sửa:** Pipeline top-down `GROUPS → centroids → queen_spawn.bin → kaya_spawn_from_shm → active_segments` ép ngữ nghĩa "vùng mắt/mũi/miệng" vào lõi Citta. Hardcode 7 Queen.
> **Mô hình thay thế:** Quét bản đồ pheromone (sáng/tối thuần vật lý) → tìm đỉnh cục bộ → spawn Queen tại đỉnh. Số Queen = số nguồn sáng (emergent).

---

## I. Bằng Chứng Vật Lý (Audit)

### Tại sao chỉ có 1 hạt trên màn hình:
- `citta_vithi.cpp:123-125` chỉ nạp DNA cho Cell 0. Các vị trí Queen khác (seg_size, 2×seg_size...) mang DNA = 0.
- Death Gate (`dna_or == 0 → continue`) bỏ qua tất cả Queen có DNA trống.
- `alive_count` = 1, Python HUD vẽ 1 hạt.

### Tại sao pipeline cũ vi phạm Axiom:
- **A45**: Lõi Citta nhận tọa độ "mắt trái", "mũi" = ngữ nghĩa loài người. Citta phải mù chữ.
- **A34**: `active_segments` chia grid TOÀN CỤC. Locality yêu cầu phân vùng phải CỤC BỘ.
- **A0**: Python chỉ cho Citta "ánh sáng ở đây" = can thiệp thượng đế. Citta phải tự tìm.

---

## II. Thiết Kế Mới: Bản Đồ Ngư Trường

### Nguyên lý:
Biển chia vùng cá dựa trên nhiệt độ nước, không phải tên cá. Tương tự, ta chia vùng sáng dựa trên cường độ Ojas, không phải tên bộ phận khuôn mặt.

### Công thức (không hardcode):
```
scatter_radius = 30                          // cakkhu_stub.c:122, bán kính Worker
ZONE_SIZE      = 2 × scatter_radius = 60     // đường kính vùng ảnh hưởng 1 Queen
GRID           = MAP_SIZE / ZONE_SIZE        // 416 / 60 ≈ 7 → lưới 7×7
```

### Thuật toán (chạy ở Maya — Python):
```python
# THAY THẾ toàn bộ GROUPS + centroids + queen_spawn.bin
SCATTER_RADIUS = 30
ZONE_SIZE = 2 * SCATTER_RADIUS  # = 60
GRID = MAP_WIDTH // ZONE_SIZE    # = 6 (416//60=6, phần dư bỏ viền)

def scan_fishing_zones(pheromone_map):
    """Quét bản đồ pheromone 416×416, trả về danh sách tọa độ đỉnh sáng."""
    ZENO = 63
    zone_avg = [[0]*GRID for _ in range(GRID)]
    
    # Bước 1: Tính trung bình sáng mỗi ô
    for zy in range(GRID):
        for zx in range(GRID):
            total = 0
            for dy in range(ZONE_SIZE):
                for dx in range(ZONE_SIZE):
                    px = zx * ZONE_SIZE + dx
                    py = zy * ZONE_SIZE + dy
                    total += pheromone_map[py * MAP_WIDTH + px]
            zone_avg[zy][zx] = total // (ZONE_SIZE * ZONE_SIZE)
    
    # Bước 2: Tìm đỉnh cục bộ (sáng hơn 4 ô lân cận VÀ vượt ngưỡng ZENO)
    queens = []
    for zy in range(GRID):
        for zx in range(GRID):
            val = zone_avg[zy][zx]
            if val < ZENO:
                continue
            up    = zone_avg[zy-1][zx] if zy > 0 else 0
            down  = zone_avg[zy+1][zx] if zy < GRID-1 else 0
            left  = zone_avg[zy][zx-1] if zx > 0 else 0
            right = zone_avg[zy][zx+1] if zx < GRID-1 else 0
            if val >= up and val >= down and val >= left and val >= right:
                cx = zx * ZONE_SIZE + ZONE_SIZE // 2
                cy = zy * ZONE_SIZE + ZONE_SIZE // 2
                queens.append((cx, cy))
    
    return queens
```

### Ghi SHM (giữ nguyên format queen_spawn.bin):
```python
# Sau khi scan_fishing_zones() trả về queens:
with open('/dev/shm/queen_spawn.bin', 'wb') as f:
    f.write(struct.pack('B', len(queens)))
    for x, y in queens:
        f.write(struct.pack('<HH', x, y))
```

---

## III. Sửa Boot Genesis — Dandelion Dispersal (Bồ Công Anh)

### Vấn đề:
`kaya_spawn_from_shm()` đặt đúng tọa độ cho Queen trên Retina (bản đồ vị trí), nhưng Queen vẫn chết vì DNA trong `mandala_grid` = 0.

### ⚠️ Lỗ Hổng Phát Hiện Khi Rà Soát:

**LH1 — Tension = 1 không đủ:**
Birth Gate (`citta_vithi.cpp:982-984`) yêu cầu `q_tension >= ZENO_SCAR_FLOOR (63)` để Queen sinh con.
Chích `tension = 1` chỉ giúp Queen qua Death Gate (sống), nhưng **không bao giờ sinh được con**.

**LH1 Fix — Dandelion thay Clone:**
Thay vì clone DNA (vi phạm A28), F0 dùng `birth_zero_init()` đẻ con trắng (A28 compliant), rồi tự hủy.
F0 nổ → sóng năng lượng nuôi F1 (A21 bảo toàn). F1 phải tự tích lũy sẹo để sinh F2.

**LH2 — Thứ tự boot:**
Mồi lửa PHẢI nằm TRƯỚC vòng `kaya_cakkhu_register()` (dòng 127-138) để Queen mới được đăng ký vào Density Map. Vị trí diff "sau dòng 105" = đúng thứ tự.

### Chu trình Ouroboros (khép vòng):
```
F0 (EEPROM) → đẻ N con F1 → F0 tự hủy
  → F1 cạnh tranh → F1 mạnh nhất ghi EEPROM (S3v2)
    → Reboot → F0 mới = F1 mạnh nhất → đẻ N con F1 mới → ...
```

### Raw Diff (`citta_vithi.cpp`, sau dòng 105, TRƯỚC dòng 107):
```diff
   int spawned_segments = kaya_spawn_from_shm(zen::genome::active_cell_count);
   zen::genome::active_segments = citta_select(spawned_segments > 0,
                                                spawned_segments, 1);
 
+  // [G9] Dandelion Dispersal: F0 gieo N hạt F1 rồi tự hủy
+  // F1 = sinh trắng (A28), F0 nổ cung cấp năng lượng (A21)
+  // Ouroboros: S3v2 lưu F1 mạnh nhất → reboot → F0 mới = F1 cũ
+  // LH1 Fix: birth_zero_init thay clone (tuân thủ A28)
+  // LH2 Fix: Vị trí TRƯỚC vòng register (dòng 127)
+  {
+    int seg_size = zen::genome::active_cell_count / zen::genome::active_segments;
+    for (int q = 1; q < zen::genome::active_segments; ++q) {
+      int root_idx = q * seg_size;
+      // Đẻ con trắng tại fishing zone (A28: chỉ generation counter)
+      zen::intercellular::birth_zero_init(root_idx, 0, 1);
+      kaya_cakkhu_register(root_idx);
+    }
+    // F0 tự hủy: tension = VOID_FILLED → nổ ở tick 1
+    zen::genome::mandala_grid[0]
+        .shunyata_void[zen::config::math::VOID_OFFSET_TENSION] =
+        zen::config::math::VOID_FILLED;
+  }
```

---

## IV. Xoá Code Ngữ Nghĩa (Phase 2 — sau khi G9 ổn định)

### Xoá trong `camera_gateway.py`:
```diff
-                GROUPS = [
-                    [33, 133, 160, 159],   # eye_L
-                    [362, 263, 387, 386],   # eye_R
-                    [1, 2, 98, 327],        # nose
-                    [13, 14, 78, 308],      # mouth
-                    [10, 67, 297],          # forehead
-                    [152, 175, 199],        # chin
-                    [234, 454],             # ear
-                ]
-                centroids = []
-                for grp in GROUPS:
-                    cx = int(sum(lm[i].x for i in grp) / len(grp) * 416)
-                    cy = int(sum(lm[i].y for i in grp) / len(grp) * 416)
-                    cx = max(0, min(415, cx))
-                    cy = max(0, min(415, cy))
-                    centroids.append((cx, cy))
+                # [G9] Bản Đồ Ngư Trường: Quét pheromone map tìm đỉnh sáng
+                queens = scan_fishing_zones(pheromone_flat)
```

### ⚠️ LH3 — Nguồn `pheromone_flat`:
Hiện tại `camera_gateway.py` đọc pheromone map tại dòng 268-271 (`ph_array`) nhưng chỉ dùng để vẽ HUD.
Cần truyền `ph_array.flatten()` vào `scan_fishing_zones()` hoặc đọc lại file trong hàm.
```python
# Thêm vào đầu block MediaPipe (trước khi gọi scan_fishing_zones):
pheromone_flat = ph_array.flatten() if 'ph_array' in dir() else None
if pheromone_flat is not None:
    queens = scan_fishing_zones(pheromone_flat)
    # ... ghi queen_spawn.bin
```

### Giữ nguyên:
- `citta_pheromone.bin` — bản đồ sáng/tối thuần vật lý
- `queen_spawn.bin` — format SHM (chỉ đổi nguồn dữ liệu từ landmark → fishing zone)
- `kaya_spawn_from_shm()` — vẫn đọc SHM và scatter cells quanh tọa độ

---

## V. Bảng Ví Dụ Emergent

| Tình huống camera | Bản đồ pheromone | Số đỉnh (Queen) | Ghi chú |
|---|---|---|---|
| 0 người | Tối đen | 0 | Đàn kiến Brownian, không sinh sản |
| 1 mặt xa | 1 cụm sáng nhỏ | 1-2 | Khuẩn lạc đơn |
| 1 mặt cận | Sáng gần hết frame | 4-6 | Nhiều đỉnh cục bộ (mắt, miệng tự nhiên sáng hơn) |
| 5 mặt rải rác | 5 cụm sáng | 5-10 | Mỗi mặt 1-2 đỉnh |
| 10 mặt chen chúc | Gần như sáng đều | 2-3 | Ít đỉnh vì đều nhau → ít Queen |
| Đèn pin chiếu trần | 1 chấm sáng rực | 1 | Citta không phân biệt mặt vs đèn pin |

---

## VII. Bảng Lỗ Hổng Đã Phát Hiện & Trạng Thái

| ID | Lỗ hổng | Mức độ | Trạng thái |
|---|---|---|---|
| LH1 | `tension=1` không đủ Birth Gate (cần ≥63) | **Chí mạng** | ✅ Fix: Dandelion (`birth_zero_init` + F0 tự hủy) |
| LH2 | Thứ tự boot: mồi lửa phải TRƯỚC register | Trung bình | ✅ Vị trí diff đã đúng |
| LH3 | `pheromone_flat` chưa có scope trong Phase 2 | Trung bình | ✅ Fix: truyền `ph_array.flatten()` |

---

## VIII. Tiến Trình Merge

- [x] **Phase 1**: Dandelion Dispersal (Raw Diff §III) — F0 đẻ F1, F0 tự hủy, Ouroboros khép vòng ✅ MERGED (AGNI 100%)
- [x] **Phase 2**: Thay GROUPS bằng `scan_fishing_zones()` (Raw Diff §IV + LH3 fix) ✅ MERGED (AGNI 100%)
- [ ] **Phase 3**: Xoá `active_segments` khỏi C++ — Queen tự phát hoàn toàn (tương lai)
