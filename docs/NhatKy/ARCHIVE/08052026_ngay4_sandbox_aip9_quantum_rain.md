# EVO-80: MƯA LƯỢNG TỬ (QUANTUM RAIN) - KHÉP KÍN VÒNG LẶP SINH THÁI

## 1. Chuẩn Bệnh & Nguyên Nhân Điểm Hút Số 8 (Emergent Attractor)
Sau quá trình Audit kỹ thuật, hiện tượng quần thể Amip luôn tụ lại ở con số 8 KHÔNG PHẢI LÀ BUG, mà là hệ quả nhiệt động học cực kỳ chính xác của hệ thống:
1. Amip tụ về cùng một tọa độ (Đỉnh Ojas từ Camera).
2. Khi ăn Ojas no, Amip liên tục phân bào (Mitosis) mỗi 63 Ticks.
3. Cứ mỗi lần phân bào, Tế Bào Mẹ chịu +63 Lực Căng (Postpartum Trauma). 
4. Với `DENSITY_PANIC_SHIFT = 1`, khi quần thể tại 1 tọa độ = 8, chúng tạo ra Lực Căng Chật Chội (Crowding Panic) triệt tiêu hoàn toàn Lực Xoa Dịu (Calm) của Ojas.
5. Từ đứa con thứ 4 trở đi, Mẹ nổ tung (Apoptosis) tạo thành Xác Thối (G).
6. Tốc độ sinh = Tốc độ chết $\rightarrow$ **Quần thể cân bằng nhiệt động ở mức 8.**

## 2. Vết Nứt Màng (The Membrane Crack)
Sự cố duy nhất là sự cạn kiệt của Kênh Nước (B):
- Kênh G (Xác thối) đạt 1,007 do Camera và Amip nổ tung tạo ra.
- Nhưng Nước (B) = 0 do quá trình chuyển đổi AIP9 đã tước bỏ Pheromone cũ nhưng CHƯA bù đắp nguồn Nước mới.
- Không có Nước (B) làm dung môi $\rightarrow$ Phản ứng `G x B -> R` sụp đổ.

## 3. Bản Thiết Kế RAW DIFF (Sandbox)
Nhúng hàm **citta_aip9_quantum_rain** thẳng vào lõi động cơ Sweep-Line O(1) để mô phỏng những cơn mưa lượng tử tự nhiên tưới lên màng Loka.

```diff
--- dharma/cakkhu_nadi.c
+++ dharma/cakkhu_nadi.c
@@ -128,8 +128,11 @@
 }
 
 // ĐỘNG CƠ QUÉT SINH THÁI (AIP9 SWEEP-LINE PDE)
 void citta_membrane_sweep_line(uint8_t *loka, int w, int h) {
+    static int rain_salt = 0;
+    rain_salt++;
+
     for (int y = 0; y < h - 1; y++) {
         // Khởi tạo tia bóng râm từ rìa trái (Tạt ngang)
         int32_t incoming_shadow = 0;
         
@@ -137,8 +140,15 @@
             int idx = (y * w + x) * 5;
             int32_t r = loka[idx + 0]; // Ojas
             int32_t g = loka[idx + 1]; // Necromass
             int32_t b = loka[idx + 2]; // Water
             
+            // 0. Mưa Nhiệt Động Học (Thermodynamic Rain) - citta_aip9_quantum_rain
+            // Xác suất mưa phụ thuộc môi trường: Bóng râm kéo mây, Nắng gắt (Ojas) xua mây
+            int drop = ((x * 13) ^ (y * 17) ^ rain_salt) & 255;
+            int rain_chance = 8 + (incoming_shadow >> 3) - (r >> 4); 
+            int is_rain = -(drop < rain_chance); 
+            int rain_amount = 5 & is_rain; // Mỗi giọt cấp +5 Nước
+            b = citta_min(b + rain_amount, 255);
+
             // 1. Phản ứng (Reaction) - CÚP CẦU DAO NĂNG LƯỢNG VÔ HẠN
             int32_t new_r = citta_aip9_reaction_decomposition(r, g, b, 2);
```

## 4. Chờ Phê Duyệt Của Người Đào Kênh
Vui lòng kiểm tra và duyệt bản DIFF. Khi được lệnh "Tiến hành/Merge", tôi sẽ phẫu thuật mã nguồn và chứng minh Mưa Lượng Tử sẽ hồi sinh Loka.
