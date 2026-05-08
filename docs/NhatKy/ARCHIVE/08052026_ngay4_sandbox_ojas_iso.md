# Sandbox V5: Giải Phóng Sức Chứa Môi Trường & Màng Lọc Cảm Biến ISO

**File mục tiêu:** `maya/native_vision.cpp`

## 1. Bản Kế Hoạch Phẫu Thuật
- **Mất quá nhanh do Amnesia của EMA:** Giảm hệ số Alpha từ $1/4$ xuống $1/16$ bằng cách đổi `shift << 6` thành `shift << 4`. Bóng của người sẽ tồn tại lâu hơn rất nhiều sau mỗi cử động, tạo hiệu ứng lưu ảnh võng mạc.
- **Kẹt quần thể do Parabola dốc quá chậm:** Với `shift = 4`, `diff_t` phải đạt 24 mới lên đỉnh. Thay bằng `shift = 2`, `diff_t` chỉ cần đạt 12 là bung 100% Ojas.
- **Thêm khối Digital ISO/Gain (x3):** Khuếch đại cường độ Ojas sau màng lọc Parabola. Tín hiệu hợp lệ sẽ sáng rực lên gấp 3 lần, tín hiệu rác (0) vẫn là 0.

## 2. RAW DIFF
Đây là khối mã C++ sẽ được thay đổi trong `maya/native_vision.cpp`. Xin Đạo diễn duyệt Diff trước khi áp dụng vật lý.

```diff
--- maya/native_vision.cpp
+++ maya/native_vision.cpp
@@ -236,7 +236,7 @@
                 if (diff_to_ema > 128) diff_to_ema -= 256;
                 else if (diff_to_ema < -128) diff_to_ema += 256;
                 
-                // Alpha = 1/4 (Shift left 6 equivalent to (diff * 256)/4 )
-                ema_hue[ema_idx] += (diff_to_ema << 6);
+                // Alpha = 1/16 (Lưu ảnh võng mạc dài hơn 4 lần)
+                ema_hue[ema_idx] += (diff_to_ema << 4);
                 uint8_t updated_ema = ema_hue[ema_idx] >> 8;
 
@@ -274,8 +274,8 @@
                 // Đạo hàm của Parabola tại x=0 là cực đại. Cần dời đồ thị sang phải.
                 // Nếu sat < 15 hoặc diff_t < 8 -> Input vào Parabola < 0 -> Bị giết chết tại chốt (x < 0).
-                int sat_weight = maya_parabola_cap(sat - 15, 255, 4);
-                int temp_weight = maya_parabola_cap(diff_t - 8, 255, 4);
+                int sat_weight = maya_parabola_cap(sat - 15, 255, 2);
+                int temp_weight = maya_parabola_cap(diff_t - 8, 255, 2);
                 
                 // Cạnh biên gộp tĩnh & động
                 int raw_edge = (diff_x + diff_y + diff_t) * 2;
                 
                 // Mờ ban đầu -> Sáng giữ lâu -> Đột tử chết
                 int filtered_edge = (raw_edge * sat_weight) >> 8;
                 filtered_edge = (filtered_edge * temp_weight) >> 8;
+
+                // [MỚI] V5: ISO / Digital Gain (Khuếch đại tín hiệu sau màng lọc)
+                int iso_gain = 3;
+                filtered_edge = filtered_edge * iso_gain;
                 
                 int current_edge = clamp_u8(filtered_edge);
```

**[CHỜ LỆNH MERGE TỪ ĐẠO DIỄN]**
Sau khi anh ra lệnh `merge`, em sẽ cắt đoạn diff này áp dụng thẳng vào `maya/native_vision.cpp` và chạy `AGNI.sh`.
