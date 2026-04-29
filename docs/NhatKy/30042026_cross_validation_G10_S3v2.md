# ĐỐI CHIẾU CHÉO LẦN CUỐI — G10 + S3v2
> **Ngày:** 30/04/2026, 02:35
> **Mục đích:** Tìm lỗ hổng trước khi merge

---

## I. G10 — MOVEMENT TAX

### Luồng dữ liệu hiện tại (trước G10):

```
Citta (citta_vithi.cpp):
  180: scar = void[1]
  181: mass = citta_select(scar > 0, -scar, 1)   ← SCAR MASS
  182: kaya_cakkhu_set_mass(i, mass)               ← GHI VÀO KAYA

Kaya (cakkhu_stub.c):
  228: my_mass = retina[cell_idx].mass             ← ĐỌC TỪ CITTA
  230: tension = citta_select(my_mass < 0, -my_mass, 0)
  242: step = 1 + hunger_boost + fear_boost
  252: dx = dx * step                              ← DI CHUYỂN
  (không trừ gì)

Citta (citta_vithi.cpp):
  186: ojas = kaya_cakkhu_read(i)                  ← ĐỌC TỪ KAYA (chứa step?)
  226: ojas_pos/neg → Reserve ±1                   ← S1 RESERVE
```

### 🔴 LỖ HỔNG 1: `step` KHÔNG QUAY VỀ CITTA

`kaya_cakkhu_read()` trả về `ojas` (giá trị thức ăn), **KHÔNG** trả về `step` (bước chân). Citta không biết cell vừa bước bao xa.

**Phương án A (Ghi step vào mass):** XUNG ĐỘT! `mass` hiện đang chứa Scar Mass (`-scar`). Nếu ghi đè `step` vào `mass`, Scar Mass Gravity (#26) sẽ vỡ.

**Phương án B (Trừ trong Kaya):** Cần thêm field mới vào `CakkhuState` — vi phạm A17 (Zero-Heap, cấu trúc cố định).

**Phương án C (Trừ gián tiếp qua Ojas):** `kaya_cakkhu_read()` trả về `eff_ojas`. Nếu ta trừ `step >> 1` trước khi return:
```c
// cakkhu_stub.c:272 — PHƯƠNG ÁN C
int move_cost = step >> 1;  // 0, 0, 1, 1, 2
ret_ojas = best - move_cost;
```
Ojas giảm → Reserve giảm tự nhiên (S1). KHÔNG cần sửa cấu trúc. KHÔNG cần field mới.

### ✅ PHƯƠNG ÁN C LÀ TỐI ƯU

| Tiêu chí | A | B | C |
|---|---|---|---|
| Sửa struct? | ❌ Xung đột mass | ❌ Thêm field | ✅ Không |
| Sửa file? | 2 file | 2 file | **1 file** (cakkhu_stub.c) |
| A17 (Zero-Heap)? | ✅ | ❌ Vi phạm | ✅ |
| A33 (Branchless)? | ✅ | ✅ | ✅ |
| Backward compatible? | ❌ | ❌ | ✅ (move_cost=0 khi step≤1) |

### RAW DIFF CHO PHƯƠNG ÁN C:

```diff
 // cakkhu_stub.c — Trước dòng return ret_ojas (dòng 275)
+  // [G10] Movement Tax: Di chuyển tốn Ojas (trừ trước khi trả về Citta)
+  // move_cost = step >> 1. Đứng yên (step=0,1) → cost=0. Đói+sợ (step=4) → cost=2=ALPHA
+  // Axiom: A21 (Bảo toàn), A40 (step=f(tension,ojas)), A34 (Locality)
+  // Hằng số: >> 1 = MOVEMENT_TAX_SHIFT. max_cost = INVARIANT_PILLARS >> 1 = 2 = ALPHA
+  int move_cost = step >> 1;
+  ret_ojas = ret_ojas - move_cost;

   return ret_ojas;
```

### 🔴 LỖ HỔNG 2: Queen miễn thuế ĐÚNG hay SAI?

Hiện tại Queen luôn `step = 1` (dòng 246). Với Phương án C:
```
Queen: step = 1 → move_cost = 1 >> 1 = 0 → Miễn thuế tự nhiên
```
✅ **ĐÚNG.** Queen đứng yên (bệ vệ), không tốn Ojas. Sinh học: Ong Chúa được Ong Thợ nuôi.

### 🟡 LỖ HỔNG 3: Jitter có tốn thuế?

Khi `no_diff = 1` (vùng phẳng), cell jitter ±1 pixel thay vì di chuyển step pixel. Nhưng `move_cost` vẫn tính từ `step` (dù dx/dy bị override bởi jitter).

```c
// dòng 251-253
int no_diff = (diff == 0);
dx = citta_select(no_diff, jitter_x, dx * step);
dy = citta_select(no_diff, jitter_y, dy * step);
```

Khi `no_diff = 1`: dx/dy = ±1 nhưng `step` vẫn = 1-4 → `move_cost` vẫn tính từ step gốc.

**Cần sửa:** `move_cost` nên tính từ **khoảng cách thực tế**, không phải step:
```c
int actual_step = citta_select(no_diff, 1, step);  // jitter = 1 pixel
int move_cost = actual_step >> 1;  // jitter: cost = 0
```
✅ **Jitter miễn thuế** (cost = 0) = Đứng yên dao động nhiệt = Không tốn ATP. ĐÚNG sinh học.

### RAW DIFF CHỈNH SỬA:

```diff
+  // [G10] Movement Tax: Tính từ khoảng cách thực tế
+  int actual_step = citta_select(no_diff, 1, step);
+  int move_cost = actual_step >> 1;
+  ret_ojas = ret_ojas - move_cost;

   return ret_ojas;
```

---

## II. S3v2 — BẢN LƯU KẺ MẠNH NHẤT

### 🟡 LỖ HỔNG 4: `seg_size` logic khi N=1

```cpp
int seg_size = citta_select(
    zen::genome::active_cell_count > zen::config::math::ZENO_SCAR_FLOOR,
    zen::genome::active_cell_count, 1);
```

Khi `active_cell_count > 63`: `seg_size = active_cell_count` → for loop: `q = active_cell_count` → `q < active_cell_count` = false → **Không chạy** → `best = Cell 0` ✅

Khi `active_cell_count <= 63`: `seg_size = 1` → for loop: `q = 1, 2, 3...` → **QUÉT TOÀN BỘ CELLS!**
- Đây sẽ quét hàng trăm ngàn cells mỗi tick → 🔴 **HIỆU NĂNG THẢM HỌA**

**Sửa:** Khi `active_cell_count <= 63`, quần thể quá nhỏ (sắp chết), không cần quét — giữ Cell 0:
```cpp
int seg_size = zen::genome::active_cell_count;  // Luôn = toàn bộ cells
// → for loop chạy 0 lần (vì q = active_cell_count >= active_cell_count)
// → best = Cell 0 (backward compatible)
// Khi Multi-Queen: seg_size = active_cell_count / N_queens (từ G1)
```

**Vì G1 chưa merge**, S3v2 nên dùng `seg_size = active_cell_count` (toàn bộ = 1 segment):
```diff
-      int seg_size = citta_select(
-          zen::genome::active_cell_count > zen::config::math::ZENO_SCAR_FLOOR,
-          zen::genome::active_cell_count, 1);
+      // [S3v2] Khi G1 chưa merge: 1 segment duy nhất → quét 0 lần → Cell 0
+      // Khi G1 merge: seg_size = active_cell_count / N_queens
+      int seg_size = zen::genome::active_cell_count;
```
**Kết quả:** For loop chạy 0 lần → `best = Cell 0` → Backward compatible 100%. Khi G1 merge sau, chỉ cần thay `seg_size`.

### ✅ LỖ HỔNG 5: Reboot load — Đọc DNA ai?

```cpp
// citta_vithi.cpp:116
zen::genome::dna_load_from_eeprom();
zen::genome::mandala_grid[0] = zen::genome::current_dna;  // Load vào Cell 0
```

S3v2 GHI DNA Queen mạnh nhất, nhưng LOAD vẫn nạp vào Cell 0. Đúng không?
- **Đúng.** Reboot = bắt đầu lại từ 1 Queen duy nhất. DNA mạnh nhất được nạp vào Cell 0 (Queen Thủy Tổ). Từ đó sinh sản ra mandala mới.
- Không cần sửa phía load. ✅

---

## III. TỔNG KẾT LỖ HỔNG

| # | Lỗ hổng | Sandbox | Mức | Giải pháp |
|---|---|---|---|---|
| 1 | step không quay về Citta | G10 | 🔴 | Phương án C: trừ Ojas trước return |
| 2 | Queen miễn thuế | G10 | ✅ | Tự nhiên (step=1 → cost=0) |
| 3 | Jitter tốn thuế sai | G10 | 🟡 | Dùng `actual_step` thay `step` |
| 4 | seg_size=1 quét toàn grid | S3v2 | 🔴 | Dùng `seg_size = active_cell_count` |
| 5 | Reboot load vào Cell 0 | S3v2 | ✅ | Đúng thiết kế |

### RAW DIFF CUỐI CÙNG (đã sửa lỗ hổng)

**G10 — 1 file, 1 điểm chèn:**
```diff
 // cakkhu_stub.c — TRƯỚC dòng "return ret_ojas;" (dòng 275)
+  // [G10] Movement Tax: Di chuyển tốn Ojas. Jitter miễn thuế.
+  // actual_step: di chuyển thật = step, jitter = 1 (cost=0)
+  // move_cost = actual_step >> 1. max = 4>>1 = 2 = ALPHA
+  // Axiom: A21, A40, A34. Hằng số: >>1 = MOVEMENT_TAX_SHIFT. 0 Magic Number.
+  int actual_step = citta_select(no_diff, 1, step);
+  int move_cost = actual_step >> 1;
+  ret_ojas = ret_ojas - move_cost;
+
   return ret_ojas;
```

**S3v2 — 1 file, 1 block thay thế:**
```diff
 // citta_vithi.cpp — Block S3 (dòng 716-742)
 // Xem S3v2 sandbox (đã sửa seg_size)
+      int seg_size = zen::genome::active_cell_count;
```
