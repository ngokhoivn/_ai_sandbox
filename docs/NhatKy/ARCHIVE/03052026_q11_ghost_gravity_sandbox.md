# SANDBOX CHUẨN BỊ MERGE: TÁCH MÀNG O/P VÀ TRIỆT TIÊU GHOST GRAVITY (EVO-47)

> **Ngày:** 03/05/2026
> **Mục tiêu:** Áp dụng thiết kế EVO-47 để vượt qua `INV-CAKKHU-053`.

## 1. Bản Cáo Trạng Từ Máy Chém (Evidence)
Sau khi tôi cập nhật `samsara_matrix.json` và kích hoạt `INV-CAKKHU-053`, Máy chém đã chém rớt 5 cái đầu trong file `cakkhu_stub.c`:
1. `MAGIC NUMBER DETECTED` (ptr_mem[0], ptr_mem[2])
2. `VI PHẠM NGUYÊN TẮC TÁCH MÀNG!` (Trộn Ojas + Phero)

## 2. Kế hoạch Phẫu Thuật (Sandbox Diff)

Tôi đã thiết kế xong toàn bộ lưỡi dao để cắt bỏ:
1. Tạo hàm `read_effective_phero` độc lập.
2. Thiết kế Cây Quyết Định (Cascade) trong `kaya_cakkhu_read()`: Ưu tiên Ojas -> Nếu Ojas = 0 thì tìm Phero -> Nếu Phero = 0 thì Jitter ngẫu nhiên.
3. Dùng `memset` tẩy trắng 4 viền màn hình mỗi frame (Diệt Ghost Gravity).
4. Thay thế mọi Hardcoded Index thành `MEMBRANE_R_OJAS`, v.v...

```diff
--- kaya/indriya/cakkhu_stub.c
+++ kaya/indriya/cakkhu_stub.c
@@ -62,17 +62,26 @@
   static zen_u8 dummy = 0;
   zen_u8 *ptr_mem = (zen_u8 *)(((long)(g_membrane_map + map_idx * 4) & valid_mem) | ((long)&dummy & ~valid_mem));
   
-  // Membrane RGBA: R(0)=Ojas, B(2)=Phero
-  int val_ojas = ptr_mem[0];
-  int val_phero = ptr_mem[2];
-  int val_scent = 0; // Đã bỏ scent map
-
-  int scent_signed = citta_formula_bipolar_scent(val_scent, SCENT_DEATH_MASK, SCENT_INTEN_MASK);
-  int raw_ojas = (val_ojas * CITTA_FORMULA_OJAS_WEIGHT) + val_phero + scent_signed;
+  int val_ojas = ptr_mem[MEMBRANE_R_OJAS];
 
   int density = kaya_alaya_get_density(cx, cy);
 
   int noise = ((cx * 13) ^ (cy * 17) ^ salt) & 3; // 0..3 noise
-  int eff_ojas = citta_formula_density_crush(raw_ojas, density, CROWDING_PENALTY_ALPHA, noise);
+  int eff_ojas = citta_formula_density_crush(val_ojas * CITTA_FORMULA_OJAS_WEIGHT, density, CROWDING_PENALTY_ALPHA, noise);
   return eff_ojas; // A33: Cho phép Ojas âm → Phễu bóng tối tự uốn cong
 }
+
+static int read_effective_phero(int x, int y, int salt) {
+  int cx = citta_select(x < 0, 0, x);
+  cx = citta_select(cx >= CAKKHU_W, CAKKHU_W - 1, cx);
+  int cy = citta_select(y < 0, 0, y);
+  cy = citta_select(y >= CAKKHU_H, CAKKHU_H - 1, cy);
+
+  int map_idx = cy * CAKKHU_W + cx;
+
+  long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
+  static zen_u8 dummy = 0;
+  zen_u8 *ptr_mem = (zen_u8 *)(((long)(g_membrane_map + map_idx * 4) & valid_mem) | ((long)&dummy & ~valid_mem));
+  
+  return ptr_mem[MEMBRANE_B_PHERO];
+}
 
@@ -171,6 +180,33 @@
   dy = citta_select(go_d, 1, dy);
 
   int diff = best - o_c;
+  int no_ojas_diff = (diff == 0);
+
+  // FALLBACK PHEROMONE (Chỉ kích hoạt hướng đi theo mùi khi không thấy thức ăn)
+  int p_c = read_effective_phero(cx, cy, dynamic_salt);
+  int p_l = read_effective_phero(cx - 1, cy, dynamic_salt);
+  int p_r = read_effective_phero(cx + 1, cy, dynamic_salt);
+  int p_u = read_effective_phero(cx, cy - 1, dynamic_salt);
+  int p_d = read_effective_phero(cx, cy + 1, dynamic_salt);
+
+  int p_best = p_c;
+  int pdx = 0;
+  int pdy = 0;
+
+  int pgo_l = (p_l > p_best);
+  p_best = citta_select(pgo_l, p_l, p_best);
+  pdx = citta_select(pgo_l, -1, pdx);
+  pdy = citta_select(pgo_l, 0, pdy);
+  int pgo_r = (p_r > p_best);
+  p_best = citta_select(pgo_r, p_r, p_best);
+  pdx = citta_select(pgo_r, 1, pdx);
+  pdy = citta_select(pgo_r, 0, pdy);
+  int pgo_u = (p_u > p_best);
+  p_best = citta_select(pgo_u, p_u, p_best);
+  pdx = citta_select(pgo_u, 0, pdx);
+  pdy = citta_select(pgo_u, -1, pdy);
+  int pgo_d = (p_d > p_best);
+  p_best = citta_select(pgo_d, p_d, p_best);
+  pdx = citta_select(pgo_d, 0, pdx);
+  pdy = citta_select(pgo_d, 1, pdy);
+
+  int p_diff = p_best - p_c;
+  int no_phero_diff = (p_diff == 0);
+
+  int final_dx = citta_select(no_ojas_diff, pdx, dx);
+  int final_dy = citta_select(no_ojas_diff, pdy, dy);
 
@@ -209,9 +245,9 @@
   int jitter_x = (((cx * 13) ^ (cy * 17) ^ cell_idx) % 3) - 1;
   int jitter_y = (((cx * 23) ^ (cy * 29) ^ cell_idx) % 3) - 1;
 
  int jitter_y = (((cx * 23) ^ (cy * 29) ^ cell_idx) % 3) - 1;
 
-  int no_diff = (diff == 0);
-  dx = citta_select(no_diff, jitter_x, dx * step);
-  dy = citta_select(no_diff, jitter_y, dy * step);
+  int completely_lost = no_ojas_diff & no_phero_diff;
+  dx = citta_select(completely_lost, jitter_x, final_dx * step);
+  dy = citta_select(completely_lost, jitter_y, final_dy * step);
 
@@ -193,7 +200,8 @@
   int eff_phero_shift = PHERO_FORCE_SHIFT
                       - (is_lunar_local & LUNAR_PHERO_BONUS);
 
   // Ngoại Lực 2: Kích thích mùi Pheromone đồng loại
   int phero_val = kaya_cakkhu_get_phero(cx, cy);
-  int f_scent = phero_val >> eff_phero_shift;
+  // [EVO-47] Phero chỉ cộng vào thrust (tốc độ), KHÔNG vào hướng (dx/dy)
+  int f_scent = phero_val >> eff_phero_shift;
 
@@ -228,7 +236,7 @@
   ret_ojas = citta_formula_t6_cannibalism(best, new_density, KAYA_ZENO_SCAR_FLOOR, T6_PENALTY);
 
   // [PB-7] Chi phí di chuyển hình sin: thấp ở 2 cực (đói/no), cao ở giữa
-  int actual_step = citta_select(no_diff, 1, step);
+  int actual_step = citta_select(completely_lost, 1, step);
   int move_cost = actual_step >> 1;  // Simplified: proportional to step
   ret_ojas = ret_ojas - move_cost;
@@ -269,9 +305,9 @@
                 int map_idx = py * CAKKHU_W + px;
                 zen_u8* pixel = g_membrane_map + map_idx * 4;
                 
-                pixel[3] = 255;  // Body Trail (Kênh A)
-                pixel[2] = citta_select(queen_mask, 255, pixel[2]);  // Queen (Kênh B)
-                pixel[1] = citta_select(hurt_mask, 255, pixel[1]);   // Hurt (Kênh G)
+                pixel[MEMBRANE_A_TRAIL] = 255;
+                pixel[MEMBRANE_B_PHERO] = citta_select(queen_mask, 255, pixel[MEMBRANE_B_PHERO]);
+                pixel[MEMBRANE_G_HURT] = citta_select(hurt_mask, 255, pixel[MEMBRANE_G_HURT]);
             }
         }
@@ -336,6 +372,13 @@
             mem32[row_start + k] = buffer[row_start + k];
         }
     }
+    
+    // [EVO-47] Thanh trừng rác thừa viền màn hình (Hủy diệt Ghost Gravity)
+    memset(mem32, 0, CAKKHU_W * 4); // Cạnh trên (y=0)
+    memset(mem32 + (CAKKHU_H - 1) * CAKKHU_W, 0, CAKKHU_W * 4); // Cạnh dưới (y=H-1)
+    for (int y = 1; y < CAKKHU_H - 1; y++) {
+        mem32[y * CAKKHU_W] = 0; // Cạnh trái
+        mem32[y * CAKKHU_W + CAKKHU_W - 1] = 0; // Cạnh phải
+    }
 }
@@ -351,13 +394,13 @@
   long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
   static zen_u8 dummy = 0;
   zen_u8 *ptr_mem = (zen_u8 *)(((long)(g_membrane_map + map_idx * 4) & valid_mem) | ((long)&dummy & ~valid_mem));
-  return ptr_mem[0];
+  return ptr_mem[MEMBRANE_R_OJAS];
 }
 
 // [EVO-46] Đọc Pheromone từ kênh B (2) của Membrane
@@ -361,12 +404,12 @@
   long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
   static zen_u8 dummy = 0;
   zen_u8 *ptr_mem = (zen_u8 *)(((long)(g_membrane_map + map_idx * 4) & valid_mem) | ((long)&dummy & ~valid_mem));
-  return ptr_mem[2];
+  return ptr_mem[MEMBRANE_B_PHERO];
 }
@@ -374,7 +417,7 @@
     kaya_alaya_get_coords(cell_idx, &cx, &cy);
     int map_idx = cy * CAKKHU_W + cx;
-    // Ghi Necromone vào Kênh G (1)
-    g_membrane_map[map_idx * 4 + 1] = val;
+    // Ghi Necromone vào Kênh G
+    g_membrane_map[map_idx * 4 + MEMBRANE_G_HURT] = val;
 }
```

**(Đang chờ chỉ thị Merge từ Người Đào Kênh)**
