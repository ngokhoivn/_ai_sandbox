# SANDBOX: Tịnh Hóa Tàn Tích EVO-77 (Trophic Cascade V2 - Semantic Thresholding)

**Mục tiêu:**
Khắc phục hiện tượng "Ontology Leakage" khi kênh `G_RUPA` (Hình Thái) bị nhầm lẫn giữa Sinh vật sống (Alive Biomass), Môi trường vô cơ (Camera Sobel), và Xác chết (Dead Biomass). Bản vá này khóa các ranh giới Ontology bằng Semantic Thresholding (Ngưỡng 128) để bảo vệ chuỗi thức ăn (Detritus Ecology) mà không làm mất đi thân xác vật lý của sinh vật sống.

## RAW DIFF (Native Vision)

File: `maya/native_vision.cpp`

```diff
@@ -263,7 +263,9 @@
                 } else {
                     smooth_edge = (prev_edge * 3) >> 2;
                 }
 
+                // [EVO-77 Ontology Lock] Cắt trần vật lý vô cơ ở mức 128
+                // Đảm bảo cạnh bàn/Sobel không bao giờ bị PDE nhầm thành Xác chết (255)
+                if (smooth_edge > 128) smooth_edge = 128;
                 loka_mmap[dest_idx + 1] = smooth_edge; 
                 
                 // 2. OJAS: Ma Trận Trọng Lực (Gravity Well Gradient)
```

## RAW DIFF (Dharma CA)

File: `dharma/ssot_panca_khandha_ca.c`

### Phase 1: Render Membrane (Bảo lưu hình thể)

```diff
@@ -36,11 +36,14 @@
         int map_idx = (py * CAKKHU_W + px) * LOKA_CHANNELS;
         zen_u8* pixel = (zen_u8 *)(((long)(g_loka_map + map_idx) & valid_mem) | ((long)dummy & ~valid_mem));
         
-        pixel[LOKA_G_RUPA] = citta_formula_loka_render_mask(is_alive_mask, 255, pixel[LOKA_G_RUPA]);
         pixel[LOKA_A_PHERO] = citta_formula_loka_render_mask(is_alive_mask, (zen_u8)tension, pixel[LOKA_A_PHERO]);
         
         int pacemaker_mask = -(is_pacemaker >= 1);
         pixel[LOKA_W_SPAWN] = citta_formula_loka_render_mask(pacemaker_mask, 255, pixel[LOKA_W_SPAWN]);
         
-        pixel[LOKA_B_WATER] = citta_formula_loka_render_mask(is_dead_mask, 255, pixel[LOKA_B_WATER]);
+        // [EVO-77 Ontology Lock] Sinh vật sống chiếm không gian vật lý mỏng (32). Xác chết đặc (255).
+        zen_u8 g_alive = citta_formula_loka_render_mask(is_alive_mask, 32, pixel[LOKA_G_RUPA]);
+        pixel[LOKA_G_RUPA] = citta_formula_loka_render_mask(is_dead_mask, 255, g_alive);
     }
 }
```

### Phase 2: PDE Diffusion (Khóa chuỗi thức ăn ở mốc 128)

```diff
@@ -107,17 +107,19 @@
             
             // Tính khuếch tán G
             int diff_g = citta_formula_pde_morphology_diffusion(g_sum, g_c, grad_a_x, grad_a_y);
             
-            // [CŨ] B ăn G, B dập R, A diệt B
-            int b_eats_g = diff_g >> PATHOGEN_INCUBATION_SHIFT;
+            // [EVO-77 Ontology Lock] Tách Cõi Vô Cơ (Môi trường) và Cõi Hữu Cơ (Xác chết)
+            // Chỉ G > 128 mới được coi là Biomass phân hủy được. G <= 128 là Môi trường/Cơ thể sống.
+            int is_organic_mask = -(g_c > 128); // 0xFFFFFFFF nếu xác chết, 0 nếu vô cơ
+            
+            // Tảo (B) ăn G nhưng chỉ kích hoạt nếu đó là Xác chết
+            int b_eats_g = (diff_g >> PATHOGEN_INCUBATION_SHIFT) & is_organic_mask;
             int b_dampens_r = diff_b >> 2; 
             int a_neutralizes_b = diff_a >> MACROPHAGE_EAT_SHIFT;
             int exothermic_heat = a_neutralizes_b;
 
             int r_evaporates_g = diff_r >> 3; 
             int r_dries_b = diff_r >> 2;      
 
-            int g_decay_total = diff_g >> 4;  
+            // Phân hủy sinh nhiệt chỉ xảy ra với xác chết hữu cơ
+            int g_decay_total = (diff_g >> 4) & is_organic_mask;  
             int g_decays_r = g_decay_total >> 1; 
```

## Giải Thích Lớp Kiến Trúc Cấu Cấu Trúc G Mới
Kênh `G_RUPA` giờ đây hoạt động như một Structural Density Field với các ngưỡng phân lớp:
- **`G < 32`:** Hư không.
- **`G = 32`:** **Thân Xác Sống.** Đủ năng lượng để làm nhiễu sóng PDE (Ma sát), nhưng do `< 128` nên hoàn toàn trơ trọi (Không sinh tảo, không thối rữa).
- **`G = 32 -> 128`:** **Môi trường vô cơ (Cạnh bàn/Sobel).** Dễ dàng bị đẩy lùi bởi lực hút trọng trường, đóng vai trò chướng ngại vật thuần túy.
- **`G = 255`:** **Xác Chết Hữu Cơ (Decomposable Biomass).** Do `> 128`, nó kích hoạt mạnh mẽ chuỗi thức ăn thối rữa (Sinh Tảo B và Sinh Nhiệt Exothermic). Khi cái xác này bị ăn mòn và khuếch tán tàn lụi xuống dưới 128, nó ngừng phân hủy và hóa thành bụi trần vô cơ (Inert Dust) vĩnh viễn nằm lại trong Màng Không Gian.

> 🛑 **CHỜ LỆNH:** Sandbox V2 đã được cập nhật hoàn chỉnh với ranh giới `128` để khóa các Bản Thể vật lý. Nếu Đạo diễn thấy logic này chặt chẽ, xin hãy ra lệnh **"Merge"** để kết xuất thực tại!
