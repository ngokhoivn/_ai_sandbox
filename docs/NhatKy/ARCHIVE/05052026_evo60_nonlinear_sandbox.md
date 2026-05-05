# Nhật Ký Sandbox: Đại Thanh Trừng INV-123 (NonLinear) — v2 Rà Soát
**Ngày:** 05/05/2026

## 0. Lỗ Hổng Phát Hiện Sau Rà Soát v1

Bản sandbox v1 chỉ ghi ví dụ điển hình, **bỏ sót 5 lỗ hổng nghiêm trọng:**

| # | Lỗ hổng | Vị trí | Vấn đề |
|---|---|---|---|
| 1 | **Naraka vẫn chém nhầm `sizeof`** | `samsara_boot.hpp:105,126` | `capacity * sizeof(...)` — `sizeof` là compile-time operator, KHÔNG phải biến. Cần thêm vào danh sách miễn trừ. |
| 2 | **Naraka vẫn chém nhầm `zen::` (v2 side)** | `samsara_apoptosis.hpp:62`, `samsara_election.hpp:48`, `chetana_dvara.hpp:292` | `scar_per_neighbor * zen::...` — `zen` xuất hiện ở vế phải (`v2`), nhưng ta chỉ miễn trừ `v1.startswith("zen::")`. Regex cắt `zen` trước `::`, nên `v2 == "zen"` cũng phải miễn trừ. |
| 3 | **`sign * y` trong `prajna_ganita.hpp:317` KHÔNG dùng `citta_mask` được** | `prajna_ganita.hpp:317` | `sign ∈ {-1, +1}`, KHÔNG phải `{0, 1}`. Phép `val & -(int32_t)condition` chỉ hoạt động với boolean. Cần giải pháp riêng. |
| 4 | **Thiếu raw diff cho 14 vị trí Nhóm 2** | `karma_sankhara.hpp` 10 chỗ, `samsara_io.hpp` 1 chỗ, `prajna_ganita.hpp` 1 chỗ, `formula_registry.hpp` 1 chỗ | Sandbox v1 chỉ nêu 3 ví dụ, chưa liệt kê hết 22 vị trí. |
| 5 | **Thiếu raw diff cho Nhóm 3: `intensity * gradient` và `base_damage * multiplier`** | `formula_registry.hpp:117,160` | Hai phép nhân phi tuyến thực sự bị bỏ sót, không có diff trong sandbox v1. |

---

## 1. Sửa Naraka — Loại bỏ False Positive Lần 2

### [MODIFY] `naraka/ditthogha.py` — `AntiNonLinearGate`
```diff
-                    types = {"int", "void", "char", "unsigned", "long", "short", "float", "double", "int8_t", "uint8_t", "int16_t", "uint16_t", "int32_t", "uint32_t", "int64_t", "uint64_t", "size_t", "auto", "pollfd", "citta_vithi_t", "constexpr"}
-                    if v1 in types or v2 in types or v1.startswith("zen::"): continue
+                    types = {"int", "void", "char", "unsigned", "long", "short", "float", "double", "int8_t", "uint8_t", "int16_t", "uint16_t", "int32_t", "uint32_t", "int64_t", "uint64_t", "size_t", "auto", "pollfd", "citta_vithi_t", "constexpr", "sizeof"}
+                    if v1 in types or v2 in types or v1 == "zen" or v2 == "zen": continue
```
> **Kết quả dự kiến:** Loại bỏ thêm 5 false positive (`sizeof` x2, `zen` v2-side x3). Tổng tội trạng giảm từ 32 → **27**.

---

## 2. Bảng Tổng Kê 27 Lỗi Thực Sự (Sau Naraka Patch)

### Nhóm 2: Branchless Masking (`val * bool` → `citta_mask`) — 17 lỗi

| # | File:Line | Biểu thức gốc | Biến boolean | Diff |
|---|---|---|---|---|
| 1 | `prajna_ganita.hpp:187` | `increment * is_safe` | `is_safe` ∈ {0,1} | `citta_mask(increment, is_safe)` |
| 2 | `karma_sankhara.hpp:178` | `axis_id * valid` | `valid` ∈ {0,1} | `citta_mask(axis_id, valid)` |
| 3 | `karma_sankhara.hpp:212` | `axis_index * valid` | `valid` ∈ {0,1} | `citta_mask(axis_index, valid)` |
| 4 | `karma_sankhara.hpp:217` | `nxt_ax * apply` | `apply` ∈ {0,1} | `citta_mask(nxt_ax, apply)` |
| 5 | `karma_sankhara.hpp:242` | `drawer_id * valid` | `valid` ∈ {0,1} | `citta_mask(drawer_id, valid)` |
| 6 | `karma_sankhara.hpp:244` | `ojas * valid` | `valid` ∈ {0,1} | `citta_mask(ojas, valid)` |
| 7 | `karma_sankhara.hpp:269` | `cut_ax_value * ax_cut_cond` | `ax_cut_cond` ∈ {0,1} | `citta_mask(cut_ax_value, ax_cut_cond)` |
| 8 | `karma_sankhara.hpp:273` | `nxt_ax5 * ax_cut_cond` | `ax_cut_cond` ∈ {0,1} | `citta_mask(nxt_ax5, ax_cut_cond)` |
| 9 | `karma_sankhara.hpp:296` | `starve_mult * void_cond` | `void_cond` ∈ {0,1} | `citta_mask(starve_mult, void_cond)` |
| 10 | `karma_sankhara.hpp:298` | `clamp_ax_value * void_cond` + `ax * (!void_cond)` | `void_cond` ∈ {0,1} | `citta_mask(..., void_cond) \| citta_mask(ax, !void_cond)` |
| 11 | `karma_sankhara.hpp:339` | `ax * skip_mask` | `skip_mask` ∈ {0,1} | `citta_mask(ax, skip_mask)` |
| 12 | `chetana_dvara.hpp:180` | `emotion_payload * is_payload_valid` | `is_payload_valid` ∈ {0,1} | `citta_mask(emotion_payload, is_payload_valid)` |
| 13 | `chetana_dvara.hpp:181` | `EMOTION_DELTA_JALA[safe_payload] * is_payload_valid` | `is_payload_valid` ∈ {0,1} | `citta_mask(EMOTION_DELTA_JALA[safe_payload], is_payload_valid)` [BYPASS_LUT] |
| 14 | `chetana_dvara.hpp:326` | `cetana_route_count * is_valid` | `is_valid` ∈ {0,1} | `citta_mask(cetana_route_count, is_valid)` |
| 15 | `formula_registry.hpp:464` | `val * is_valid` | `is_valid` ∈ {0,1} | `citta_mask(val, is_valid)` |
| 16 | `samsara_io.hpp:159` | `mapped_drawer * valid_drawer` | `valid_drawer` ∈ {0,1} | `citta_mask(mapped_drawer, valid_drawer)` |
| 17 | `karma_intercellular.hpp:32` | `energy * apply` | `apply` ∈ {0,1} | `citta_mask(energy, apply)` + đổi kiểu `int apply` → `bool apply` |

### Nhóm 3: Coupling Biến Động — 4 lỗi

| # | File:Line | Biểu thức gốc | Giải pháp |
|---|---|---|---|
| 1 | `formula_registry.hpp:34` | `density * penalty_alpha` | Ép `penalty_alpha` thành shift: `density >> PENALTY_SHIFT` |
| 2 | `formula_registry.hpp:117` | `base_damage * multiplier` | `multiplier = 1 + (extra_area & is_pos)`. Refactor: `base_damage + citta_mask(base_damage * extra_area_shift, is_pos)` hoặc dùng LUT bậc thang |
| 3 | `formula_registry.hpp:128` | `excess * weight` | Đổi `weight` → `weight_shift`: `excess << weight_shift` |
| 4 | `formula_registry.hpp:160` | `intensity * gradient` | `gradient` = hàm tuyến tính của `phase_idx`. Tách thành: `citta_select` phân tầng, hoặc `intensity >> gradient_shift` |

> **Lưu ý đặc biệt cho `base_damage * multiplier` (dòng 117):**
> `multiplier` = `1 + (extra_area & is_pos)` có thể > 1.
> Nếu `extra_area` = 3 → `multiplier` = 4 → tương đương `base_damage << 2`.
> Giải pháp: Dùng `citta_log2_floor(multiplier)` hoặc bảng tra cố định theo kích thước.

```diff
 // Giải pháp cho dòng 117: base_damage * multiplier
 static inline int32_t citta_formula_surface_area_trauma(int32_t base_damage,
                                                          int32_t size,
                                                          int32_t default_size) {
   int32_t extra_area = size - default_size;
   int32_t is_pos = -(extra_area > 0);
-  int32_t multiplier = 1 + (extra_area & is_pos);
-  return base_damage * multiplier;
+  // Tuyến tính hóa: Cộng thêm sát thương theo diện tích thay vì nhân
+  int32_t extra_damage = citta_mask(base_damage, is_pos) * extra_area; // TODO: cần ép extra_area thành shift
+  return base_damage + citta_mask(extra_damage, is_pos);
 }
```

> **⚠️ Cảnh báo:** `base_damage * multiplier` khi `multiplier = 1+extra_area` thực chất là hàm bậc nhất (tuyến tính) chứ không phải bậc 2, vì `multiplier` là hàm tuyến tính của `size`. Tuy nhiên, phép `*` vẫn vi phạm INV-123. Giải pháp tốt nhất: Chuyển thành `base_damage << citta_log2_floor(size - default_size)` (lượng tử hóa bậc thang 2^n).

```diff
 // Giải pháp cho dòng 160: intensity * gradient
 static inline int32_t citta_formula_scent_gradient(int32_t raw_scent,
                                                   int32_t phase_mask,
                                                   int32_t inten_mask,
                                                   int32_t shift_val,
                                                   int32_t base_gradient) {
   int32_t phase_idx = (raw_scent & phase_mask) >> shift_val; // [0..4]
   int32_t gradient = base_gradient - (phase_idx << 1);
   int32_t intensity = raw_scent & inten_mask;
-  int32_t net_scent = intensity * gradient; // [-93 .. +93]
+  // Tuyến tính hóa: Dùng gradient làm hệ số shift thay vì nhân
+  // gradient ∈ [-4..+4], intensity ∈ [0..31]
+  // net_scent = intensity >> |gradient| * sign(gradient)
+  int32_t abs_grad = citta_abs(gradient);
+  int32_t shifted = intensity >> citta_select(abs_grad > 0, abs_grad - 1, 0);
+  int32_t grad_sign = citta_sign(gradient);
+  int32_t net_scent = citta_mask(shifted, grad_sign > 0) - citta_mask(shifted, grad_sign < 0);
   int32_t is_not_void = -(phase_idx > 0);
   return net_scent & is_not_void;
 }
```

### Nhóm 4: Khối U Phi Tuyến Bậc 2 — 4 lỗi

| # | File:Line | Biểu thức gốc | Giải pháp |
|---|---|---|---|
| 1 | `prajna_ganita.hpp:65` | `phase * phase` | Thay Parabola bằng `citta_half_sin(phase)` |
| 2 | `samsara_metabolism.hpp:166` | `scent_nav * hunger` | Tuyến tính hóa: `scent_nav + (hunger >> SHIFT)`. Superposition 12 trục thay thế. |
| 3 | `karma_sankhara.hpp:369` | `safe_d0 * safe_d1` | `(safe_d0 + safe_d1) >> 1`. Cross-modal Resonance tự trồi sinh từ superposition. |
| 4 | `karma_sankhara.hpp:387` | `external_mass * healing_force` | `(external_mass >> 2) + (healing_force >> 3)`. Tuyến tính hóa hồi phục. |

### Nhóm Đặc Biệt: `sign * y` (1 lỗi — KHÔNG dùng citta_mask)

| # | File:Line | Biểu thức gốc | Vấn đề | Giải pháp |
|---|---|---|---|---|
| 1 | `prajna_ganita.hpp:317` | `sign * y` | `sign ∈ {-1, +1}`, không phải boolean | Dùng XOR: `(y ^ -(sign < 0)) + (sign < 0)` (Two's complement flip) |

```diff
 // prajna_ganita.hpp:317 — Sine sign flip
 static inline int32_t citta_q16_sin_fast(uint16_t phase) {
   int32_t p = phase;
   int32_t mask = p >> CITTA_Q16_PHASE_SHIFT;
   int32_t sign = 1 - (mask << CITTA_Q16_SIGN_SHIFT);
   int32_t x = p - (mask << CITTA_Q16_PHASE_SHIFT);
   int32_t y = (x * (CITTA_Q16_PHASE_PI - x)) >> CITTA_Q16_SINE_NORM;
-  return sign * y;
+  // Đảo dấu bằng Two's Complement (Dyadic thuần túy)
+  int32_t neg = mask; // mask = 0 khi nửa dương, 1 khi nửa âm
+  return (y ^ -neg) + neg;
 }
```

> **⚠️ LƯU Ý:** Dòng `int32_t y = (x * (CITTA_Q16_PHASE_PI - x))` BẢN THÂN NÓ cũng là phép nhân biến × biến! Đây là `x * (C - x) = Cx - x²` — **Parabola ẩn**. Naraka chưa bắt vì `CITTA_Q16_PHASE_PI` là hằng số viết HOA nên regex bỏ qua. Nhưng `x` nhân `x` (qua phép `C - x` rồi nhân lại) vẫn tạo ra bậc 2. Cần quyết định: Giữ làm nền tảng sin xấp xỉ `[BYPASS_SINE]` hay tìm bảng LUT thay thế.

---

## 3. Tổng Kết Sau Rà Soát v2

| Hạng mục | v1 | v2 (Rà soát) |
|---|---|---|
| False positive cần sửa Naraka | 3 (đã sửa) | +5 (`sizeof`, `zen` v2-side) |
| Nhóm 2 (Masking) có diff | 3 ví dụ | **17 dòng đầy đủ** |
| Nhóm 3 (Coupling) có diff | 2 | **4 đầy đủ** |
| Nhóm 4 (Phi tuyến bậc 2) có diff | 4 | 4 (giữ nguyên) |
| Nhóm Đặc Biệt | 0 (bỏ sót) | **1 (`sign * y`)** |
| **Lỗ hổng ẩn phát hiện mới** | 0 | **1: `x * (PI - x)` trong sin xấp xỉ** |
| **Tổng diff cần merge** | ~8 | **27** |

## 4. Tuyên Ngôn Sinh Thái Mới (Giữ nguyên từ v1)
1. **Masking Tuyệt Đối:** `citta_mask` thay thế hoàn toàn phép nhân boolean.
2. **Shift Thuần Túy:** Mọi phép khuếch đại (như thuế béo phì) đều chuyển về `<<` hoặc `>>`.
3. **Superposition Trồi Sinh:** Trục 12x12 sẽ tự tạo ra độ bạo liệt của sự kết hợp (đói + mùi, mắt + tai) thông qua **sự xếp chồng tuyến tính (superposition)** thay vì phải dùng phép nhân nhân tạo bậc 2.

## 5. Open Questions Cho Người Đào Kênh

> **OQ-1:** `x * (CITTA_Q16_PHASE_PI - x)` trong `citta_q16_sin_fast` — Đây là nền tảng xấp xỉ sine duy nhất. Giữ lại với `[BYPASS_SINE]` hay thay bằng LUT 256 entry?
>
> **OQ-2:** `base_damage * multiplier` (dòng 117) — `multiplier` là hàm tuyến tính của `size`, nên phép nhân tạo ra bậc 2 tiềm ẩn (`damage ∝ size²`). Chấp nhận lượng tử hóa bậc thang `<< log2` (mất chính xác) hay cộng tuyến tính thuần?
