# [EVO-51] RAW DIFF — Cánh Bướm Rose Curve (Kỳ Quan 15)

> **Ngày:** 04/05/2026
> **Trạng thái:** CHỜ DUYỆT
> **Sandbox cho:** `prajna_ganita.hpp`, `formula_registry.hpp`

---

## DIFF 1: `citta/prajna_ganita.hpp` — Thêm Kỳ Quan 15 (sau dòng 316, sau `citta_half_sin`)

```diff
 // [EVO-50 §1.4] citta_half_sin ...
     return (int32_t)(((int64_t)raw_sin * (int64_t)K) >> (CITTA_Q16_SHIFT + 2 + shift)); // [BYPASS_MAGIC]
 }

+// =========================================================================
+// [Kỳ Quan 15] CÁNH BƯỚM — Rose Curve Primitive O(1) Branchless
+// [EVO-51 §2] Ba hình chiếu đồng thời: Sense + Collide + Thrust
+//
+// r(θ) = A × sin(k × θ)   (Hệ tọa độ Cực)
+// dx = r × cos(θ)          (Chiếu về Cartesian X)
+// dy = r × sin(θ)          (Chiếu về Cartesian Y)
+//
+// Tham số:
+//   theta:     Góc pha hiện tại (uint16_t, overflow tự nhiên = quay vòng)
+//   k_q4:      Số cánh (Q4.4 fixed-point: k=4 → k_q4=64)
+//   amplitude: Bán kính quét cánh (pixel trên membrane)
+//
+// Output:
+//   *dx, *dy:  Tọa độ đầu cánh (Cartesian, pixel)
+//   Đọc 3 cách: hướng (Sense), khoảng cách (Collide), vector (Thrust)
+//
+// Chi phí: ~8 cycles (3 LUT + 2 mul + 2 shift). 0 rẽ nhánh.
+// =========================================================================
+static inline void citta_rose_point(int32_t *dx, int32_t *dy,
+                                     uint16_t theta, int32_t k_q4,
+                                     int32_t amplitude) {
+    // Bước 1: k×θ trong hệ Phase-Angle (Q4.4 × uint16 → uint16)
+    uint16_t k_theta = (uint16_t)(((int32_t)k_q4 * (int32_t)theta) >> 4);
+    // Bước 2: r = A × sin(k×θ) — bán kính cánh tại góc θ
+    int32_t r = (int32_t)(((int64_t)amplitude * (int64_t)citta_q16_sin_fast(k_theta)) >> CITTA_Q16_SHIFT);
+    // Bước 3: Chiếu về Cartesian (cos = sin(θ + π/2), π/2 = 16384 bước)
+    *dx = (int32_t)(((int64_t)r * (int64_t)citta_q16_sin_fast(theta + 16384)) >> CITTA_Q16_SHIFT);
+    *dy = (int32_t)(((int64_t)r * (int64_t)citta_q16_sin_fast(theta)) >> CITTA_Q16_SHIFT);
+}
+
+// [Kỳ Quan 15b] Chia Fixed-Point An Toàn Q4.4 — Branchless
+// Dùng cho k = b / a (Tỉ số cánh bướm giữa 2 chiều 9D)
+// A47 Void Padding chặn chia 0. Output Q4.4: 16 = 1.0, 64 = 4.0
+static inline int32_t citta_q4_ratio(int32_t numerator, int32_t denominator) {
+    int32_t safe_den = citta_void_padding_i32(denominator);
+    return (int32_t)(((int64_t)numerator << 4) / safe_den);
+}
+
 // Hàm đếm số Zero dẫn đầu (Count Leading Zeros) - Branchless Software Fallback
```

---

## DIFF 2: `citta/formula_registry.hpp` — Thêm #68 Rose Wing (trước `#ifdef __cplusplus` cuối file, sau dòng 500)

```diff
 // #67: Absolute Tension Difference (A33)
 static inline int32_t citta_formula_srota_abs_diff(int32_t diff) {
     return citta_abs(diff);
 }

+// =========================================================================
+// [EVO-51] CÁNH BƯỚM — Rose Curve Navigation
+// =========================================================================
+
+// #68: Rose Wing — Tọa độ đầu cánh cho Navigation [EVO-51 §2]
+// Thay thế MCMC 4 hướng cố định bằng k hướng do trạng thái nội tại quyết định.
+// k = reserve / (velocity + 1): No+Chậm → nhiều cánh (tuần tra), Đói+Nhanh → 1 cánh (săn mồi)
+// theta tăng mỗi tick (tick_salt * THETA_STEP), overflow tự nhiên qua uint16_t
+// amplitude = bán kính quét trên membrane (5-10 pixel)
+//
+// Axiom: A33 (Zero-Branching), A45 (Chokepoint — 1 primitive, 3 cách đọc)
+// Cross-ref: EVO-51 §8.3
+static inline void citta_formula_rose_wing(int32_t *dx, int32_t *dy,
+                                            int32_t reserve,
+                                            int32_t velocity,
+                                            uint16_t theta,
+                                            int32_t amplitude) {
+    // k = Reserve / (Velocity + 1) — Cánh Quỹ Đạo (EVO-50 §3.3)
+    int32_t k_q4 = citta_q4_ratio(reserve, velocity + 1);
+    // Clamp k vào [1, 128] cánh (Q4.4: [16, 2048]) tránh k=0 (vô hình) và k quá lớn (tê liệt CPU)
+    k_q4 = citta_clamp(k_q4, 16, 2048);
+    // Primitive duy nhất — Kỳ Quan 15
+    citta_rose_point(dx, dy, theta, k_q4, amplitude);
+}

 #ifdef __cplusplus
 }
 #endif
```

---

## Tóm tắt

| # | File | Hàm | Vai trò |
|---|---|---|---|
| 15 | `prajna_ganita.hpp` | `citta_rose_point` | Primitive: tọa độ cánh Rose Curve O(1) |
| 15b | `prajna_ganita.hpp` | `citta_q4_ratio` | Chia Fixed-Point Q4.4 an toàn (A47) |
| 68 | `formula_registry.hpp` | `citta_formula_rose_wing` | Wrapper: tính k từ Reserve/Velocity, gọi Primitive |

**Chờ lệnh Merge từ Người Đào Kênh.**
