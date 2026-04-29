# ĐỐI CHIẾU CHÉO CỤM MULTI-QUEEN: G1 × G7 × G8
> **Ngày:** 30/04/2026, 02:56
> **Mục đích:** Thiết kế đồng bộ 3 sandbox, tìm lỗ hổng trước merge

---

## I. LUỒNG DỮ LIỆU TỔNG QUAN

```
BOOT SEQUENCE:
  ┌─────────────────────────────────────────────────────┐
  │ 1. viveka_gabhira_v2() → active_cell_count (335K)   │ citta_vithi.cpp:83
  │ 2. kaya_cakkhu_init() → mmap SHM, scatter cells     │ cakkhu_stub.c:35
  │ 3. dna_load_from_eeprom() → Cell 0 = Queen          │ citta_vithi.cpp:116
  │ 4. register density                                  │ citta_vithi.cpp:119
  └─────────────────────────────────────────────────────┘

RUNTIME:
  ┌─────────────────────────────────────────────────────┐
  │ Python (camera_gateway.py)                           │
  │   camera → frame → gray → [H31] → rgb → cakkhu_eye │
  │   cakkhu_eye → pheromone SHM                         │
  └──────────────────────┬──────────────────────────────┘
                         │ SHM
  ┌──────────────────────▼──────────────────────────────┐
  │ C (cakkhu_stub.c)                                    │
  │   read pheromone → greedy ascent → move cells        │
  └──────────────────────┬──────────────────────────────┘
                         │ retina SHM
  ┌──────────────────────▼──────────────────────────────┐
  │ C++ (citta_vithi.cpp)                                │
  │   read ojas → tension → apoptosis → birth → S3v2    │
  └─────────────────────────────────────────────────────┘
```

## II. G7 — MAYA LANDMARK BRIDGE (Python → SHM)

### Vấn đề
MediaPipe landmarks cần truyền từ Python vào C++ để spawn Queen.
Hiện tại **KHÔNG CÓ** kênh nào từ Python → C++ ngoài pheromone map.

### Thiết kế: SHM file `/dev/shm/queen_spawn.bin`

**Format (Binary, little-endian):**
```
[N:u8][x0:u16][y0:u16][x1:u16][y1:u16]...[xN-1:u16][yN-1:u16]
Total: 1 + N*4 bytes. Max N = 63 (ZENO_SCAR_FLOOR). Max size = 253 bytes.
```

Tại sao `u8` cho N? Max 63 Queen = đủ. Dùng `u8` giữ file nhỏ.

**KEY_INDICES quyết định K:**
```python
# 7 nhóm giác quan (gộp 468 landmarks thành 7 centroid)
GROUPS = {
    'eye_left':  [33, 133, 160, 159, 158, 144, 145, 153],
    'eye_right': [362, 263, 387, 386, 385, 373, 374, 380],
    'nose':      [1, 2, 98, 327],
    'mouth':     [13, 14, 78, 308],
    'forehead':  [10, 67, 297],
    'chin':      [152, 175, 199, 400],
    'ear':       [234, 454],
}
# K = 7 (hoặc ít hơn nếu landmark nào missing)
```

### RAW DIFF — `bardo/camera_gateway.py`

```diff
 # camera_gateway.py — Đầu file, sau import
+import struct
+
+QUEEN_SPAWN_SHM = '/dev/shm/queen_spawn.bin'
+
+# [G7] 7 nhóm giác quan — centroid từ MediaPipe
+LANDMARK_GROUPS = {
+    'eye_L':  [33, 133, 160, 159],
+    'eye_R':  [362, 263, 387, 386],
+    'nose':   [1, 2, 98, 327],
+    'mouth':  [13, 14, 78, 308],
+    'forehead': [10, 67, 297],
+    'chin':   [152, 175, 199],
+    'ear':    [234, 454],
+}
```

```diff
 # camera_gateway.py — Trong main(), SAU dòng resized = cv2.resize(...)
 # TRƯỚC H31 habituation block
+
+        # [G7] Maya Landmark Bridge: Ghi centroid vào SHM (1 lần/frame)
+        try:
+            import mediapipe as mp
+            if not hasattr(main, '_face_mesh'):
+                main._face_mesh = mp.solutions.face_mesh.FaceMesh(
+                    static_image_mode=False, max_num_faces=1,
+                    min_detection_confidence=0.5)
+            results = main._face_mesh.process(cv2.cvtColor(resized, cv2.COLOR_BGR2RGB))
+            if results.multi_face_landmarks:
+                lm = results.multi_face_landmarks[0].landmark
+                centroids = []
+                for group_indices in LANDMARK_GROUPS.values():
+                    cx = int(sum(lm[i].x for i in group_indices) / len(group_indices) * 416)
+                    cy = int(sum(lm[i].y for i in group_indices) / len(group_indices) * 416)
+                    cx = max(0, min(415, cx))
+                    cy = max(0, min(415, cy))
+                    centroids.append((cx, cy))
+                # Ghi SHM: [N:u8][x0:u16][y0:u16]...
+                with open(QUEEN_SPAWN_SHM, 'wb') as f:
+                    f.write(struct.pack('B', len(centroids)))
+                    for x, y in centroids:
+                        f.write(struct.pack('<HH', x, y))
+        except ImportError:
+            pass  # MediaPipe không có → G8 sẽ fallback sang blind scatter
+
```

### Anti-Semantic Gate Check

| Dữ liệu | Python biết | SHM chứa | C++ biết |
|---|---|---|---|
| "Đây là mắt trái" | ✅ | ❌ | ❌ |
| (x=120, y=85) | ✅ | ✅ | ✅ |

✅ Citta mù chữ — chỉ nhận tọa độ.

---

## III. G8 — KAYA HOOK (SHM → Spawn Queen)

### Vấn đề
Khi boot, `kaya_cakkhu_init()` scatter cells **ngẫu nhiên** bằng Avalanche Hash (dòng 69-82).
Với Multi-Queen, cần scatter cells **cụm** quanh landmark coordinates.

### Thiết kế

**Boot order (SỬA):**
```
1. viveka_gabhira → active_cell_count
2. kaya_cakkhu_init → mmap SHM
3. [G8 NEW] kaya_spawn_from_shm → Đọc queen_spawn.bin, scatter theo cụm
4. dna_load_from_eeprom → Cell 0 = Di Chúc
5. register density
```

**Fallback chain:**
```
queen_spawn.bin TỒN TẠI → Scatter theo landmark cụm (G8)
queen_spawn.bin KHÔNG TỒN TẠI → Avalanche Hash scatter (hiện tại)
```

### RAW DIFF — `kaya/indriya/cakkhu_stub.c`

```diff
 // cakkhu_stub.c — SAU kaya_cakkhu_init() (dòng 83)

+// [G8] Spawn Queen: Đọc landmark coordinates từ SHM, scatter cells theo cụm
+// Return: số segments (= số Queen). 0 nếu SHM không tồn tại → fallback.
+int kaya_spawn_from_shm(int max_cells) {
+  int fd = zen_abi_open("/dev/shm/queen_spawn.bin", ZEN_O_RDONLY, 0);
+  if (fd <= 0) return 0;  // [BYPASS_BRANCH] Không có SHM → fallback
+
+  // Đọc N (u8)
+  unsigned char n_buf[1];
+  zen_abi_read(fd, n_buf, 1);
+  int n_queens = (int)n_buf[0];
+
+  // Giới hạn: max 63 Queen, tối thiểu 1
+  int safe_n = citta_select(n_queens > 63, 63, n_queens);
+  safe_n = citta_select(safe_n < 1, 1, safe_n);
+
+  int seg_size = max_cells / safe_n;
+
+  // Đọc tọa độ và scatter cells quanh mỗi centroid
+  for (int q = 0; q < safe_n; ++q) {
+    unsigned short coords[2];
+    zen_abi_read(fd, coords, 4);
+    int cx = (int)coords[0];
+    int cy = (int)coords[1];
+
+    int start = q * seg_size;
+    int end = citta_select(q == safe_n - 1, max_cells, (q + 1) * seg_size);
+
+    // Root cell (Queen) = đặt đúng tại centroid
+    cakkhu_retina[start].x = (unsigned short)cx;
+    cakkhu_retina[start].y = (unsigned short)cy;
+    cakkhu_retina[start].mass = 1;
+
+    // Worker cells = scatter quanh centroid (bán kính ~30px)
+    for (int i = start + 1; i < end; ++i) {
+      unsigned int hash_x = (unsigned int)i * 2654435761U;
+      hash_x ^= hash_x >> 16;
+      int dx = (int)(hash_x % 61) - 30;  // [-30, +30]
+
+      unsigned int hash_y = ((unsigned int)i + (unsigned int)max_cells) * 19349663U;
+      hash_y ^= hash_y >> 16;
+      int dy = (int)(hash_y % 61) - 30;
+
+      int nx = cx + dx;
+      int ny = cy + dy;
+      nx = citta_select(nx < 0, 0, nx);
+      nx = citta_select(nx >= CAKKHU_MAP_WIDTH, CAKKHU_MAP_WIDTH - 1, nx);
+      ny = citta_select(ny < 0, 0, ny);
+      ny = citta_select(ny >= CAKKHU_MAP_HEIGHT, CAKKHU_MAP_HEIGHT - 1, ny);
+
+      cakkhu_retina[i].x = (unsigned short)nx;
+      cakkhu_retina[i].y = (unsigned short)ny;
+      cakkhu_retina[i].mass = 1;
+    }
+  }
+  zen_abi_close(fd);
+  return safe_n;
+}
```

### RAW DIFF — `citta/citta_vithi.cpp` (Boot sequence)

```diff
 // citta_vithi.cpp — SAU kaya_cakkhu_init (dòng 95-97)
   kaya_cakkhu_init(zen::genome::active_cell_count, retina_ptr);
   zen::syscall::write(zen::config::math::SYS_STDERR, "[B2] CAKKHU OK\n",
                       zen::config::math::BEACON_LEN_B2);

+  // [G8] Spawn Queens từ MediaPipe landmarks (nếu SHM tồn tại)
+  int spawned_segments = kaya_spawn_from_shm(zen::genome::active_cell_count);
+  zen::genome::active_segments = citta_select(spawned_segments > 0,
+                                               spawned_segments, 1);

   // INV-A17-V2: init 1 lần tại boot từ giá trị động thay vì gõ cứng
```

---

## IV. G1 — SEGMENTATION (Cập nhật sau đối chiếu)

G1 giờ đã rõ ràng hoàn toàn:
- `active_segments` được set bởi G8 khi boot
- `seg_size = active_cell_count / active_segments`
- Parent/Queen routing dùng `local_i = i % seg_size`

### 4 điểm sửa trong `citta_vithi.cpp` (từ G1 sandbox §7):

| Dòng | Sửa | Ưu tiên |
|---|---|---|
| 322 | `parent = segment_root + (local_i-1)/fan_out` | 🔴 Sẹo xuyên segment |
| 659 | `parent = segment_root + (local_i-1)/fan_out` | 🔴 Drawer xuyên segment |
| 809 | `for (seg) { queen_idx = seg*seg_size; }` | 🔴 AIP₆ chỉ chạy 1 root |
| 731 | `seg_size = active_cell_count / active_segments` | ✅ S3v2 đã merge, cập nhật |

### Thêm biến `active_segments` vào `karma_sankhara.hpp`:
```diff
 inline long active_cell_count = 0;
+inline int active_segments = 1;  // [G1] Default 1 = backward compatible
```

---

## V. ĐỒ THỊ PHỤ THUỘC (CẬP NHẬT)

```
G7 (Python ghi SHM)
  ↓ queen_spawn.bin
G8 (C đọc SHM → scatter cụm → set active_segments)
  ↓ active_segments
G1 (C++ routing: parent, queen_idx, AIP₆)
  ↓ seg_size
S3v2 (đã merge — chỉ cần đổi 1 dòng seg_size)
```

**THỨ TỰ MERGE:**
1. G1 trước (thêm biến + sửa 4 điểm routing) — backward compatible khi segments=1
2. G8 sau (thêm hàm spawn + boot hook) — backward compatible khi SHM không tồn tại
3. G7 cuối (Python ghi SHM) — không ảnh hưởng C/C++ nếu chưa merge

---

## VI. BẢNG LỖ HỔNG

| # | Lỗ hổng | Sandbox | Mức | Giải pháp |
|---|---|---|---|---|
| 1 | Magic number 30 (bán kính scatter) | G8 | 🟡 | `30 = ZENO_SCAR_FLOOR / 2 = 63/2 = 31 ≈ 30`. Hoặc dùng `61 = ZENO_SCAR_FLOOR - 2`. **Cần chứng minh.** |
| 2 | Magic number 61 (range scatter) | G8 | 🟡 | `61 = 2*30+1`. Phụ thuộc lỗ hổng 1. |
| 3 | `import mediapipe` mỗi frame | G7 | 🟡 | Dùng `hasattr` cache — OK, chỉ import 1 lần |
| 4 | SHM race: Python ghi queen_spawn trong khi C đọc | G7/G8 | ✅ | C đọc SHM **1 lần tại boot** trước khi Python loop bắt đầu. Không race. |
| 5 | EEPROM Di Chúc ghi Cell 0 nhưng G8 đặt Queen ≠ Cell 0 | G8/S3v2 | 🔴 | **CRITICAL** — Xem phân tích bên dưới |
| 6 | G1 `seg_size` khi N không chia hết active_cell_count | G1 | 🟡 | Segment cuối lớn hơn: `end = citta_select(q==safe_n-1, max_cells, ...)` |
| 7 | AIP₆ loop qua N segments → hiệu năng | G1 | ✅ | N ≤ 7, depth ≤ 16 → max 112 iterations/tick. Không ảnh hưởng. |

### 🔴 LỖ HỔNG 5 CHI TIẾT: EEPROM vs G8

**Hiện tại (boot):**
```
dòng 116: dna_load_from_eeprom() → Nạp Di Chúc vào current_dna
dòng 117: mandala_grid[0] = current_dna → Cell 0 = Di Chúc
```

**Sau G8 (boot):**
```
G8 spawn_from_shm() → Queen 0 tại Cell 0, Queen 1 tại Cell seg_size, ...
dna_load_from_eeprom() → Nạp Di Chúc vào current_dna
mandala_grid[0] = current_dna → CHỈ Cell 0 nhận Di Chúc
```

**Vấn đề:** Chỉ Cell 0 nhận Di Chúc. Các Queen khác (Cell seg_size, 2*seg_size...) khởi động với DNA = 0. Đúng hay sai?

**Phân tích:** **ĐÚNG THIẾT KẾ.**
- Di Chúc = DNA của Queen mạnh nhất từ lần chạy trước
- Queen 0 (Cell 0) nhận Di Chúc → Khởi động với sẹo/kinh nghiệm
- Queen 1-6 khởi động từ DNA trống → Phải tự sinh tồn từ đầu
- Đây chính là **K-strategy**: 1 Queen có kinh nghiệm + 6 Queen non tơ
- Tường Lửa AIP₅ sẽ tự quyết ai sống ai chết

**Nhưng nếu Queen 0 bị đặt ở vùng tối (landmark không chính xác)?**
- Queen 0 có Di Chúc (Reserve cao, Scar cao) → chịu được vùng tối lâu hơn
- Nếu vẫn chết → S3v2 sẽ ghi DNA Queen khác (mạnh nhất) vào Di Chúc
- Reboot tiếp theo sẽ dùng DNA Queen đã thích nghi

✅ **Lỗ hổng 5 KHÔNG phải bug — là tính năng tiến hóa.**
