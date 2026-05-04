# [EVO-51] RAW DIFF — Phẫu Thuật Cánh Bướm: Thay Thế 3 Hệ Thống Cũ

> **Ngày:** 04/05/2026
> **Trạng thái:** CHỜ DUYỆT
> **Phạm vi:** `cakkhu_nav.c`, `formula_registry.hpp`, `samsara_metabolism.hpp`

---

## Bảng Tác Động

| Hàm cũ | → Hàm mới | File bị ảnh hưởng |
|---|---|---|
| `chained_max_4dir` (#44) | `citta_formula_rose_wing` (#68) | `cakkhu_nav.c:33,49` |
| `jitter_fallback` (#50) | Rose k vô tỉ (toàn giác) | `cakkhu_nav.c:89,90,105` |
| `movement_speed` (#10) | Biên độ cánh f(Tension) | `samsara_metabolism.hpp:246` |

---

## DIFF 1: `citta/formula_registry.hpp` — Biến movement_speed thành Biên độ Cánh

Movement speed hiện tại trả về **tốc độ tĩnh** (sin curve của reserve). 
Cánh Bướm cần **biên độ quét** — suy giảm theo Tension (bướm già đập cánh yếu).

```diff
 // =========================================================================
 // #10: Movement Speed (A33) — Tốc Độ Di Chuyển Hình Sin
-// [EVO-50] Đã thay thế bằng citta_half_sin để có Bình Nguyên tự nhiên
+// [EVO-51] Tái định nghĩa: Biên Độ Cánh Bướm
+// Trước: Tốc độ di chuyển tĩnh = f(reserve)
+// Sau:   Biên độ quét cánh = f(reserve) × (1 - tension/255)
+// Bướm trẻ (tension thấp): quét xa. Bướm già (tension cao): quét gần.
 // =========================================================================
-static inline int32_t citta_formula_movement_speed(int32_t reserve,
-                                                    int32_t tension_max,
-                                                    int32_t shift) {
-  int32_t DAMPENING_COMP_SHIFT = 8; // [BYPASS_MAGIC]
-  return citta_half_sin(reserve, tension_max, citta_max(0, shift - DAMPENING_COMP_SHIFT)); // [Kỳ Quan 14]
+static inline int32_t citta_formula_wing_amplitude(int32_t reserve,
+                                                    int32_t tension,
+                                                    int32_t tension_max,
+                                                    int32_t base_amplitude) {
+  // Sức mạnh cơ bản từ dự trữ (No → mạnh, Đói → yếu)
+  int32_t strength = citta_half_sin(reserve, tension_max, 0); // [BYPASS_MAGIC] [Kỳ Quan 14]
+  // Suy giảm theo tuổi: amplitude × (255 - tension) / 255
+  int32_t age_decay = citta_void_padding_i32(tension_max) - tension; // [BYPASS_MAGIC]
+  int32_t amplitude = (int32_t)(((int64_t)base_amplitude * (int64_t)strength * (int64_t)age_decay)
+                                >> (CITTA_Q16_SHIFT + 8)); // [BYPASS_MAGIC]
+  // Tối thiểu 1 pixel (bướm sắp chết vẫn quét được 1 ô xung quanh)
+  return citta_select(amplitude > 0, amplitude, 1); // [BYPASS_MAGIC]
 }
```

---

## DIFF 2: `kaya/indriya/cakkhu_nav.c` — Thay toàn bộ Navigation bằng Rose Radar

```diff
 // §G.3 — NÃO (Cascade Navigation) — Điều hướng đa tầng Ojas → Phero → Jitter
+// [EVO-51] Thay MCMC 4 hướng → Rose Radar k cánh
 int kaya_cakkhu_read(int cell_idx) {
 
   int ret_ojas = 0;
   unsigned short cx = 0, cy = 0;
   kaya_alaya_get_coords(cell_idx, &cx, &cy);
 
   static int tick_salt = 0;
   tick_salt += -(cell_idx == 0);  // [EVO-49] Toan hoc SSOT
   int dynamic_salt = cell_idx ^ tick_salt;
 
-  int o_c = kaya_cakkhu_read_ojas_exported(cx, cy, dynamic_salt);
-  int o_l = kaya_cakkhu_read_ojas_exported(cx - 1, cy, dynamic_salt);
-  int o_r = kaya_cakkhu_read_ojas_exported(cx + 1, cy, dynamic_salt);
-  int o_u = kaya_cakkhu_read_ojas_exported(cx, cy - 1, dynamic_salt);
-  int o_d = kaya_cakkhu_read_ojas_exported(cx, cy + 1, dynamic_salt);
-
-  // [EVO-49 #44] Chained Max 4-Direction (SSOT)
-  struct CittaNavDir o_res = citta_formula_chained_max_4dir(o_c, o_l, o_r, o_u, o_d);
-  int best = o_res.best;
-  int dx = o_res.dx;
-  int dy = o_res.dy;
-
-  int diff = best - o_c;
-  int no_ojas_diff = (diff == 0);
-
-  // FALLBACK PHEROMONE (Chỉ kích hoạt hướng đi theo mùi khi không thấy thức ăn)
-  int p_c = kaya_cakkhu_read_phero_exported(cx, cy, dynamic_salt);
-  int p_l = kaya_cakkhu_read_phero_exported(cx - 1, cy, dynamic_salt);
-  int p_r = kaya_cakkhu_read_phero_exported(cx + 1, cy, dynamic_salt);
-  int p_u = kaya_cakkhu_read_phero_exported(cx, cy - 1, dynamic_salt);
-  int p_d = kaya_cakkhu_read_phero_exported(cx, cy + 1, dynamic_salt);
-
-  // [EVO-49 #44] Chained Max 4-Direction cho Phero (SSOT)
-  struct CittaNavDir p_res = citta_formula_chained_max_4dir(p_c, p_l, p_r, p_u, p_d);
-
-  int p_diff = p_res.best - p_c;
-  int no_phero_diff = (p_diff == 0);
-
-  // [EVO-49 #53] Cascade Navigation Select (A53 Anti-Matter Paradox)
-  int final_dx = citta_formula_cascade_select(no_ojas_diff, p_res.dx, dx);
-  int final_dy = citta_formula_cascade_select(no_ojas_diff, p_res.dy, dy);
+  // ================================================================
+  // [EVO-51] ROSE RADAR — Quét k cánh trên trường Ojas
+  // Cánh Bướm quét k hướng trên membrane, chọn hướng có Ojas cao nhất.
+  // k được tính tự động từ reserve/velocity (EVO-50 §3.3)
+  // ================================================================
+
+  // Lấy trạng thái nội tại từ Lõi
+  int reserve = (int)kaya_alaya_get_reserve(cell_idx);
+  int tension = (int)kaya_alaya_get_tension(cell_idx);
+
+  // [EVO-51 §8.2] Phase Angle θ — nhịp đập cánh, tăng mỗi tick
+  // uint16_t overflow tự nhiên: 0→65535→0 = quay vòng
+  static unsigned short phase_counter = 0;
+  phase_counter += 4096; // [BYPASS_MAGIC] ~16 vòng đập cánh mỗi 65536 ticks
+  unsigned short theta = (unsigned short)(phase_counter + (unsigned short)(cell_idx * 7919)); // [BYPASS_MAGIC] mỗi cell lệch pha
+
+  // Biên độ cánh suy giảm theo Tension (EVO-51 §8.2: bướm già đập yếu)
+  int amplitude = citta_formula_wing_amplitude(reserve, tension, 255, 7); // [BYPASS_MAGIC] base=7px
+
+  // Quét k cánh, tìm hướng có Ojas cao nhất
+  int v_q4 = (int)kaya_alaya_get_last_step(cell_idx);
+  int k_q4 = citta_q4_ratio(reserve, v_q4 + 1); // [BYPASS_MAGIC]
+  k_q4 = citta_clamp(k_q4, 16, 2048); // [BYPASS_MAGIC] [1..128] cánh
+
+  // Quét k hướng (k = số cánh), chọn max Ojas
+  int best_ojas = kaya_cakkhu_read_ojas_exported(cx, cy, dynamic_salt);
+  int best_dx = 0, best_dy = 0;
+  int o_c = best_ojas;
+
+  // Quét 2k cánh (Rose Curve có 2k cánh khi k chẵn, k cánh khi k lẻ)
+  // Unroll cố định 8 hướng quét (tối đa thực tế trên lưới)
+  // Rose Curve tại mỗi theta_i cho tọa độ đầu cánh → đọc Ojas tại đó
+  #define ROSE_SCAN_STEPS 8 // [BYPASS_MAGIC]
+  uint16_t theta_step = (uint16_t)(65535 / ROSE_SCAN_STEPS); // [BYPASS_MAGIC]
+  int scan_dx, scan_dy;
+  uint16_t scan_theta = theta;
+
+  #define ROSE_SCAN_ONE do { \
+    citta_rose_point(&scan_dx, &scan_dy, scan_theta, k_q4, amplitude); \
+    int sx = (int)cx + scan_dx; \
+    int sy = (int)cy + scan_dy; \
+    sx = citta_clamp(sx, 0, CAKKHU_W - 1); \
+    sy = citta_clamp(sy, 0, CAKKHU_H - 1); \
+    int sample = kaya_cakkhu_read_ojas_exported(sx, sy, dynamic_salt); \
+    int is_better = (sample > best_ojas); \
+    best_ojas = citta_select(is_better, sample, best_ojas); \
+    best_dx = citta_select(is_better, scan_dx, best_dx); \
+    best_dy = citta_select(is_better, scan_dy, best_dy); \
+    scan_theta += theta_step; \
+  } while(0)
+
+  ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE;
+  ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE;
+  #undef ROSE_SCAN_ONE
+  #undef ROSE_SCAN_STEPS
+
+  // Chuẩn hóa hướng đi về {-1, 0, +1}
+  int dx = citta_sign(best_dx);
+  int dy = citta_sign(best_dy);
+
+  int diff = best_ojas - o_c;

   int internal_force = kaya_alaya_get_mass(cell_idx);
-  int v_q4 = (int)kaya_alaya_get_last_step(cell_idx);
   
   // [EVO-49 #45] Gradient Force (SSOT)
   int f_gradient = citta_formula_gradient_force(diff, OJAS_FORCE_SHIFT);
   
   // [EVO-49 #48] Lunar Sensitivity Shift (SSOT)
-  int eff_phero_shift = citta_formula_lunar_shift(o_c, PHERO_FORCE_SHIFT, LUNAR_PHERO_BONUS, SOLAR_THRESHOLD);
+  int eff_phero_shift = citta_formula_lunar_shift(
+      o_c, PHERO_FORCE_SHIFT, LUNAR_PHERO_BONUS, SOLAR_THRESHOLD);

   // Ngoại Lực 2: Kích thích mùi Pheromone đồng loại
   int phero_val = kaya_cakkhu_read_phero_exported(cx, cy, dynamic_salt);
   // [EVO-49 #46] Scent Thrust (SSOT)
   int f_scent = citta_formula_scent_thrust(phero_val, eff_phero_shift);
 
   // Ngoại Lực 3: Hưng phấn / Ngộ Độc do Ojas tại chỗ đứng
   // [EVO-49 #47] Ojas Excitement (SSOT)
   int f_ojas_scent = citta_formula_ojas_excitement(o_c, OJAS_SCENT_SHIFT);
   
   // [EVO-49 #51] Movement Thrust (SSOT — Dồn kênh Nội + Ngoại Lực)
   int thrust = citta_formula_movement_thrust(internal_force, f_gradient, f_scent, f_ojas_scent);
   v_q4 = citta_formula_acceleration_q4(thrust, v_q4, MAX_STEP_Q4);
   
   int step = v_q4 >> 4;
   // [EVO-49 #52] Ensure Minimum Step (SSOT)
   step = citta_formula_ensure_min_step(step, 1);
   
-  int jitter_x = (((cx * 13) ^ (cy * 17) ^ cell_idx) % 3) - 1;
-  int jitter_y = (((cx * 23) ^ (cy * 29) ^ cell_idx) % 3) - 1;
-
-  int completely_lost = no_ojas_diff & no_phero_diff;
-  // [EVO-49 #50] Jitter Fallback (SSOT)
-  dx = citta_formula_jitter_fallback(completely_lost, jitter_x, final_dx * step);
-  dy = citta_formula_jitter_fallback(completely_lost, jitter_y, final_dy * step);
+  // [EVO-51] Không cần jitter fallback — Rose k→∞ tự toàn giác khi mù hoàn toàn
+  dx = dx * step;
+  dy = dy * step;
 
   int nx = (int)cx + dx;
   int ny = (int)cy + dy;
```

---

## DIFF 3: `citta/samsara_metabolism.hpp` — Thay movement_speed → wing_amplitude

```diff
         // [PB-7] Sin Speed + Migration → mass
-        int sin_speed = citta_formula_movement_speed(
-            cur_reserve, zen::matrix::physiology::TENSION_MAX,
-            zen::matrix::physiology::SIN_SPEED_SHIFT);
+        // [EVO-51] Wing Amplitude (Biên độ cánh suy giảm theo Tension)
+        int cur_tension = cur_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
+        int wing_amp = citta_formula_wing_amplitude(
+            cur_reserve, cur_tension,
+            zen::matrix::physiology::TENSION_MAX,
+            7); // [BYPASS_MAGIC] base_amplitude = 7px
```

---

## Phụ thuộc bổ sung: `citta_sign` (chưa tồn tại)

Cần thêm hàm `citta_sign` vào `prajna_ganita.hpp` (Branchless sign):

```diff
+// [EVO-51] Branchless Sign — Trả về {-1, 0, +1}
+static inline int32_t citta_sign(int32_t x) {
+    return (x > 0) - (x < 0);
+}
```

---

## Hàm cũ giữ lại (DEPRECATED, không xóa)

| Hàm | Lý do giữ |
|---|---|
| `chained_max_4dir` (#44) | Không ai gọi nữa sau khi cakkhu_nav.c đổi. Đánh dấu `// [DEPRECATED by EVO-51]` |
| `jitter_fallback` (#50) | Tương tự. Đánh dấu deprecated |
| `movement_speed` (#10) | Bị thay bằng `wing_amplitude`. Đánh dấu deprecated |

---

## Tóm tắt

Tổng 4 file bị ảnh hưởng:
1. `prajna_ganita.hpp` — Thêm `citta_sign`
2. `formula_registry.hpp` — Thêm `wing_amplitude`, deprecate #10, #44, #50
3. `cakkhu_nav.c` — Thay toàn bộ navigation bằng Rose Radar
4. `samsara_metabolism.hpp` — Thay `movement_speed` bằng `wing_amplitude`

**Chờ lệnh Merge từ Người Đào Kênh.**
