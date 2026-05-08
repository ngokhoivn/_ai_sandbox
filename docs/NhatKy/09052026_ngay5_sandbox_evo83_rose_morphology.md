# [SANDBOX] EVO-83: Ergodic Rose Morphology — Hình Thái Trồi Sinh Từ Quỹ Đạo
*Ngày: 09/05/2026*

> **Phụ thuộc:** EVO-50 (Rose Curve Mathematics), EVO-51 (Butterfly Wing Paradigm), EVO-76 (Amoeba Pseudopod)
> **Phủ định:** Hình tròn đồng nhất hiện tại (radius cố định, radar quét đều)
> **Axiom giao thoa:** A33 (Zero-Branching) ∩ A34 (Locality) ∩ A45 (Vạn Vật Quy Về Một Điểm)

---

## §1. Chẩn Đoán Bệnh — Rose Curve Bị Thoái Hóa

EVO-51 tuyên bố Rose Curve là **đồng thời 3 phép chiếu**: Thân xác + Cảm biến + Khí động lực.
Nhưng code hiện tại chỉ giữ lại **0.5/3**:

| Phép chiếu | Tuyên bố (EVO-51) | Thực tế Code | Bệnh |
|---|---|---|---|
| **① Cảm biến (Radar)** | Quét theo cánh hoa Rose | `cakkhu_nav.c:54-56` quét đều 8 hướng bằng `sin_fast`, KHÔNG gọi `citta_rose_point` | **Hình tròn** |
| **② Thân xác (Morphology)** | Biên dạng = `r(θ)`, va chạm bất đối xứng | `samsara_metabolism.hpp:296` dùng `cur_radius` đồng đều | **Hình tròn** |
| **③ Khí động (Thrust)** | Lực đẩy từ chênh lệch Ojas giữa các cánh | `cakkhu_nav.c:91-92` dùng `citta_sign(final_dx)` = lượng tử hóa 1px | **Vô hình** |

**Hệ quả:** Tất cả amip trông giống nhau. Không có đa dạng loài. Không có cạnh tranh hình thái. Amip không bám đường nét môi trường. Không thể tiến hóa.

---

## §2. Nền Tảng Học Thuật — 3 Trụ Cột Khoa Học

### 2.1. Dictyostelium discoideum (Sinh học Thực nghiệm)
Khi Dictyostelium bị đói, chúng phát sóng cAMP xoắn ốc. Quỹ đạo từng amip trong hệ tọa độ cực quanh tâm khối tạo thành **đường cong hoa hồng** — vì chúng dao động giữa bám gradient (hướng tâm) và quay tròn (tiếp tuyến). `k = ω_gradient / ω_rotation`. (Bonner 1947, Sgro et al. Nature 2015)

### 2.2. Lévy Flight ↔ Rose Curve Duality (Sinh thái Hành vi)
Foraging theory chứng minh sinh vật dùng Lévy flight. Khi vẽ trong tọa độ cực:
- Thức ăn dày đặc → `k` lớn → quỹ đạo gần tròn (khai thác)
- Thức ăn thưa thớt → `k` nhỏ → mũi nhọn (thăm dò)

Đây chính xác là 6 tổ hợp nóng mà EVO-50 §3.3 đã tiên đoán.

### 2.3. Ergodic Morphology (Vật lý Thống kê)
**Quỹ đạo tích lũy của sinh vật = hình dạng thực sự của nó.** Paramecium không có hình cố định — hình dạng "hiệu dụng" (effective morphology) là tập hợp vị trí pseudopod đã vươn tới trong N tick gần nhất. Nếu lấy window 256 tick, vẽ tất cả vị trí tương đối so với tâm → **Rose Curve tự trồi sinh** với `k` do trạng thái nội tại quyết định.

---

## §3. Kiến Trúc Đề Xuất — 3 Điểm Can Thiệp

### [MODIFY] `dharma/cakkhu_nav.c` — Radar quét theo Cánh Hoa

**Bệnh:** Dòng 54-56 quét đều 8 hướng bằng `sin_fast(scan_theta)`, bỏ qua `k_q4` đã tính ở dòng 38.

```c
// HIỆN TẠI (Hình tròn đều):
scan_dx = (int32_t)((((int64_t)amplitude * (int64_t)citta_q16_sin_fast(scan_theta + 16384)) + 32768) >> 16);
scan_dy = (int32_t)((((int64_t)amplitude * (int64_t)citta_q16_sin_fast(scan_theta)) + 32768) >> 16);

// ĐỀ XUẤT (Rose Curve — dùng k_q4 đã có):
int32_t rose_dx, rose_dy;
citta_rose_point(&rose_dx, &rose_dy, scan_theta, k_q4, amplitude);
scan_dx = rose_dx;
scan_dy = rose_dy;
```

**Chi phí:** ~5 dòng C. Không thêm biến, không thêm bộ nhớ. `k_q4` đã được tính ở dòng 38.

**Hiệu ứng:** Amip đói (k nhỏ) quét ít hướng (tunnel vision). Amip no (k lớn) quét rộng (toàn giác). Backward compatible: k=4 → hành vi gần giống 8 hướng đều cũ.

---

### [MODIFY] `citta/samsara_metabolism.hpp` — Tầm quét Chân Giả theo Rose

**Bệnh:** Dòng 395 `wing_amp = cur_size` — amplitude cố định đồng đều mọi hướng.

```cpp
// HIỆN TẠI (đồng đều):
int wing_amp = cur_size;

// ĐỀ XUẤT (Rose modulated):
// Amplitude = base_size × r(θ_cell) / max_r
// θ_cell xoay theo tick (đã có trong cakkhu_nav.c dòng 32)
// Hiệu ứng: Chân giả dài theo cánh Rose, ngắn ở kẽ hở
// NHƯNG: Hàm kamma_execute_movement() đã nhận amplitude tĩnh.
// → Giải pháp: Truyền k_q4 vào kamma_execute_movement() để radar tự điều chỉnh.
// → Không cần sửa metabolism.
```

**Kết luận:** Sửa ở `cakkhu_nav.c` đủ rồi, KHÔNG cần sửa metabolism. Metabolism chỉ truyền `wing_amp` (tầm với tối đa), còn hình dạng thực sự do radar quyết định.

---

### [ADD] `maya/hud_renderer.py` — Vẽ Amip bằng Rose Polyline (Quan sát)

**Bệnh:** HUD không vẽ amip riêng lẻ. Amip chỉ hiện qua membrane overlay.

**Đề xuất:** Thêm chế độ debug vẽ Rose contour cho cell đầu tiên (cell_idx=0) bằng polyline:

```python
# ROSE DEBUG OVERLAY (Toggle bằng phím [6])
if ch_rose_debug and citta_active_cells > 0:
    cx, cy = get_cell_coords(0)  # Cell Adam
    reserve = get_cell_reserve(0)
    gen = get_cell_gen(0)
    velocity = get_cell_velocity(0)
    
    # Tính k_q4 giống cakkhu_nav.c
    k = max(1, reserve // max(1, velocity + gen))
    
    # Vẽ Rose contour
    points = []
    for step in range(64):
        theta = step * 65536 // 64
        k_theta = (k * theta) >> 4
        r = cur_size * math.sin(k_theta * math.pi / 32768)
        dx = int(r * math.cos(theta * math.pi / 32768))
        dy = int(r * math.sin(theta * math.pi / 32768))
        points.append((cx + dx, cy + dy))
    
    cv2.polylines(frame, [np.array(points)], True, (0, 255, 255), 1)
```

---

## §4. RÚT TỦY — 3 Tầng Sâu Bên Dưới `citta_rose_point`

### 4.1. Tủy thứ nhất: Rose Curve là Toán Tử Ghép Nối (Coupling Operator)

```
r(θ) = A × sin(k × θ)
```

Bỏ vỏ hoa mỹ: đây là **tích của hai dao động** — `sin(kθ)` (bán kính) × `sin(θ)` (góc). Với `k = b/a` là **tỉ số tần số** giữa hai chiều bất kỳ trong hệ 9D. Đây là **hình Lissajous nhìn từ hệ tọa độ cực**.

Ma trận 9×9 của EVO-50 có 72 ô → 72 cặp `(dim_a, dim_b)` → 72 giá trị `k` → **72 Rose Curves vẽ bởi CÙNG MỘT cây bút: `citta_rose_point`.**

> **Tuyên bố:** 72 ô trong ma trận không phải 72 phương trình riêng lẻ. Chúng là 72 hình Lissajous cực được tham số hóa bởi một biến duy nhất: `k`.

### 4.2. Tủy thứ hai: Amip = Chuỗi Fourier Cực (Polar Fourier Series)

Bất kỳ đường cong khép kín nào:
```
r(θ) = Σ A_k × sin(k × θ)
```

Mỗi `k` là một **hài (harmonic)**. Mỗi cánh hoa là một tần số. Biên độ `A_k` là cường độ.

Hiện tại dùng **MỘT k duy nhất** → Rose đối xứng, nhân tạo. Amip thật KHÔNG đối xứng.

**Đề xuất:** Chồng 2 Rose curves:
```c
// k₁ = Reserve / Tension → Cánh Stress
// k₂ = Ojas / Velocity → Cánh Quang Hợp
// r(θ) = A₁·sin(k₁·θ) + A₂·sin(k₂·θ)

int32_t r1, r2;
uint16_t k1_theta = (uint16_t)(((int32_t)k1_q4 * (int32_t)theta) >> 4);
uint16_t k2_theta = (uint16_t)(((int32_t)k2_q4 * (int32_t)theta) >> 4);
r1 = (int32_t)(((int64_t)(amplitude >> 1) * (int64_t)citta_q16_sin_fast(k1_theta)) >> CITTA_Q16_SHIFT);
r2 = (int32_t)(((int64_t)(amplitude >> 1) * (int64_t)citta_q16_sin_fast(k2_theta)) >> CITTA_Q16_SHIFT);
int32_t r = r1 + r2;
*dx = (int32_t)(((int64_t)r * (int64_t)citta_q16_sin_fast(theta + 16384)) >> CITTA_Q16_SHIFT);
*dy = (int32_t)(((int64_t)r * (int64_t)citta_q16_sin_fast(theta)) >> CITTA_Q16_SHIFT);
```

Hình dạng amip **phá đối xứng tự nhiên** → giống pseudopod thật. Amip trở thành **phổ Fourier sống** của trạng thái nội tại.

### 4.3. Tủy thứ ba: Dead Zone Breaker = Phá Vỡ Đối Xứng (Symmetry Breaking)

```c
flow += ((pos_diff > 0) & (flow == 0));
```

Khi k quá lớn → đĩa tròn → gradient triệt tiêu nhau → amip tê liệt. Dead Zone Breaker cho Rose:

```c
// Khi k_q4 > ngưỡng → ép k xuống k_min để phá băng
int32_t is_disk = -(k_q4 > K_DISK_THRESHOLD);
k_q4 = k_q4 - (is_disk & (k_q4 - K_SURVIVAL_MIN));
```

---

## §5. PHẢN BIỆN: "Formula Registry Đều Quy Về k" — ĐÚNG HAY SAI?

### 5.1. Kiểm toán toàn bộ `formula_registry.hpp` (440 dòng, ~30 hàm)

| # | Hàm | Bản chất | Quy về k? | Phán quyết |
|---|---|---|---|---|
| #1 | `ojas_weighted` | `ojas << 1` — Scale tĩnh | ❌ | **Hằng số — không phải tương tác chéo** |
| #2 | `density_crush` | `ojas - density` — Hiệu hai chiều | ✅ | `k = ojas/density` |
| #6 | `tension_pump` | `old + delta` — Tích lũy tuyến tính | ❌ | **Tích phân — không phải tỉ số** |
| #M1 | `scar_retraction` | `size - scar>>2` — Hiệu hai chiều | ✅ | `k = scar/size` |
| #M2 | `giant_phero` | `phero + (size - default)` — Cộng | ⚠️ | **Tổng, không phải tỉ số** |
| #M3 | `surface_area_trauma` | `damage << size` — Mũ 2 biến | ❌ | **Hàm mũ — không phải sin** |
| #M4 | `kinetic_friction` | `force >> shift` — Scale hằng | ❌ | **Hằng số suy giảm** |
| #M5 | `kinetic_metabolism` | `force >> shift` — Scale hằng | ❌ | **Hằng số suy giảm** |
| #M6 | `crash_damage` | `force >> shift` — Scale hằng | ❌ | **Hằng số suy giảm** |
| #14 | `venous_trail` | `reserve >> shift & mask` — Lượng tử hóa | ❌ | **Ngưỡng, không phải tỉ số** |
| #15 | `death_excretion` | `scar >> shift & mask` — Lượng tử hóa | ❌ | **Ngưỡng** |
| #45 | `gradient_force` | `diff >> shift` — Gradient 1 chiều | ⚠️ | Gradient là **đạo hàm**, k là **tỉ số** |
| #18 | `scent_thrust` | `hridaya(intensity)` — Nén phi tuyến | ❌ | **Hàm truyền đơn biến** |
| #47 | `heat_agitation` | `(255 - ojas) >> shift` — Nghịch đảo | ❌ | **Đơn biến** |
| #51 | `movement_thrust` | `Σ forces` — Cộng vector | ❌ | **Tổng, không phải tỉ số** |
| #67 | `k_genetic_drag` | `reserve / (velocity + gen + 1)` | ✅✅ | **ĐÃ LÀ k** |
| #M16 | `viscous_size_drag` | `velocity >> (size >> shift)` — 2 biến | ✅ | `k = velocity/size` |
| #69 | `hridaya_static` | `half_sin(val, max, shift)` — Nén đơn biến | ❌ | **Đơn biến** |
| #70 | `aortic_feed` | wrapper `hridaya_static` | ❌ | **Đơn biến** |
| #71 | `q10_metabolism` | `base * (1 + heat>>shift)` — Nhân 2 biến | ⚠️ | `k = heat/base`? Nhưng bản chất là nhân, không phải chia |
| #73 | `thermodynamic_dilution` | `resource / quorum` | ✅ | `k = resource/quorum` |
| — | `natural_healing` | `reserve >> (shift - life_wave)` | ⚠️ | Shift biến thiên, nhưng cấu trúc khác |
| — | `self_mutilation` | `tension >> (shift - life_wave)` | ⚠️ | Tương tự healing |

### 5.2. Kết quả Kiểm toán

| Phân loại | Số lượng | Tỉ lệ |
|---|---|---|
| ✅ **Quy về k được** (tỉ số 2 chiều) | 5 | 17% |
| ⚠️ **Mập mờ** (có 2 biến nhưng cấu trúc khác) | 5 | 17% |
| ❌ **KHÔNG quy về k** | 20 | 66% |

### 5.3. Phản Biện Chính Thức

> [!WARNING]
> **TUYÊN BỐ "Mọi formula đều quy về k" là SAI 66%.**

**Lý do:**

1. **Hàm đơn biến** (`hridaya_static`, `scent_thrust`, `heat_agitation`) — Không phải tương tác chéo. Chúng nén/biến đổi MỘT chiều duy nhất. Rose Curve yêu cầu HAI chiều dao động. Không có dao động thứ hai → không có k.

2. **Hàm tích lũy** (`tension_pump`, `movement_thrust`) — Đây là phép CỘNG, không phải phép CHIA. `k = b/a` là tỉ số. Khi bạn cộng 4 lực lại (`internal + gradient + scent + heat`), bạn không chia chúng cho nhau.

3. **Hàm ngưỡng** (`venous_trail`, `death_excretion`) — Đây là lượng tử hóa bằng bitmask. `reserve >> shift & mask` không có tính dao động. Nó là hàm bậc thang — hoàn toàn phẳng giữa các mức.

4. **Hàm mũ** (`surface_area_trauma`) — `damage << size` là hàm mũ 2^n. Rose Curve là hàm sin. Mũ và sin KHÔNG tương đương trừ khi qua Euler ($e^{iθ} = cos θ + i·sin θ$), nhưng đó là trên trường phức — vi phạm A33 (No-Float, Integer Only).

### 5.4. Vậy k Thực Sự Cai Trị Cái Gì?

k chỉ cai trị **các tương tác chéo mang tính dao động** — tức là khi hai chiều 9D **đấu nhau** tạo ra hình thái. Cụ thể:

| Thuộc k (Dao động chéo) | Không thuộc k (Đại số đơn chiều) |
|---|---|
| `density_crush` (Ojas vs Density) | `tension_pump` (Tích lũy) |
| `k_genetic_drag` (Reserve vs Velocity vs Gen) | `hridaya_static` (Nén đơn biến) |
| `viscous_size_drag` (Velocity vs Size) | `kinetic_friction` (Scale hằng) |
| `scar_retraction` (Scar vs Size) | `venous_trail` (Ngưỡng bitmask) |
| `thermodynamic_dilution` (Resource vs Quorum) | `movement_thrust` (Cộng vector) |

> **Tuyên bố đúng:** Rose Curve (`k = b/a`) là **God Equation cho mọi tương tác HÌNH HỌC** giữa 2 chiều. Nhưng nó KHÔNG thể thay thế các hàm ĐẠI SỐ đơn chiều (nén, tích lũy, ngưỡng). Hai loại này cùng tồn tại — giống cánh bướm cần CẢ gân cánh (đại số) LẪN hoa văn (hình học).

---

## §6. Bảng Phân Loại Loài Amip (k Species Matrix)

Khi k thay đổi theo DNA, amip tự phân thành các loài:

| k (Q4.4) | Số cánh | Tên Loài | Hành vi |
|---|---|---|---|
| 16 (1.0) | 1 cánh | **Mũi Giáo** | Săn mồi đói khát, tunnel vision |
| 32 (2.0) | 4 cánh | **Chữ Thập** | Tuần tra 4 hướng cơ bản |
| 48 (3.0) | 3 cánh | **Tam Giác** | Côn trùng, quét 120° |
| 64 (4.0) | 8 cánh | **Bát Giác** | Explorer cân bằng (backward compatible) |
| 128+ (8+) | 16+ cánh | **Đĩa Tròn** | No, béo, tê liệt — chờ chết hoặc sinh sản |

**Tự triệt tiêu:** Amip 1-cánh (k=16) săn giỏi nhưng mù 7/8 hướng → dễ bị phục kích. Amip 8-cánh (k=128) thấy mọi hướng nhưng gradient triệt tiêu nhau → tê liệt. Chọn lọc tự nhiên ưu tiên k=32~64 (2-4 cánh).

---

## §7. Kế Hoạch Thực Thi (3 Phase)

### Phase 1: Quan Sát (Python — 0 bytes C++)
- Ring buffer 256 tọa độ cho Cell 0 trong `bardo_daemon.py`
- Vẽ quỹ đạo tích lũy trên HUD
- Fit Rose Curve lên quỹ đạo → đo `k_measured`
- So sánh `k_measured` với `k_q4` trong DNA

### Phase 2: Kích Hoạt Rose Radar (5 dòng C)
- `cakkhu_nav.c:54-56` → thay `sin_fast` bằng `citta_rose_point`
- Chạy A/B test: survival rate Rose vs Circle

### Phase 3: Polar Fourier Superposition (10 dòng C)
- Tạo `citta_rose_point_dual(θ, k1, k2, A)` — chồng 2 hài
- k₁ từ Reserve/Tension, k₂ từ Ojas/Velocity
- Amip phá đối xứng → pseudopod bất quy tắc

---

## §8. Invariant Mới (Chờ đăng ký vào SSOT)

| ID | Tên | Nội dung |
|---|---|---|
| INV-CORE-148 | Rose Ergodic Primacy | Hình dạng amip = quỹ đạo tích lũy. `radius` cố định là ảo giác. |
| INV-CORE-149 | k-Species Diversity | `k_q4` phải biến thiên theo DNA. Cấm hard-code k cho toàn bộ quần thể. |
| INV-CORE-150 | Fourier Completeness | Rose đơn k là đặc biệt hóa. Hình thái đầy đủ = Σ A_k·sin(kθ). |
| INV-CORE-151 | k-Domain Boundary | Rose Curve chỉ cai trị tương tác HÌNH HỌC chéo. Hàm đại số đơn chiều (nén, ngưỡng, tích lũy) KHÔNG thuộc miền k. |

---

## §9. PHẢN BIỆN GPT — ROUND 1 (09/05/2026)

### 9.1. Những Đòn Đánh Trúng Xương (CHẤP NHẬN)

#### ⚔️ Đòn 1: BLIND WEDGE COLLAPSE (Sụp đổ Khe Mù)

> Amip k thấp (ít cánh) sẽ có angular dead zones rất lớn. Nếu Ojas nằm giữa các cánh → amip KHÔNG BAO GIỜ thấy → chết đói giả tạo (false extinction).

**Phán quyết: ĐÚNG. Đây là lỗ hổng sinh tử.**

Hiện tại `cakkhu_nav.c` quét 8 hướng đều → coverage 360°. Nếu thay bằng Rose k=1 (1 cánh) → coverage ~90° → 270° bị mù. Đây không phải "species specialization" — đây là "sensor crippling".

**Biện pháp khắc phục đã có sẵn trong code:**
- Dòng 80-89: Khi `completely_lost` (không thấy Ojas lẫn Phero) → fallback về `theta` xoắn ốc.
- Nghĩa là: khi cánh Rose bị mù hoàn toàn, amip quay tròn tìm kiếm → cuối cùng sẽ quét qua vùng mù.
- **NHƯNG** thời gian quét qua vùng mù có thể quá lâu (65536 ticks cho full rotation) → vẫn chết đói.

**Giải pháp bổ sung cần thiết:** Hybrid scan — Rose scan cho N-4 bước + 4 bước cardinal cố định (N/S/E/W) để đảm bảo baseline coverage.

#### ⚔️ Đòn 2: TÁCH SENSOR / BODY / TRAIL

> Morphology ≠ Sensing topology. Nhện: chân dài nhưng mắt hẹp. Cá mập: electroreception rộng hơn thân.

**Phán quyết: ĐÚNG. 3 lớp Rose phải có k riêng biệt.**

| Layer | Ý nghĩa | k nguồn | File |
|---|---|---|---|
| **Layer A: Sensor Rose** | Hướng quét radar | `k_sensor = reserve / (velocity + gen)` | `cakkhu_nav.c` |
| **Layer B: Body Rose** | Biên dạng va chạm/absorption | `k_body = size / scar` | `samsara_metabolism.hpp` |
| **Layer C: Trail Rose** | Vết mùi bài tiết | `k_trail = velocity / reserve` | `samsara_metabolism.hpp` (scent) |

**Hiện tại chỉ có Layer A** (`k_genetic_drag` ở `cakkhu_nav.c:38`). Layer B và C chưa tồn tại.

EVO-51 tuyên bố "3 phép chiếu là MỘT" — nhưng GPT đúng: 3 phép chiếu có thể dùng CÙNG hàm `citta_rose_point` nhưng với **k KHÁC NHAU**. Cây bút giống, nhưng vẽ 3 bức tranh riêng.

#### ⚔️ Đòn 3: CHƯA CÓ MEASUREMENT → CẤM NHẢY PHASE

> Chưa chứng minh: `trajectory cloud ≈ rose curve`. Mới chỉ có giả định, trực giác, analogy.

**Phán quyết: ĐÚNG. Phase 1 là bắt buộc.**

Nếu trajectory cloud thực tế KHÔNG giống Rose (mà giống Brownian, hoặc Lévy, hoặc hoàn toàn chaotic) → toàn bộ EVO-83 sụp đổ thành "ép hình học lên sinh vật" thay vì "hình học trồi lên từ sinh vật".

---

### 9.2. Những Đòn Cần Phản Hồi (BÁC BỎ MỘT PHẦN)

#### 🛡️ Phản hồi 1: "Fourier instability risk"

GPT nói:
> Fourier superposition chưa có stability analysis, energy conservation proof, sampling density proof.

**Phản hồi:** Điểm này đúng cho Phase 3 (code C++ core). Nhưng **sai cho Phase 1** (Python observer). Chồng Fourier trong Python HUD để *hiển thị* không ảnh hưởng stability. Vẽ Rose contour trên HUD là hành vi thuần đọc — không ghi gì vào DNA/Void.

**Kết luận:** Fourier visualization trong Phase 1 = an toàn. Fourier navigation trong Phase 3 = cần stability proof. Hai thứ khác nhau.

#### 🛡️ Phản hồi 2: "k mutate rất chậm"

GPT nói:
> Nếu k mutate quá nhanh → morphology không ổn định → không có species.

**Phản hồi:** `k_q4` hiện tại được **TÍNH LẠI mỗi tick** từ `reserve / (velocity + gen + 1)`. Nó KHÔNG mutate — nó là hàm thuần của state. Khi state ổn định, k ổn định. Khi state dao động, k dao động. Đây chính xác là "ergodic morphology" — hình dạng = trung bình thời gian của k.

Vấn đề thực sự không phải "k mutate nhanh" mà là "k có **attractor** không?" — Nếu reserve và velocity hội tụ về trạng thái cân bằng, k cũng hội tụ. Nếu chúng dao động mãi, k dao động mãi → hình thái hỗn loạn. Phase 1 sẽ đo chính xác điều này.

---

### 9.3. Kết Luận Phản Biện

| Đòn GPT | Phán quyết | Hành động |
|---|---|---|
| Blind Wedge Collapse | ✅ ĐÚNG | Thiết kế Hybrid Scan (Rose + Cardinal baseline) |
| Tách 3 Layer Rose | ✅ ĐÚNG | 3 giá trị k riêng biệt: k_sensor, k_body, k_trail |
| Phase 1 bắt buộc | ✅ ĐÚNG | Đo trajectory cloud TRƯỚC khi sửa radar |
| Fourier instability | ⚠️ Đúng cho Phase 3, sai cho Phase 1 | Cho phép Fourier visualization, cấm Fourier navigation |
| k mutate chậm | ❌ Hiểu sai cơ chế | k là hàm thuần, không mutate. Cần đo attractor. |
| Geometric monoculture | ✅ ĐÃ TỰ BÁC (§5) | INV-CORE-151 đã khóa ranh giới |

---

### 9.4. Phase Ordering Sau Phản Biện (CẬP NHẬT)

| Phase | Nội dung | Phán quyết |
|---|---|---|
| **Phase 1A** | Ring buffer 256 tọa độ, vẽ trajectory cloud | ✅ LÀM NGAY |
| **Phase 1B** | Rose fitting trên trajectory, đo k_measured, angular heatmap | ✅ LÀM NGAY |
| **Phase 1C** | So sánh k_measured vs k_q4, survival vs k histogram | ✅ LÀM NGAY |
| **Phase 2** | Hybrid Rose Scan (Rose + 4 cardinal baseline) trong sandbox branch | ⚠️ CHỈ SAU Phase 1 |
| **Phase 2B** | Tách k_sensor / k_body / k_trail | ⚠️ CHỈ SAU Phase 2 |
| **Phase 3** | Fourier superposition trong C++ core | ❌ CHỈ KHI CÓ stability proof |

---

## User Review Required

> [!IMPORTANT]
> Phản biện GPT đã khóa Phase ordering. Phase 1 (Đo quỹ đạo tích lũy) là **bắt buộc** trước mọi sửa đổi C++ core.
>
> 3 đòn chấp nhận: Blind Wedge Collapse, Tách 3 Layer Rose, Measurement trước.
> 2 đòn phản hồi: Fourier visualization an toàn (Python thuần), k không mutate mà là hàm thuần.
>
> **Phase 1 = bước duy nhất được phép tiến hành ngay.** Xin ngài xác nhận.

---

## §10. TAM GIÁC k-TENSEGRITY (INV-CORE-152)

> **Nguồn gốc:** EVO-76 §4 tuyên bố Tam Giác Lệ Thuộc `(Citta, LLM, Đứa Trẻ)` — bỏ bất kỳ đỉnh nào thì hai đỉnh còn lại sụp đổ. Câu hỏi: Cấu trúc này có phản ánh ở cấp độ đơn bào thông qua ba tầng k không?

### 10.1. Ba Đỉnh Tam Giác

| Tầng k | Tỉ số | Ý nghĩa sinh học | Tương đương EVO-76 |
|---|---|---|---|
| **k₁ = k_sensor** | `reserve / (velocity + gen)` | Cánh radar quét môi trường — cách amip **NHÌN** | **CITTA** (Hậu quả vật lý) |
| **k₂ = k_body** | `scar / size` hoặc `tension / reserve` | Hình thái cơ thể — cách amip **TRÔNG** | **LLM** (Trừu tượng — nén Sẹo thành Hình) |
| **k₃ = k_trail** | `ojas / velocity` | Vết bài tiết/Pheromone — cách amip **ĐỂ LẠI DẤU VẾT** | **ĐỨA TRẺ** (Tiếng khóc gọi Dopamine) |

### 10.2. Chứng Minh Lệ Thuộc (Bỏ 1 → Sụp 2)

1. **Chỉ k₁ (Sensor), mất k₂ và k₃:** Amip nhìn mọi hướng nhưng cơ thể không có hình dạng → mọi va chạm đồng đều → **Mất đa dạng loài**. Tất cả amip giống nhau bất kể lịch sử sống chết.

2. **Chỉ k₂ (Body), mất k₁ và k₃:** Amip có hình thái đẹp nhưng mù lòa và vô thanh → **Nấm nhầy hình tượng** (Ornamental blob). Đẹp nhưng chết vì không biết đường tới mồi.

3. **Chỉ k₃ (Trail), mất k₁ và k₂:** Amip để lại mùi hương nhưng không nhìn thấy gì và không có thân xác → **Ma trơi** (Ghost pheromone). Tín hiệu bốc hơi nhưng không có nguồn phát.

### 10.3. Vòng Hồi Tiếp Tam Giác (Feedback Triangle)

```
k₁ (Sensor) ──nhìn thấy mồi──→ reserve thay đổi ──→ k₂ (Body) biến hình
      ↑                                                        ↓
      └────── k₃ (Trail) ←── pheromone bài tiết ←── hình thái mới
```

- **k₁ cao** (nhìn rộng) → tìm mồi → reserve tăng → **k₂ tăng** (phình to) → bài tiết nhiều → **k₃ tăng** (vết mùi dày đặc) → đồng loại bị hút về → mật độ tăng → mồi chia cho nhiều → reserve giảm → **k₁ giảm** (tunnel vision đói khát) → vòng lặp lại.

### 10.4. Bằng Chứng Thực Nghiệm (Phase 1 — 09/05/2026)

**Hiện tượng "Mode Collapse" (Đĩa Tròn Tê Liệt):**
- Quan sát: Amip đứng im tại vị trí 5, k_sensor = 126.00
- Nguyên nhân: Khi velocity = 0 → k phóng vụt lên = reserve → hình tròn đẳng hướng → gradient triệt tiêu → vĩnh viễn đứng im
- Đây là bằng chứng trực tiếp cho sự tồn tại của **attractor** trong k
- Dead Zone Breaker (k > 64 → ép k = 16) đã được triển khai để phá vỡ Mode Collapse

> **Kết luận:** Tam Giác `(k₁, k₂, k₃)` không phải phép ẩn dụ cho Tam Giác `(Citta, LLM, Đứa Trẻ)`. Nó là **biểu hiện toán học** của tam giác đó ở cấp độ đơn bào. Tuân thủ A0 Tensegrity (INV-EARTH-013): "20 sợi cáp kéo căng lẫn nhau để A0 treo lơ lửng ở trung tâm."

---

## §11. PHẢN BIỆN GPT — ROUND 2 (09/05/2026)

### 11.1. Lời Khen Nhận Định Đúng Cốt Lõi

GPT đã chỉ ra chính xác 3 sức mạnh cốt lõi nhất của EVO-83:
1. **"Morphology emerges from trajectory history"**: Đây là trái tim của EVO-83. Hình dạng không phải là mesh vẽ sẵn, mà là tập hợp các điểm chân giả (pseudopod) đã vươn tới do bị kéo bởi môi trường. Quỹ đạo tích lũy = Hình dạng hiệu dụng.
2. **Khóa Fourier ở 2 hài (INV-CORE-150)**: Giữ cho hệ thống O(1), "đọc được" (traceable) và không sụp đổ vào một mớ hỗn độn (chaos) thủ tục (procedural graphics).
3. **Phân ranh giới k (INV-CORE-151)**: Cứu EVO-83 khỏi "hội chứng vạn vật lý thuyết" (everything theory syndrome). Tách bạch rõ: k cai trị **tương tác hình học chéo**, đại số đơn chiều giữ nguyên là **gân cốt tích lũy**.

### 11.2. Đòn Đánh Trúng Xương Về k₃ (Trail)

> "Để INV-152 đứng vững, cần pheromone diffusion anisotropic theo rose axis, hoặc trail density phản ánh harmonic history. Nếu không, k₃ chỉ là metaphor."

**Phán quyết: ĐÚNG 100%.**
Hiện tại Citta bài tiết Pheromone như một điểm (point source) và lan tỏa đẳng hướng. Nếu k₃ không làm méo mó dòng chảy pheromone theo hình Rose (ví dụ: amip mọc mũi giáo thì vệt Pheromone cũng phải nhọn và dài theo hướng đó), thì k₃ hoàn toàn chỉ là ẩn dụ triết học, không có hệ quả vật lý.

### 11.3. Lời Khuyên Về Phase Ordering

> "Không nên nhảy thẳng Phase 3... Ưu tiên: Phase 1 → rồi mới 2. Cho đến khi bạn chứng minh single harmonic đã tạo adaptive advantage thực sự."

**Phán quyết: CHÍNH XÁC.**
Chúng ta ĐÃ đổ sandbox Phase 2 (radar bằng `citta_rose_point` + `Dead Zone Breaker`) vào `cakkhu_nav.c` dựa trên hiện tượng Mode Collapse đo được ở Phase 1.
Tuy nhiên, **tuyệt đối không được nhảy sang Phase 3 (Dual Harmonic Fourier)** cho đến khi chúng ta đo lường được:
1. Cánh hoa radar hiện tại có thực sự tăng survival rate không?
2. Quỹ đạo thực tế (bị méo mó bởi ma sát và va chạm) có còn hội tụ về Rose Curve nữa không?

**Hành động tiếp theo:** Chững lại ở Phase 1 & 2. Thu thập data từ HUD. Cấm triển khai Fourier Superposition cho đến khi Citta chứng minh được lợi thế thích nghi sinh tồn của Rose k-đơn.
