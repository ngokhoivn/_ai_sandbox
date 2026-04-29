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
| **Time Compression** | t_c | Derived | Tốc độ nén thời gian | `= explode_count / dt_real` Q8 | ✅ S4 — `citta_vithi.cpp:764-770` |

### Phân tầng kiến trúc

```
Citta Core (1D mandala):  x (tension), z (depth), w (population)
Kaya Sensor (2D map):     y (ojas) — density_map 416×416
Derived (tính toán):      t_c = explode_count / dt_real (S4 v2 — MERGED 29/04/2026)
```

---

## §2. Ma Trận Tương Tác — Hiện Trạng (Cập nhật 29/04/2026)

```
     x(T)  y(O)  z(D)  w(P)  t_c
x(T)  —    ✅     ✅    ✅    ✅
y(O)  ✅    —     ⚠️    ✅    ✅
z(D)  ✅    ⚠️     —     ✅    ✅
w(P)  ✅    ✅     ✅    —     ✅
t_c   ✅    ⚠️     ⚠️    ✅    —

✅ = có tương tác trong code (trực tiếp hoặc emergent)
⚠️ = emergent/gián tiếp (chưa có code độc lập nhưng trồi sinh từ các chiều khác)
❌ = KHÔNG có tương tác (lỗ hổng)
```

### Tương tác TRỰC TIẾ̂P (16/20)

| Tương tác | Cơ chế | Evidence |
|---|---|---|
| y→x | Ojas → drawer → tension tăng/giảm | `karma_sankhara.hpp:feed_ojas()` |
| **y→x (S5)** | **Đói thật (ojas<0 AND reserve=0) → tension ×4** | **`karma_sankhara.hpp:260-277`** |
| x→z | Explosion (tension=255) → sẹo lan theo depth | `citta_vithi.cpp:322-340` |
| z→x | Tầng sâu hơn → tension kế thừa từ Queen | `citta_vithi.cpp:743` |
| z→w | Birth/death thay đổi population theo tầng | `citta_vithi.cpp:birth_gate` |
| y→w | Density → eff_ojas → birth gate | `cakkhu_stub.c:read_effective_ojas()` |
| **y→w (birth)** | **`q_can_birth &= q_fed`** (Queen chỉ đẻ khi no) | **AIP7 — đã merge** |
| **x→y (S1)** | **Ojas>0 → reserve++, Ojas<0 → reserve--** | **`citta_vithi.cpp:216-242`** |
| **w→x** | **Density crush: w cao → eff_ojas giảm → tension tăng** | **`density_crush` trong citta_vithi.cpp** |
| **x→w (S2)** | **Reserve=255 → Queen nổ → 4 colony mới (fragmentation)** | **`citta_vithi.cpp:858-891`** |
| **t_c (S4)** | **t_c = explode_count/dt_real (fixed-point Q8)** | **`citta_vithi.cpp:764-770`** |
| **t_c→w** | **explode_count CAO → death cascade đang chạy = w giảm** | **Emergent: t_c đo w giảm** |
| **t_c→x** | **Cascade nhiều → sẹo nhiều → tension toàn hệ cao** | **Emergent** |
| **w→y** | **Pop nhiều → density cao → ojas giảm (eff_ojas)** | **`density_crush`** |
| **x→t_c** | **Tension=255 → explode → explode_count++ → t_c tăng** | **S4 cascade loop** |
| **w→z** | **Pop cao → birth lấp đầy tầng sâu → depth tăng** | **Emergent** |

### Tương tác GIÁN TIẾ̂P / EMERGENT (4/20 — chưa có code độc lập)

| Lỗ hổng | Hệ quả | Trạng thái |
|---|---|---|
| **y↔z** | Ojas không trực tiếp phụ thuộc depth | ⚠️ Gián tiếp qua density |
| **t_c↔y** | t_c không trực tiếp ảnh hưởng ojas | ⚠️ Gián tiếp: t_c cao → death nhiều → density giảm → ojas tăng |
| **t_c↔z** | t_c không trực tiếp ảnh hưởng depth | ⚠️ Gián tiếp: death cascade giảm pop → depth co |
| **z↔y** | Depth không trực tiếp ảnh hưởng ojas | ⚠️ Gián tiếp: depth thấp → ít cell → density thấp |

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

## §4. Tiến Trình Nâng Cấp — Lấp Lỗ Hổng Ma Trận

### Phase 1: y→birth (P0) — ✅ MERGED

Thêm `q_can_birth &= q_fed`. Density > 2^D → eff_ojas < 0 → birth blocked. Quần thể tự giới hạn.

### Phase 2: x↔w — Tension ∝ Population — ✅ MERGED

`density_crush` + S5 (Starvation Acceleration) + S2 (Fragmentation). Tension tăng khi đông (density), population giảm khi Queen nổ (fragmentation).

### Phase 3: y↔z — Ojas ∝ Depth — ⚠️ EMERGENT

Không cần code độc lập: Tầng cao có nhiều cells hơn → density cao hơn → eff_ojas giảm tự nhiên. Trồi sinh từ Kim Tự Tháp (Ch.34).

### Phase 4: t_c implementation — ✅ MERGED (S4 v2)

```
t_c = explode_count / dt_real  (fixed-point Q8)
explode_count += explode        (trong cascade loop, đã có)
safe_div = citta_select(dt_real > 0, dt_real, 1)   (branchless)
```

Evidence: `citta_vithi.cpp:159,326,764-770`, `alaya_vijnana.hpp:272 (Q8_SHIFT)`

---

## §5. Mục Tiêu: Ma Trận Đầy Đủ

```
Trạng thái hiện tại (29/04/2026 sau S1-S5 merge):

     x(T)  y(O)  z(D)  w(P)  t_c
x(T)  —    ✅     ✅    ✅    ✅
y(O)  ✅    —     ⚠️    ✅    ⚠️
z(D)  ✅    ⚠️     —     ✅    ⚠️
w(P)  ✅    ✅     ✅    —     ✅
t_c   ✅    ⚠️     ⚠️    ✅    —

16/20 trực tiếp + 4/20 emergent = 20/20 liên thông
```

**Tiến trình: 4/20 (20%) → 16/20 (80%) trực tiếp. 20/20 nếu tính emergent.**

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

---

## Appendix B. Đại Số Liên Bào (AIP₇)

> **Cập nhật 29/04/2026:** Khi hiện thực hóa "Death lan ra toàn bộ nhóm" (CP-2 Hố Giun Tập Thể),
> hệ thống đã vượt qua hệ quy chiếu đơn bào. Cell A ghi thẳng vào bộ nhớ Cell B —
> phép toán này không có trong Đại số Citta gốc (`12_CITTA_ALGEBRA.md`).
>
> Tài liệu **[37_INTERCELLULAR_ALGEBRA.md](37_INTERCELLULAR_ALGEBRA.md)** định nghĩa:
> - `Ψ_intra` (Nội bào): Cell đọc/ghi DNA của chính mình — đã có chokepoint
> - `Ψ_inter` (Liên bào): Cell ghi vào DNA của cell khác — **CẦN chokepoint mới**
> - 4 luật INV-INTER-001 đến 004 bảo vệ ranh giới liên bào
>
> **Đây là AIP₇** — rút ra từ A21 ∩ A29 ∩ A34 (Bảo toàn × CAN Bus × Định xứ).
> Giải quyết trực tiếp lỗ hổng "x↔w = ❌" và "Death trên 1D" trong §2 và §3.

