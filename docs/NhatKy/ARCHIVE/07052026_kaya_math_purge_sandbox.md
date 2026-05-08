# Sandbox: Tịnh Hóa Toán Học Lớp Kaya (Mathematical Purge)

## Mục tiêu
Dứt điểm 3 "ổ dịch" toán học inline đang chạy tự do trong `Kaya` mà không chịu sự quản lý của Lõi Toán Học (`kaya_ganita.h` và `formula_registry.hpp`), vi phạm nguyên lý Nhất Niệm Vô Phân và [INV-KAYA-049].

---

## 1. Khai báo Định Lý Khí Quyển (Thermodynamic PDEs) vào Lõi Toán Học

**File:** `kaya/kaya_ganita.h`

```diff
+// ════════════════════════════════════════════════════════════════════
+// [EVO-49] TOÁN HỌC KHÍ QUYỂN (THERMODYNAMIC PDEs)
+// ════════════════════════════════════════════════════════════════════
+
+// 1. Kênh R: Truyền Nhiệt (Heat Diffusion)
+static inline int citta_formula_pde_heat_diffusion(int r_sum, int r_c, int g_c) {
+    int laplacian_r = r_sum - (r_c << 3);
+    int heat_diffused = r_c + (laplacian_r >> LAPLACIAN_R_SHIFT);
+    int cataract_shadow = g_c >> CATARACT_SHADOW_SHIFT;
+    int new_r = heat_diffused - HEAT_DECAY - cataract_shadow;
+    new_r = (new_r | -(new_r > 255)) & 0xFF;
+    return new_r & -(new_r > 0);
+}
+
+// 2. Kênh A: Tiêu Biến Mùi (Radio Decay)
+static inline int citta_formula_pde_radio_decay(int a_c) {
+    int new_a = a_c - RADIO_DECAY;
+    new_a = (new_a | -(new_a > 255)) & 0xFF;
+    return new_a & -(new_a > 0);
+}
+
+// 3. Kênh G: Hình Thái Phân Rã (Morphology Decay)
+static inline int citta_formula_pde_morphology_decay(int g_c, int new_a) {
+    int phagocytosis_eat = new_a << MACROPHAGE_EAT_SHIFT;
+    int new_g = g_c - MORPH_DECAY - phagocytosis_eat;
+    new_g = (new_g | -(new_g > 255)) & 0xFF;
+    return new_g & -(new_g > 0);
+}
+
+// 4. Kênh B: Viêm Di Căn (Acoustic Dampening & Pathogen)
+static inline int citta_formula_pde_pathogen_spawn(int b_sum, int g_c) {
+    int pathogen_spawn = g_c >> PATHOGEN_INCUBATION_SHIFT;
+    int new_b = (b_sum >> 3) - ACOUSTIC_DAMP + pathogen_spawn;
+    new_b = (new_b | -(new_b > 255)) & 0xFF;
+    return new_b & -(new_b > 0);
+}
+
+// 5. Kênh W: Hóa Ứng Động Nhớt (Cytokine Diffusion)
+static inline int citta_formula_pde_cytokine_diffusion(int w_sum, int w_c) {
+    int laplacian_w = w_sum - (w_c << 3);
+    int new_w = w_c + (laplacian_w >> LAPLACIAN_W_SHIFT);
+    new_w = (new_w | -(new_w > 255)) & 0xFF;
+    return new_w & -(new_w > 0);
+}
+
+// 6. Kênh A (Indriya): Bốc hơi mùi trong Cakkhu (Pheromone Decay)
+static inline int citta_formula_phero_decay(int out_loka_phero, int incoming_b) {
+    int decayed_phero = (out_loka_phero * 245) >> 8;
+    int new_phero = decayed_phero + incoming_b;
+    new_phero = (new_phero | -(new_phero > 255)) & 0xFF;
+    return new_phero & -(new_phero > 0);
+}
+
+// 7. Oculomotor Torque (Quán Tính Dòng chảy)
+static inline int citta_formula_oculomotor_flow(int saccade_d) {
+    return (saccade_d > 10) - (saccade_d < -10);
+}
```

---

## 2. Loại bỏ tính toán Inline trong `kamma_ca.c` (Cơ bắp Loka)

**File:** `kaya/kamma/kamma_ca.c`

```diff
-            int flow_x = (saccade_dx > 10) - (saccade_dx < -10);
-            int flow_y = (saccade_dy > 10) - (saccade_dy < -10);
+            int flow_x = citta_formula_oculomotor_flow(saccade_dx);
+            int flow_y = citta_formula_oculomotor_flow(saccade_dy);

...

-            // 1. Kênh R (Truyền Nhiệt - Heat Diffusion)
-            int laplacian_r = r_sum - (r_c << 3);  // r_c * 8
-            int heat_diffused = r_c + (laplacian_r >> LAPLACIAN_R_SHIFT);
-            int cataract_shadow = g_c >> CATARACT_SHADOW_SHIFT; // ID 18 chan ID 6
-            int new_r = heat_diffused - HEAT_DECAY - cataract_shadow;
-            new_r = (new_r | -(new_r > 255)) & 0xFF;
-            new_r = new_r & -(new_r > 0);
+            int new_r = citta_formula_pde_heat_diffusion(r_sum, r_c, g_c);

-            // 4. Kênh A (Bạch Cầu - Tiêu biến)
-            int new_a = a_c - RADIO_DECAY;
-            new_a = (new_a | -(new_a > 255)) & 0xFF;
-            new_a = new_a & -(new_a > 0);
+            int new_a = citta_formula_pde_radio_decay(a_c);

-            // 3. Kênh G (Hình Thái - Ruồi Bay phân rã)
-            int phagocytosis_eat = new_a << MACROPHAGE_EAT_SHIFT; // ID 7 an ID 11
-            int new_g = g_c - MORPH_DECAY - phagocytosis_eat;
-            new_g = (new_g | -(new_g > 255)) & 0xFF;
-            new_g = new_g & -(new_g > 0);
+            int new_g = citta_formula_pde_morphology_decay(g_c, new_a);

-            // 2. Kênh B (Ổ Viêm - Mầm Bệnh Lây Lan)
-            int pathogen_spawn = g_c >> PATHOGEN_INCUBATION_SHIFT; // ID 12 no tu ID 11
-            int new_b = (b_sum >> 3) - ACOUSTIC_DAMP + pathogen_spawn;
-            new_b = (new_b | -(new_b > 255)) & 0xFF;
-            new_b = new_b & -(new_b > 0);
+            int new_b = citta_formula_pde_pathogen_spawn(b_sum, g_c);

-            // 5. Kênh W (Cytokine - Hóa ứng động nhớt)
-            int laplacian_w = w_sum - (w_c << 3);
-            int new_w = w_c + (laplacian_w >> LAPLACIAN_W_SHIFT); // Nhớt hơn nhiệt nên khuếch tán chậm hơn
-            new_w = (new_w | -(new_w > 255)) & 0xFF;
-            new_w = new_w & -(new_w > 0);
+            int new_w = citta_formula_pde_cytokine_diffusion(w_sum, w_c);
```

---

## 3. Loại bỏ tính toán Inline trong `cakkhu_nadi.c` (Võng Mạc)

**File:** `kaya/indriya/cakkhu_nadi.c`

```diff
-      // [EVO-76] Pheromone ghi vào Kênh A (3) của Loka
-      int32_t decayed_phero =
-          ((int32_t)out_loka_matrix[out_idx * 5 + 3] * 245) >> 8;
-      out_loka_matrix[out_idx * 5 + 3] =
-          (uint8_t)citta_clamp(decayed_phero + pheromone_b, 0, 255);
+      // [EVO-76] Gọi công thức Lõi để tiêu biến Pheromone
+      out_loka_matrix[out_idx * 5 + 3] = (uint8_t)citta_formula_phero_decay(
+          out_loka_matrix[out_idx * 5 + 3], pheromone_b);
```

---

## 4. Tịnh hóa Bào Tương (Lạm dụng `citta_select`) trong `cytoplasm_dich_bao.c`

**File:** `kaya/alaya/cytoplasm_dich_bao.c`

```diff
-  int safe_n = citta_select(count > 63, 63, count);
-  safe_n = citta_select(safe_n < 1, 1, safe_n);
+  int safe_n = citta_clamp(count, 1, 63);

...

-      cell->x = (unsigned short)citta_select(trigger, x, cell->x);
-      cell->y = (unsigned short)citta_select(trigger, y, cell->y);
-      cell->mass = (short)citta_select(trigger, 1, cell->mass);
-      cell->radius = (unsigned short)citta_select(trigger, CELL_RADIUS_DEFAULT, cell->radius);
+      cell->x = (unsigned short)citta_formula_loka_render_mask(trigger, x, cell->x);
+      cell->y = (unsigned short)citta_formula_loka_render_mask(trigger, y, cell->y);
+      cell->mass = (short)citta_formula_loka_render_mask(trigger, 1, cell->mass);
+      cell->radius = (unsigned short)citta_formula_loka_render_mask(trigger, CELL_RADIUS_DEFAULT, cell->radius);

...

-  cx = citta_select(cx >= CAKKHU_W, CAKKHU_W - 1, cx);
-  cy = citta_select(cy >= CAKKHU_H, CAKKHU_H - 1, cy);
+  cx = citta_formula_coord_clamp(cx, CAKKHU_W);
+  cy = citta_formula_coord_clamp(cy, CAKKHU_H);
```
