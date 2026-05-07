# [SANDBOX] Citta 8-Way Torus Physics (Đại Dương Dịch Kính)

> **Mục tiêu:** Thực thi Bản Thể Luận Nội Nhãn (EVO-75). Biến lưới `CAKKHU` 14x14 thành một Hình Cầu (Topology Torus) với khả năng khuếch tán Nhiệt (Ojas) và Sóng (Cytokine) theo 8 hướng (Moore Neighborhood). Đập bỏ hoàn toàn vực thẳm và biên giới tĩnh.

## RAW DIFF: `kaya/kamma/kamma_ca.c`

```diff
--- a/kaya/kamma/kamma_ca.c
+++ b/kaya/kamma/kamma_ca.c
@@ -82,21 +82,32 @@
             int w_c = w_mem[idx];            // Power
 
-            // Boundary Capping O(1)
-            int up_idx    = idx - (CAKKHU_W & -(y > 0));
-            int down_idx  = idx + (CAKKHU_W & -(y < CAKKHU_H - 1));
-            int left_idx  = idx - (1 & -(x > 0));
-            int right_idx = idx + (1 & -(x < CAKKHU_W - 1));
+            // [EVO-75] Lưới Wrap-around Torus (O(1) Branchless)
+            int y_up   = (y - 1 + CAKKHU_H) % CAKKHU_H;
+            int y_down = (y + 1) % CAKKHU_H;
+            int x_left = (x - 1 + CAKKHU_W) % CAKKHU_W;
+            int x_right= (x + 1) % CAKKHU_W;
+
+            // Tọa độ 8 hướng (Moore Neighborhood)
+            int up_idx    = y_up * CAKKHU_W + x;
+            int down_idx  = y_down * CAKKHU_W + x;
+            int left_idx  = y * CAKKHU_W + x_left;
+            int right_idx = y * CAKKHU_W + x_right;
+            int ul_idx    = y_up * CAKKHU_W + x_left;
+            int ur_idx    = y_up * CAKKHU_W + x_right;
+            int dl_idx    = y_down * CAKKHU_W + x_left;
+            int dr_idx    = y_down * CAKKHU_W + x_right;
 
             zen_u32 up = rgba_mem[up_idx];
             zen_u32 down = rgba_mem[down_idx];
             zen_u32 left = rgba_mem[left_idx];
             zen_u32 right = rgba_mem[right_idx];
+            zen_u32 ul = rgba_mem[ul_idx];
+            zen_u32 ur = rgba_mem[ur_idx];
+            zen_u32 dl = rgba_mem[dl_idx];
+            zen_u32 dr = rgba_mem[dr_idx];
 
-            // Tách các Kênh của Láng giềng
-            int r_sum = (up & 0xFF) + (down & 0xFF) + (left & 0xFF) + (right & 0xFF);
-            int b_sum = ((up >> 16) & 0xFF) + ((down >> 16) & 0xFF) + ((left >> 16) & 0xFF) + ((right >> 16) & 0xFF);
-            int w_sum = w_mem[up_idx] + w_mem[down_idx] + w_mem[left_idx] + w_mem[right_idx];
+            // Tách các Kênh của 8 Láng giềng
+            int r_sum = (up & 0xFF) + (down & 0xFF) + (left & 0xFF) + (right & 0xFF)
+                      + (ul & 0xFF) + (ur & 0xFF) + (dl & 0xFF) + (dr & 0xFF);
+            int b_sum = ((up >> 16) & 0xFF) + ((down >> 16) & 0xFF) + ((left >> 16) & 0xFF) + ((right >> 16) & 0xFF)
+                      + ((ul >> 16) & 0xFF) + ((ur >> 16) & 0xFF) + ((dl >> 16) & 0xFF) + ((dr >> 16) & 0xFF);
+            int w_sum = w_mem[up_idx] + w_mem[down_idx] + w_mem[left_idx] + w_mem[right_idx]
+                      + w_mem[ul_idx] + w_mem[ur_idx] + w_mem[dl_idx] + w_mem[dr_idx];
 
             // 1. Kênh R (Truyền Nhiệt - Heat Diffusion)
-            int laplacian_r = r_sum - (r_c << 2);
-            int new_r = r_c + (laplacian_r >> 2) - HEAT_DECAY;
+            int laplacian_r = r_sum - (r_c << 3);  // r_c * 8
+            int new_r = r_c + (laplacian_r >> 3) - HEAT_DECAY;  // (sum - 8*r_c)/8
             new_r = (new_r | -(new_r > 255)) & 0xFF;
             new_r = new_r & -(new_r > 0);
@@ -104,4 +115,4 @@
             // 2. Kênh B (Sóng Âm - Wave Propagation & Damping)
-            int new_b = (b_sum >> 2) - ACOUSTIC_DAMP;
+            int new_b = (b_sum >> 3) - ACOUSTIC_DAMP;
             new_b = (new_b | -(new_b > 255)) & 0xFF;
             new_b = new_b & -(new_b > 0);
@@ -118,5 +129,5 @@
             // 5. Kênh W (Năng Lượng - Viscous Osmosis)
-            int laplacian_w = w_sum - (w_c << 2);
-            int new_w = w_c + (laplacian_w >> 3);
+            int laplacian_w = w_sum - (w_c << 3);
+            int new_w = w_c + (laplacian_w >> 4); // Nhớt hơn nhiệt nên / 16
             new_w = (new_w | -(new_w > 255)) & 0xFF;
             w_buffer[idx] = (zen_u8)(new_w & -(new_w > 0));
```
