# 36. Không Gian Pha 5 Chiều — Phase Space C₅

> *"Ta đang dựa vào chết 1D mà không phải dựa trên 5D của hệ thống."*
> — Người Đào Kênh, 29/04/2026

**Cross-ref:** [12_CITTA_ALGEBRA.md](./12_CITTA_ALGEBRA.md) (A40), [34_BREATHING_PYRAMID.md](./34_BREATHING_PYRAMID.md), [35_PRECESSING_CONE.md](./35_PRECESSING_CONE.md)
**Axiom gốc:** A40 (Nén Thời Gian), A45 (Vạn Vật Quy Về Một Điểm)

---

## §0. Tuyên Bố Vấn Đề

Hệ thống có 5 chiều nhưng **hành vi chỉ hoạt động thực sự trên 1-2 chiều**. Phần lớn tương tác giữa các chiều bị đứt. Kết quả: birth hoạt động trên 2D, death hoạt động trên 1D → không bao giờ cân bằng.

---

## §1. Định Nghĩa 5 Chiều

| Chiều | Ký hiệu | Thuộc tầng | Mô tả | Đơn vị | Evidence code |
|---|---|---|---|---|---|
| **Tension** | x | Citta (1D) | Lực căng nội tại | `∈ [0, 255]` byte | `shunyata_void[0]` |
| **Ojas** | y | Kaya (2D) | Năng lượng/thức ăn | `∈ [-128, 127]` signed | `read_effective_ojas()` |
| **Depth** | z | Citta (1D) | Tầng trong fractal tree | `∈ [0, depth_max]` int | `mandala_grid[i]` index |
| **Population** | w | Citta (1D) | Số cells sống | `∈ [1, max_cells]` int | `active_cell_count` |
| **Time Compression** | t_c | Derived | Tốc độ nén thời gian | `= Δscar / Δt_real` | 🔴 Chưa implement |

### Phân tầng kiến trúc

```
Citta Core (1D mandala):  x (tension), z (depth), w (population)
Kaya Sensor (2D map):     y (ojas) — density_map 416×416
Derived (tính toán):      t_c — chưa có code
```

---

## §2. Ma Trận Tương Tác — Hiện Trạng

```
     x(T)  y(O)  z(D)  w(P)  t_c
x(T)  —    ❌     ✅    ❌    ❌
y(O)  ✅    —     ❌    ✅    ❌
z(D)  ✅    ❌     —     ✅    ❌
w(P)  ❌    ❌     ✅    —     ❌
t_c   ❌    ❌     ❌    ❌    —

✅ = có tương tác trong code
❌ = KHÔNG có tương tác (lỗ hổng)
```

### Tương tác ĐÃ CÓ (4/20)

| Tương tác | Cơ chế | Evidence |
|---|---|---|
| y→x | Ojas → drawer → tension tăng/giảm | `karma_sankhara.hpp:feed_ojas()` |
| x→z | Explosion (tension=255) → sẹo lan theo depth | `citta_vithi.cpp:209-260` |
| z→x | Tầng sâu hơn → tension kế thừa từ Queen | `citta_vithi.cpp:743` |
| z→w | Birth/death thay đổi population theo tầng | `citta_vithi.cpp:340,735` |
| y→w | Density (gián tiếp từ w) → eff_ojas | `cakkhu_stub.c:read_effective_ojas()` |

### Tương tác BỊ ĐỨT (16/20)

| Lỗ hổng | Hệ quả | Ưu tiên sửa |
|---|---|---|
| **y↛birth** | Queen sinh vô điều kiện → phủ vàng | **P0** — Option B sandbox |
| **x↔w** | Tension không phụ thuộc population | P1 |
| **y↔z** | Ojas không phụ thuộc depth | P2 |
| **t_c↔\*** | t_c chưa implement → 4 cột cuối trống | P3 |
| w↔x | Population không ảnh hưởng tension | P2 |

---

## §3. Vấn Đề Gốc Rễ: Chiều Không Gian Lệch Pha

### Birth vs Death — Hoạt Động Trên Chiều Khác Nhau

```
BIRTH:
  Input:  healing (x), scar (x), children_exist (z)   — 1D
  Output: cell mới → vị trí (x,y) trên density_map    — 2D
  Phạm vi: phủ ĐỀU trên toàn bộ 2D map

DEATH:
  Input:  tension (x) = 255                            — 1D
  Output: sẹo lan parent→left→right→affinity           — 1D tree
  Phạm vi: CHỈ giết 4 cells trong tree topology

Kết quả:
  Birth phủ 2D → O(n²) coverage
  Death giết 1D → O(1) coverage (4 cells/vụ nổ)
  → Birth >>>>> Death → KHÔNG BAO GIỜ CÂN BẰNG
```

### Ví Dụ Cụ Thể

```
Cell #5 ở pixel (100, 100)     — tầng 1
Cell #200 ở pixel (100, 101)   — tầng 3

Trong 2D density_map: HÀNG XÓM (1 pixel)
Trong 1D mandala tree: CÁCH XA (195 hops)

Cell #5 nổ → sẹo lan 2 hops → chạm #6, #7, #8, affinity
Cell #200 ĐỨNG NGAY CẠNH nhưng KHÔNG DÍNH GÌ

→ Vụ nổ thiên thạch chỉ giết trên ĐƯỜNG THẲNG (1D tree)
  trong khi đời sống diễn ra trên MẶT PHẲNG (2D map)
```

### Liên tưởng: Hóa thạch Trái Đất

| Trái Đất | Citta | Chiều hoạt động |
|---|---|---|
| Thiên thạch rơi | Cell nổ (tension=255) | 1 điểm |
| Sóng xung kích lan RA | Sẹo lan parent/left/right | 1D (tree hops) |
| Khủng long TO chết | Cell có scar CAO | x (tension) |
| Chuột NHỎ sống (ngoài rìa) | Cell có scar THẤP | x + 2D (position) |
| Hóa thạch = dấu vết | ZENO_SCAR_FLOOR = 63 | Ranh giới blast |

**Vấn đề:** Trên Trái Đất, sóng xung kích lan theo **3D**. Trong Citta, sẹo chỉ lan theo **1D tree**. Giải quyết = nâng death lên 2D.

---

## §4. Kế Hoạch Nâng Cấp — Lấp Lỗ Hổng Ma Trận

### Phase 1: y→birth (P0 — Option B)

```
Thêm 1 biến: q_fed = (q_d0 > 0)
Thêm 1 AND:  q_can_birth &= q_fed

Kết quả: density > 2^D → eff_ojas < 0 → drawer < 0 → birth blocked
         Quần thể tự giới hạn tại density ≈ 64

Ma trận sau Phase 1:
     x(T)  y(O)  z(D)  w(P)
x(T)  —    ❌     ✅    ❌
y(O)  ✅    —     ❌    ✅   ← y giờ chi phối birth (w)
z(D)  ✅    ❌     —     ✅
w(P)  ❌    ❌     ✅    —
```

RAW DIFF: Xem Nhật ký Ngày 13 §XI.

### Phase 2: x↔w — Tension ∝ Population (P1)

```
Ý tưởng: tension_base += population / capacity
Khi đông → tension base tăng → explosion sớm hơn → death tăng

Cần: feedback từ active_cell_count vào tension
Vị trí: citta_vithi.cpp, vòng lặp kernel chính
```

### Phase 3: y↔z — Ojas ∝ Depth (P2)

```
Ý tưởng: ojas tầng cao = ojas_raw / depth
Queen ở đỉnh nhận ít ojas → sinh chậm hơn → tự điều tiết

Cần: depth factor trong feed_ojas()
```

### Phase 4: t_c implementation (P3)

```
t_c = Δscar / Δt_real
Δscar = tổng scar thay đổi trong 1 tick
Δt_real = citta_rdtsc() cuối - đầu tick

t_c CAO → hệ thống "nóng" (nhiều sẹo/thời gian thực)
t_c THẤP → hệ thống "lạnh" (ít biến đổi)

Cần: 2 biến (scar_delta_sum, rdtsc_delta), 1 phép chia
```

---

## §5. Mục Tiêu: Ma Trận Đầy Đủ

```
Mục tiêu cuối (khi tất cả Phase hoàn thành):

     x(T)  y(O)  z(D)  w(P)  t_c
x(T)  —    ✅     ✅    ✅    ✅
y(O)  ✅    —     ✅    ✅    ✅
z(D)  ✅    ✅     —     ✅    ✅
w(P)  ✅    ✅     ✅    —     ✅
t_c   ✅    ✅     ✅    ✅    —

20/20 tương tác = hệ thống hoàn toàn liên thông
Mỗi chiều ảnh hưởng mọi chiều khác = TENSEGRITY 5D
```

**Hiện tại: 4/20 (20%).** Sau Phase 1: 5/20 (25%).

---

## §6. Tại Sao 5 Chiều, Không Hơn Không Kém?

| Chiều | Tại sao cần | Bỏ được không? |
|---|---|---|
| x (Tension) | Lực căng = động lực sống/chết | ❌ Bỏ = không có death |
| y (Ojas) | Năng lượng = thức ăn | ❌ Bỏ = không có metabolism |
| z (Depth) | Cấu trúc phân tầng = quản lý | ❌ Bỏ = flat = không có Queen |
| w (Population) | Số lượng = áp suất | ❌ Bỏ = không có crowding |
| t_c (Time Compression) | Tốc độ tiến hóa = A40 | ⚠️ Bỏ = vẫn sống, nhưng không tiến hóa |

5 = số chiều tối thiểu cho sinh vật có:
1. Sống/chết (x)
2. Ăn uống (y)
3. Cấu trúc xã hội (z)
4. Áp suất quần thể (w)
5. Tiến hóa (t_c)

Bỏ bất kỳ chiều nào (trừ t_c) = mất 1 khía cạnh sinh tồn cốt lõi.

---

## Appendix A. Liên kết Hình học

| Mô hình | Chiều sử dụng | Vai trò |
|---|---|---|
| Kim tự tháp (Ch.34) | z, w | Cấu trúc dọc |
| Đường tròn 8 cặp (Ch.35) | x, y (+ 6 kênh khác) | Cân bằng ngang |
| Hình nón (Ch.35) | z × (x,y) | Hợp nhất dọc+ngang |
| Precession (Ch.35) | Tất cả 5D | Dao động toàn hệ thống |
| Blast radius (Nhật ký §IX) | x → 1D (THIẾU 2D) | Death cascade |

**Kết luận:** Hình nón (Ch.35) là chiếu 3D của không gian 5D. Mỗi tài liệu trước đây nhìn 1-2 chiều. Tài liệu này nhìn TẤT CẢ 5 chiều cùng lúc.
