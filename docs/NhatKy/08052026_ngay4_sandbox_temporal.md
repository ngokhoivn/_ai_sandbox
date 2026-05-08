# SANDBOX: Tịnh Hóa Nhiễu Tường (Temporal & Saturation Dual Filter)

**Mục tiêu:**
Triệt tiêu hoàn toàn hiện tượng "Nhiễu Tường" (Wall Noise) trên HUD do kênh `G_RUPA` (Hình Thái) bị vấy bẩn bởi sự nhiễu loạn của Camera. Bản vá này áp dụng 2 màng lọc vật lý kết hợp: Saturation Cutoff (Triệt tiêu nhiễu hạt) và Temporal Mask (Chỉ ghi nhận hình thái khi có ma sát chuyển động).

## Mổ Xẻ Nguyên Nhân (Root Cause)

1. **Lỗ hổng Hue trên Nền Xám (Saturation Noise):** 
Trên một mảng tường xám hoặc thiếu sáng (Độ bão hòa màu Saturation rất thấp), cấu trúc RGB gần như cân bằng (VD: `100, 100, 100`). Chỉ một biến động cực nhỏ do nhiễu hạt (noise) của Camera (VD: `101, 100, 100`) cũng khiến giá trị `Hue` (Màu sắc) bị lật ngoạn mục (từ 0 lên 85 hoặc 170). 
Hậu quả: Camera ghi nhận bức tường xám như một bữa tiệc nhấp nháy đa sắc cầu vồng siêu tốc!

2. **Cạm bẫy Temporal EMA:** 
Sự nhấp nháy Hue điên cuồng đó khiến biến thiên thời gian (`diff_t`) luôn ở mức cao. Màng lọc EMA (Exponential Moving Average) hoàn toàn bị đánh lừa, cho rằng bức tường "đang chuyển động mãnh liệt". Từ đó, hàm Sobel vạch ra chi chít những đường trắng (G_RUPA) trên mảng tường trống.

## Giải Pháp: Dual Filtering
- **Lớp 1:** Nếu vùng bị xám/tối (Saturation < 15), ta ép `Hue = 0`. Giết chết sự nhiễu loạn từ trong trứng nước.
- **Lớp 2:** Dùng `diff_t` làm "Công tắc". Cạnh biên tĩnh (`diff_x + diff_y`) chỉ được kích hoạt nếu có "Ma sát động" (`diff_t > 8`). Tường tĩnh sẽ vô hình (G_RUPA = 0).

## RAW DIFF (Native Vision)

File: `maya/native_vision.cpp`

```diff
@@ -220,8 +220,13 @@
                 // Luma thô (Trung bình)
                 uint8_t luma = (r + g + b) / 3;
                 
-                // Tính Hue hiện tại
-                uint8_t current_hue = fast_hue_u8(r, g, b);
+                // [MỚI] Lớp 1: Lọc nhiễu hạt bằng Saturation
+                uint8_t cmax = (r > g) ? ((r > b) ? r : b) : ((g > b) ? g : b);
+                uint8_t cmin = (r < g) ? ((r < b) ? r : b) : ((g < b) ? g : b);
+                uint8_t sat = cmax - cmin;
+                
+                // Ép Hue về 0 nếu vùng xám/thiếu sáng (sat thấp) để tránh nhiễu Hue
+                uint8_t current_hue = (sat > 15) ? fast_hue_u8(r, g, b) : 0;
 
                 // Cập nhật Temporal EMA Hue (Fixed-Point Circular)
                 int ema_val = ema_hue[ema_idx] >> 8;
@@ -254,8 +259,10 @@
                 int diff_y = circular_diff(hue_bottom, current_hue);
                 int diff_t = circular_diff(current_hue, updated_ema); // Temporal difference (Ma sát động)
 
-                int current_edge = clamp_u8((diff_x + diff_y) * 2);
-                if (current_edge < 20) current_edge = 0; 
+                // [MỚI] Lớp 2: Temporal Mask (Khóa tường tĩnh)
+                // Cạnh biên không gian chỉ xuất hiện khi có chuyển động đủ mạnh (diff_t > 8)
+                int spatial_edge = diff_x + diff_y;
+                int current_edge = (diff_t > 8) ? clamp_u8((spatial_edge + diff_t) * 2) : 0;
 
                 uint8_t prev_edge = loka_mmap[dest_idx + 1]; 
                 uint8_t smooth_edge;
```

## 2. Giải Cứu "Cạm Bẫy Toán Học" (Numerical Prison) của Lực Căng

Anh đã chỉ ra một sự thật chí mạng: Việc Amip kẹt ở Tension = 251 không phải là sự tự cân bằng sinh thái, mà là một **"nhà tù số học" (Clamp-Lock)** do hàm cập nhật bị kẹt trần:
- Quá trình Phạt (Punish) đẩy Tension lên `299`.
- Hàm `citta_clamp` lập tức chặt nó xuống `255` (Nghiền nát toàn bộ động lượng đau đớn).
- Quá trình Xoa dịu (Calm) trừ đi 4 đơn vị -> Tension = `251`.
- Amip mãi mãi sống dở chết dở, không bao giờ chạm 255 ở cuối Tick, và do đó không bao giờ Nổ (Apoptosis).

**Giải pháp:** Phá bỏ các lệnh Clamp nhỏ lẻ. Mở một **Net Tension Accumulator (Biến cộng dồn)** để chứa tất cả các lực Tác động (Đau đớn và Xoa dịu) không giới hạn. Clamp chỉ được gọi DUY NHẤT một lần ở cuối chu kỳ trao đổi chất.

## RAW DIFF (Samsara Metabolism)

File: `citta/samsara_metabolism.hpp`

```diff
@@ -211,7 +211,10 @@
-      zen::genome::dna_punish_tension(self_mutilation);
-      zen::genome::dna_punish_tension(crowding_panic);
+      // [EVO-78] Net Tension Accumulator - Phá vỡ Cạm bẫy toán học (Numerical Prison)
+      int current_tension = (int)zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
+      int net_tension = current_tension + self_mutilation + crowding_panic;
 
       // ... (Tính toán feed_net_gain, calm_amount) ...
       
-      zen::genome::dna_calm_tension(calm_amount);
-      zen::genome::dna_calm_tension(thermo_calm);
+      net_tension -= (calm_amount + thermo_calm);
+      
+      // Clamp duy nhất một lần cuối chu kỳ để giải phóng động lượng sinh tồn
+      zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] = (zen::Byte)citta_clamp(net_tension);
```

> 🛑 **CHỜ LỆNH:** Sandbox V3 đã được cập nhật hoàn chỉnh với cả 2 giải pháp (Temporal Mask & Net Tension Accumulator). Xin Đạo diễn hãy đánh giá sự tàn khốc của Lò Sinh Tử mới này. Nếu mọi thứ đã sẵn sàng, hãy ra lệnh **"Merge"**!
