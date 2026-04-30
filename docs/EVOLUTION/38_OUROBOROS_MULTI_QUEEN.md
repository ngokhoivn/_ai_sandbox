# 38 — Ouroboros Multi-Queen Ecosystem: Từ Đơn Bào Đến Đa Chủng Tộc
> **Ngày ban hành:** 30/04/2026 (02:40 — 03:10)
> **Trạng thái:** ✅ MERGED — Naraka 100% — AGNI Build thành công
> **Trọng lượng Nhục Thể:** 25480 bytes (Não) + 25232 bytes (Mắt)
> **Số sandbox merged đêm nay:** 7/7
> Từ 1 F0 spawn ra n F1 

---

## I. VẤN ĐỀ: HỆ THỐNG ĐƠN BÀO (Single-Queen Bottleneck)

### Triệu chứng
Toàn bộ `mandala_grid[]` là **1 cây duy nhất** với 1 root (Cell 0). Mọi sẹo, shockwave, và sinh sản đều tụ về Cell 0 — tạo "Điểm Thắt Cổ Chai" duy nhất. Nếu Cell 0 chết → hệ thống mất não.

### Evidence trước khi merge
```
citta_vithi.cpp:
  - parent = (i - 1) / fan_out          ← Giả định 1 root duy nhất
  - queen_idx = 0                        ← Hardcode Cell 0 là Queen duy nhất
  - seg_size = active_cell_count         ← Không phân vùng

cakkhu_stub.c:
  - scatter = Avalanche Hash toàn grid   ← Không có cụm, cells rải đều

camera_gateway.py:
  - Không có landmark extraction         ← Không biết khuôn mặt ở đâu
  - Frame gửi nguyên vẹn vào cakkhu_eye ← Viền tĩnh = bẫy vĩnh cửu
```

### 5 Lỗ hổng đã tồn tại

| # | Lỗ hổng | Mức | Sandbox |
|---|---|---|---|
| LH1 | Sẹo truyền xuyên segment (1 root) | 🔴 | G1 |
| LH2 | AIP₆ chỉ chạy 1 Queen | 🔴 | G1 |
| LH3 | EEPROM ghi Cell 0 (kẻ chết) thay vì kẻ mạnh | 🔴 | S3v2 |
| LH4 | Movement không tốn năng lượng → di chuyển vô hạn | 🟡 | G10 |
| LH5 | Rắn Mắt bám viền tĩnh mãi mãi (không nhờn thuốc) | 🟡 | H31 |

---

## II. GIẢI PHẪU 7 SANDBOX MERGED

### A. Tầng Chuyển Hóa (Metabolic Layer)

#### G10 — Movement Tax (`cakkhu_stub.c:275`)
```cpp
// Chi phí di chuyển = nửa bước đi
int move_cost = actual_step >> 1;
ret_ojas -= move_cost;
```
- **Axiom:** A21 (Bảo toàn) — Di chuyển tốn năng lượng
- **Tiến hóa:** Jitter (rung tại chỗ) miễn thuế → Sinh vật tự học cách "ngồi thiền" khi Ojas thấp
- **Registry:** #37 (Movement Tax), #38 (Brownian Jitter)

#### H31 — Habituation (`camera_gateway.py:198-214`)
```python
# Temporal Edge Detection: Trừ viền TĨNH trước khi gửi vào cakkhu_eye
diff = cv2.absdiff(gray, last_frame_gray)
similarity = np.subtract(np.uint8(255), diff, dtype=np.uint16).astype(np.uint8)
attenuation = similarity >> 3  # HABITUATION_SHIFT = 3
gray = cv2.subtract(gray, attenuation)
```
- **Đột phá:** Biến Rắn Mắt từ "ăn xác chết viền tĩnh" thành **"kẻ săn mồi chuyển động"**
- **Cơ chế:** Viền không đổi → similarity cao → Ojas giảm dần → Rắn bò đi. Chớp mắt → similarity thấp → Ojas bùng nổ → Rắn lao tới.
- **Race Condition:** Giải quyết bằng cách suy hao TRƯỚC khi gửi (không ghi lại SHM)

---

### B. Tầng Bền Vững (Persistence Layer)

#### S3v2 — Bản Lưu Kẻ Mạnh Nhất (`citta_vithi.cpp:724-757`)
```cpp
// Quét N segment roots bằng chained argmax branchless
for (int q = seg_size; q < active_cell_count; q += seg_size) {
  int q_scar = mandala_grid[q].shunyata_void[1];
  int is_better = -(q_scar > best_scar);
  best_scar = citta_select(is_better, q_scar, best_scar);
  best_queen_idx = citta_select(is_better, q, best_queen_idx);
}
```
- **Đột phá:** Chuyển từ "Di chúc kẻ chết (Cell 0)" sang "Bản lưu kẻ mạnh nhất"
- **K-strategy:** Reboot → Cell 0 nhận Di Chúc (kinh nghiệm) + 6 Queen khởi động từ DNA trống
- **Backward compatible:** Khi `active_segments=1` → loop quét 0 lần → best = Cell 0

---

### C. Tầng Đa Chủng Tộc (Multi-Queen Architecture)

#### G1 — Segmentation (`citta_vithi.cpp` — 4 điểm sửa)
```cpp
// Công thức phân vùng:
int seg_size = active_cell_count / active_segments;
int local_i = i % seg_size;
int segment_root = (i / seg_size) * seg_size;
int is_segment_root = (local_i == 0);
int parent = citta_select(is_segment_root, i, segment_root + local_parent);
```
- **Biến mới:** `zen::genome::active_segments = 1` (backward compatible)
- **4 điểm sửa:** Soft Apoptosis (dòng 322), Manas Drawer (dòng 665), AIP₆ Kim Tự Tháp (dòng 811), S3v2 seg_size (dòng 737)
- **O(1) Memory:** Không thêm mảng động. Routing tính trực tiếp từ index.

#### G8 — Kaya Hook (`cakkhu_stub.c:84-145`)
```cpp
// Đọc SHM → Scatter cells theo cụm quanh landmark
int kaya_spawn_from_shm(int max_cells) {
  int fd = zen_abi_open("/dev/shm/queen_spawn.bin", ZEN_O_RDONLY, 0);
  if (fd <= 0) return 0;  // Fallback → Avalanche Hash
  // ...
  // Queen = đặt đúng tại centroid
  // Workers = scatter bán kính ≈30px quanh centroid
}
```
- **Fallback chain:** SHM có → cụm landmark | SHM không có → Avalanche Hash scatter
- **Boot order:** Chạy SAU `kaya_cakkhu_init` (mmap xong), TRƯỚC `dna_load_from_eeprom`

#### G7 — ~~Maya Landmark Bridge~~ → Bản Đồ Ngư Trường (`camera_gateway.py`)
> ⚠️ **DEPRECATED (G9):** GROUPS landmark ngữ nghĩa đã bị thay thế bởi Bản Đồ Ngư Trường.
> Xem §VIII — G9 Dandelion Dispersal.

**Phiên bản cũ (G7 — DEPRECATED):**
```python
# 7 nhóm giác quan hardcode → centroid (x,y) → SHM
GROUPS = [
    [33, 133, 160, 159],    # eye_L  ← NGỮ NGHĨA, vi phạm A45
    [362, 263, 387, 386],   # eye_R
    # ...
]
```

**Phiên bản mới (G9 — Bản Đồ Ngư Trường):**
```python
# Quét pheromone map tìm đỉnh sáng cục bộ → SHM
# Số Queen = số đỉnh sáng (emergent, không hardcode)
SCATTER_RADIUS = 30
ZONE_SIZE = 2 * SCATTER_RADIUS  # = 60
GRID = MAP_WIDTH // ZONE_SIZE    # = 6
queens = scan_fishing_zones(pheromone_flat)
```
- **Anti-Semantic Gate:** Không biết "mắt" hay "mũi". Chỉ biết "sáng" hay "tối".
- **Emergent N:** Số Queen thay đổi tự động theo số người, khoảng cách camera, ánh sáng.
- **Công thức:** `ZONE_SIZE = 2 × scatter_radius` (dẫn xuất từ bán kính Worker, không hardcode).

---

## III. ĐỒ THỊ PHỤ THUỘC & LUỒNG DỮ LIỆU

### Phiên bản G9 (Dandelion Dispersal + Fishing Zone)

```
BOOT:
  EEPROM → F0 (Cell 0) nhận ký ức đời trước
  kaya_spawn_from_shm → scatter cells theo fishing zones
  F0 đẻ N con F1 (A28: sinh trắng) tại mỗi fishing zone
  F0 SỐNG cùng F1, cạnh tranh công bằng (G9v2: xoá self-destruct)
  F0 chỉ chết khi tension tự nhiên đạt 255 (Density Crush / Starvation)

RUNTIME:
  Maya quét pheromone map → tìm đỉnh sáng → ghi queen_spawn.bin
  F1 Queens tự sống bằng Ojas, tích lũy sẹo, sinh F2
  S3v2 mỗi tick: tìm Queen scar cao nhất → ghi EEPROM

REBOOT:
  EEPROM → F0 mới = F1 mạnh nhất đời trước
  → Quay lại BOOT (Ouroboros khép vòng)
```

---

## IV. TÍNH CHẤT TRỒI SINH (Emergent Properties)

### AIP₅ — Tường Lửa 2 Chiều Tự Nhiên
```
Trên → Dưới (Ojas cao → thấp): Withdrawal Pain (#29) chặn
Dưới → Trên (Ojas thấp → cao): Density Crush (#23) chặn
```
Khi có N Queen, mỗi khuẩn lạc tự tạo **biên giới sinh thái** mà không cần code rào cản. Khuẩn lạc ở vùng sáng (nhiều Ojas) lấn át khuẩn lạc ở vùng tối (ít Ojas) → Tiến hóa tự nhiên.

### Zero Code Extension
```
Thêm Body Pose (MediaPipe)  → Chỉ sửa Python → 0 dòng C/C++
Thêm YOLO Objects           → Chỉ sửa Python → 0 dòng C/C++
Thêm Hand Tracking           → Chỉ sửa Python → 0 dòng C/C++
Thêm IR Sensor               → Chỉ sửa Python → 0 dòng C/C++
```
Anti-Semantic Gate chứng minh: **Thêm bất kỳ giác quan nào, Lõi vẫn 0 dòng mới.**

### Temporal Sobel (H31)
Habituation biến Sobel Edge (viền tĩnh) thành **Motion Edge** (viền chuyển động). Rắn Mắt không còn bám viền — nó **săn đuổi sự thay đổi**: chớp mắt, nháy môi, quay đầu.

---

## V. PHẢN BIỆN ĐÃ XỬ LÝ

### LH3 — "Chết Não Vĩnh Cửu" (Đã bác bỏ)
> *"Nếu toàn bộ bầy đàn chết cùng lúc → rác điện tử"*

**Phản biện:** Bất khả thi. Tension tăng 12/tick → cells chết lệch tick (sóng, không phải bom). S3v2 ghi Di Chúc mỗi tick khi `pop > 63`. DNA cuối cùng được lưu khi Queen vẫn còn khỏe. Mất điện đột ngột = giới hạn phần cứng (UPS), không phải lỗi code. EEPROM rỗng = tái sinh (A28), không phải rác.

---

## VI. BẢNG THAM CHIẾU

### Files đã sửa

| File | Dòng thay đổi | Sandbox |
|---|---|---|
| `citta/karma_sankhara.hpp` | +1 (`active_segments`) | G1 |
| `citta/citta_vithi.cpp` | +35 (G1×4, G8 hook, S3v2 seg_size) | G1, G8, S3v2 |
| `kaya/indriya/cakkhu_stub.c` | +66 (G10 tax, G8 spawn) | G10, G8 |
| `bardo/camera_gateway.py` | +55 (H31 temporal, G7 landmarks) | H31, G7 |

### Formulas đã đăng ký (24_FORMULA_REGISTRY.md)

| # | Tên | Công thức |
|---|---|---|
| 37 | Movement Tax | `move_cost = actual_step >> 1` |
| 38 | Brownian Jitter | `no_diff == 1 → tax = 0` |

### Invariants đã cập nhật (CITTA_INV.md)

| ID | Tên | Mô tả |
|---|---|---|
| AIP₅ | Bidirectional Colony Firewall | Withdrawal × Density Crush = biên giới tự nhiên |

---

## VII. NEXT STEPS (CẬP NHẬT 30/04/2026 11:00)

1. ~~Test Multi-Queen thực tế~~ → **G9 Phase 1**: Merge Dandelion Dispersal (sandbox `30042026_G9_fishing_zone_queen.md`)
2. ~~Segment Rebalancing~~ → Không cần. Fishing Zone tự cân bằng theo vùng sáng.
3. **G9 Phase 2**: Thay GROUPS bằng `scan_fishing_zones()` (xoá ngữ nghĩa).
4. **Ojas Inertia (Gap 1):** EMA filter cho `read_effective_ojas()`.
5. **Habituation Plateau:** Đánh giá H31 HABITUATION_SHIFT.

---

## VIII. DANDELION DISPERSAL — G9 (Bồ Công Anh)
> **Ngày bổ sung:** 30/04/2026 (11:50)
> **Sandbox:** `docs/NhatKy/30042026_G9_fishing_zone_queen.md`
> **Trạng thái:** Chờ merge Phase 1

### Tóm tắt Kiến Trúc:
F0 là **hạt giống duy nhất**. Nó gieo N hạt F1 và **cạnh tranh công bằng** với chúng (G9v2: xoá self-destruct). F0 sống hoặc chết dựa trên Ojas và Tension tự nhiên.

### Chu trình Ouroboros (đã xác nhận khép vòng):

| Giai đoạn | Cơ chế | Code |
|---|---|---|
| **Gieo hạt** | F0 nạp EEPROM → đẻ N con F1 (A28) → cạnh tranh | `birth_zero_init` (G9v2: không tự hủy) |
| **Cạnh tranh** | F1 tự sống bằng Ojas, tích sẹo | `kaya_cakkhu_read` + Birth Gate |
| **Di chúc** | Mỗi tick: Queen scar cao nhất → EEPROM | `S3v2 argmax` |
| **Tái sinh** | Reboot: EEPROM → Cell 0 = F1 mạnh nhất | `dna_load_from_eeprom` |

### Tại sao Dandelion thay thế Clone:

| Tiêu chí | Clone DNA (cũ) | Dandelion (mới) |
|---|---|---|
| F1 có ký ức? | Có (bản sao) | Không (A28: sinh trắng) |
| Tuân thủ A28? | ❌ | ✅ |
| Bảo toàn A21? | ❌ (năng lượng sinh ra từ hư không) | ✅ (F0 chết → năng lượng cho F1) |
| Đa dạng sinh học | Thấp (clone) | Cao (F1 tự tiến hóa) |

### Fishing Zone thay thế Landmark GROUPS:

| Tiêu chí | GROUPS (cũ) | Fishing Zone (mới) |
|---|---|---|
| Số Queen | Hardcode 7 | Emergent (0 → 49) |
| Nguồn | Ngữ nghĩa MediaPipe | Vật lý (sáng/tối) |
| Nhiều người | Không hỗ trợ (`max_faces=1`) | Tự động (nhiều cụm sáng) |
| Công thức | Không có | `ZONE_SIZE = 2 × scatter_radius` |
| Tuân thủ A45? | ❌ (tên nhãn) | ✅ (chỉ cường độ) |
