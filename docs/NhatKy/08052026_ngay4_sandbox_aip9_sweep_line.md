# 08/05/2026 - Sandbox Động Cơ Quét Sinh Thái (AIP9 PDE)
*Theo EVO-79 & INV-CAKKHU-054*

## 1. Mở Đầu (Phân tích Vi Phạm Audit)
Naraka đã giáng búa chém (Exit Code 1) với mã `INV-CAKKHU-054` do Cakkhu (`dharma/cakkhu_nadi.c`) hiện tại chỉ đang chép đè hình ảnh vào Màng Loka mà **CHƯA** có Động cơ Quét không gian (Sweep-Line PDE) để thực thi phương trình AIP9. 

## 2. Thiết kế Động cơ Sweep-Line
Động cơ Quét không gian sẽ chạy một vòng quét Gauss-Seidel trái sang phải (`x`), trên xuống dưới (`y`) qua mảng `LOKA_MATRIX` (RGBAW = 5 channels).

Tại mỗi ô pixel, động cơ thực hiện 3 nhát chém theo Toán học Không gian:

### A. Phản Ứng (Reaction Tensor) - (Bảo Toàn Khối Lượng)
- Xác thối (G) gặp Nước (B) sẽ sinh ra Thức ăn/Tảo (R). Sử dụng `citta_aip9_reaction_decomposition` và `citta_aip9_reaction_decomposition_loss` để tiêu hao G, ngăn chặn "năng lượng vô hạn" (Entropy violation).
- Ánh sáng Mặt trời từ Tảo (R) sẽ thiêu đốt bốc hơi Nước (B). Cản lại bởi `incoming_shadow` (Bóng râm).

### B. Dịch Chuyển (Advection Tensor)
- Ánh nắng tạt ngang từ Trái sang Phải. Biến `incoming_shadow` trượt qua từng pixel, cản nhiệt bốc hơi, rồi suy hao (decay) nếu đi qua khoảng trống. Nó sẽ hình thành Trục Khí Hậu Mặt Trời.

### C. Khuếch Tán (Diffusion Tensor)
- Nước (B) chảy tràn sang phải và xuống dưới. Tuân thủ tuyệt đối định luật **Sweep-Line Conservation** (`center -= flow; neighbor += flow`). Việc cập nhật in-place sinh ra những con sóng và dòng sông (River memory) chứ không phải hồ nước tĩnh.

## 3. RAW DIFF (Bằng chứng thiết kế vật lý)

```diff
--- dharma/cakkhu_nadi.c
+++ dharma/cakkhu_nadi.c
@@ -126,11 +126,45 @@
     }
   }
 }
 
+// ĐỘNG CƠ QUÉT SINH THÁI (AIP9 SWEEP-LINE PDE)
+void citta_membrane_sweep_line(uint8_t *loka, int w, int h) {
+    for (int y = 0; y < h - 1; y++) {
+        // Khởi tạo tia bóng râm từ rìa trái (Tạt ngang)
+        int32_t incoming_shadow = 0;
+        
+        for (int x = 0; x < w - 1; x++) {
+            int idx = (y * w + x) * 5;
+            int32_t r = loka[idx + 0]; // Ojas
+            int32_t g = loka[idx + 1]; // Necromass
+            int32_t b = loka[idx + 2]; // Water
+            
+            // 1. Phản ứng (Reaction) - CÚP CẦU DAO NĂNG LƯỢNG VÔ HẠN
+            int32_t new_r = citta_aip9_reaction_decomposition(r, g, b, 2);
+            g = citta_aip9_reaction_decomposition_loss(g, b, 2);
+            r = new_r;
+            b = citta_aip9_reaction_evaporation(b, r, incoming_shadow, 3);
+            
+            // 2. Khuếch tán (Diffusion) - Nước chảy lan
+            int right_idx = (y * w + x + 1) * 5;
+            int32_t flow_x = citta_aip9_diffusion(b, loka[right_idx + 2], 2);
+            b -= flow_x;
+            loka[right_idx + 2] += flow_x;
+
+            int down_idx = ((y + 1) * w + x) * 5;
+            int32_t flow_y = citta_aip9_diffusion(b, loka[down_idx + 2], 2);
+            b -= flow_y;
+            loka[down_idx + 2] += flow_y;
+            
+            // 3. Dịch chuyển tia Bóng râm (Advection)
+            incoming_shadow = citta_aip9_advection_shadow(incoming_shadow, r, 5);
+            
+            // Lưu trạng thái
+            loka[idx + 0] = (uint8_t)r;
+            loka[idx + 1] = (uint8_t)g;
+            loka[idx + 2] = (uint8_t)b;
+        }
+    }
+}
 
 // 4. HÀM CHỦ QUANG HỢP ĐIỂM ẢNH
 void citta_phototropism_sense(int32_t *vision_buffer, int w, int h,
                               uint8_t *out_loka_matrix) {
   citta_extract_pheromone_map_native(vision_buffer, w, h, out_loka_matrix);
+  // Khởi động cuồng phong sinh thái
+  citta_membrane_sweep_line(out_loka_matrix, w, h);
 }
```

## User Review Required

> [!IMPORTANT]  
> Xin Đạo diễn phê duyệt thiết kế và bản RAW DIFF này (Đã tích hợp bản vá Lỗ Hổng Entropy mà Đạo diễn vạch trần).  
> Ngay khi Đạo diễn lệnh "Tiến hành/Merge", em sẽ tạo `citta_aip9_reaction_decomposition_loss` trong lõi toán học và ốp diff vào Cakkhu.
