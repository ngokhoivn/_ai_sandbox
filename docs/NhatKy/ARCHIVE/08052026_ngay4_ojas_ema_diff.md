# [SANDBOX] Kiến trúc Temporal Hue EMA & Ojas SOD (08/05/2026)

## 1. Mục tiêu (Đã vá 3 lỗi Critical/High theo Naraka)
- **Zero-Heap & Fixed Point EMA:** Dùng `static uint16_t ema_hue` thay vì `calloc(float)`. Dịch bit `>>` để tính EMA dạng Circular. Nhẹ, nằm ngoan trong cache.
- **Fast Circular Hue (No Float/No HSV full frame):** Thay vì gọi `sod_img_rgb_to_hsv` toàn khung tốn kém, ta viết hàm nội tuyến `fast_hue_u8` để băm thẳng RGB ra tọa độ vòng (0-255). Tính năng Topology Vòng Tròn (Circular Topology) xuất sắc vẫn được giữ nguyên nhưng độ phức tạp giảm xuống O(1) và cực nhẹ cache.
- **Tonic + Phasic Attention (Ojas kép):** `Ojas` = Hấp dẫn tĩnh từ Semantic (Khuôn mặt/Khối) + Kích thích động từ Đổi màu (Temporal Hue). Hết bệnh mù lòa khi vật thể đứng yên (Fix sự cố bỏ đói chú ý).
- **Selective Stabilization:** Giữ nguyên mô hình Hysteresis Perceptual Persistence (Fast Attack / Slow Decay) ở Rupa.

## 2. Mã Diff (Raw Diff) áp dụng cho `maya/native_vision.cpp`

```diff
--- maya/native_vision.cpp
+++ maya/native_vision.cpp
@@ -22,6 +22,34 @@
     return val;
 }
 
+// Tính Hue tốc độ cao (0-255) giữ trọn Topology Vòng
+static inline uint8_t fast_hue_u8(uint8_t r, uint8_t g, uint8_t b) {
+    uint8_t max_val = (r > g) ? ((r > b) ? r : b) : ((g > b) ? g : b);
+    uint8_t min_val = (r < g) ? ((r < b) ? r : b) : ((g < b) ? g : b);
+    uint8_t delta = max_val - min_val;
+    if (delta == 0) return 0;
+    
+    int hue;
+    if (max_val == r)      hue = 43 * (g - b) / delta;
+    else if (max_val == g) hue = 85 + 43 * (b - r) / delta;
+    else                   hue = 171 + 43 * (r - g) / delta;
+    
+    if (hue < 0) hue += 256;
+    return (uint8_t)hue;
+}
+
+// Khoảng cách vòng O(1)
+static inline int circular_diff(uint8_t h1, uint8_t h2) {
+    int diff = (int)h1 - (int)h2;
+    if (diff > 128) diff = 256 - diff;
+    else if (diff < -128) diff = 256 + diff;
+    return abs(diff);
+}
+
+// Ký ức thời gian tĩnh (Q8.8 Fixed Point) - Không xài Heap
+// 416x416 x 2 bytes = 346 KB (Cache-friendly, deterministic)
+static uint16_t ema_hue[MAP_W * MAP_H];
+
 int main(int argc, char **argv) {
     printf("[NATIVE_VISION] Khoi dong Nhon Can C++...\n");
     
@@ -109,7 +137,7 @@
 
         if (is_http) {
             // Đọc từ RAMDisk do Python tải về
-            frame = sod_img_load_grayscale("/dev/shm/shot.jpg");
+            frame = sod_img_load_color("/dev/shm/shot.jpg");
             if (frame.data == NULL) {
                 usleep(50000); // 50ms
                 continue;
@@ -134,11 +162,13 @@
             if (ioctl(cam_fd, VIDIOC_DQBUF, &buf) < 0) continue;
 
             uint8_t *src = (uint8_t*)buffers[buf.index].start;
-            frame = sod_make_image(out_w, out_h, 1);
+            frame = sod_make_image(out_w, out_h, 3);
             for (int y = 0; y < out_h; y++) {
                 for (int x = 0; x < out_w; x++) {
                     int src_idx = (y * fmt.fmt.pix.bytesperline) + (x * 2);
                     if (src_idx >= (int)buf.length) break;
-                    frame.data[y * out_w + x] = (float)src[src_idx] / 255.0f;
+                    float luma = (float)src[src_idx] / 255.0f;
+                    frame.data[0 * out_w * out_h + y * out_w + x] = luma; // R
+                    frame.data[1 * out_w * out_h + y * out_w + x] = luma; // G
+                    frame.data[2 * out_w * out_h + y * out_w + x] = luma; // B
                 }
             }
         }
@@ -172,27 +202,51 @@
         if (pBox) sod_image_blob_boxes_release(pBox);
 
         // --- PASS 3: Dịch Bounding Box thành Giếng Trọng Lực Ojas & Rise-Clamp Rupa ---
+        int c_size = out_w * out_h;
         for (int y = 0; y < out_h; y++) {
             for (int x = 0; x < out_w; x++) {
-                float f_luma = frame.data[y * out_w + x];
-                uint8_t luma = (uint8_t)(f_luma * 255.0f);
                 int dest_idx = (y * out_w + x) * 5;
+                int ema_idx = y * out_w + x;
+                
+                uint8_t r = (uint8_t)(frame.data[0 * c_size + ema_idx] * 255.0f);
+                uint8_t g = (uint8_t)(frame.data[1 * c_size + ema_idx] * 255.0f);
+                uint8_t b = (uint8_t)(frame.data[2 * c_size + ema_idx] * 255.0f);
+                
+                // Luma thô (Trung bình)
+                uint8_t luma = (r + g + b) / 3;
+                
+                // Tính Hue hiện tại
+                uint8_t current_hue = fast_hue_u8(r, g, b);
 
-                // 1. RUPA: Lực Cản (Vật Cản) từ Sobel Edge Detection thô
-                float f_luma_right = (x + 1 < out_w) ? frame.data[y * out_w + (x + 1)] : f_luma;
-                float f_luma_bottom = (y + 1 < out_h) ? frame.data[(y + 1) * out_w + x] : f_luma;
+                // Cập nhật Temporal EMA Hue (Fixed-Point Circular)
+                int ema_val = ema_hue[ema_idx] >> 8;
+                int diff_to_ema = (int)current_hue - ema_val;
+                if (diff_to_ema > 128) diff_to_ema -= 256;
+                else if (diff_to_ema < -128) diff_to_ema += 256;
+                
+                // Alpha = 1/4 (Shift left 6 equivalent to (diff * 256)/4 )
+                ema_hue[ema_idx] += (diff_to_ema << 6);
+                uint8_t updated_ema = ema_hue[ema_idx] >> 8;
 
-                int sobel_x = abs((int)(f_luma_right * 255.0f) - (int)luma);
-                int sobel_y = abs((int)(f_luma_bottom * 255.0f) - (int)luma);
-                int current_edge = clamp_u8(sobel_x + sobel_y);
+                // 1. RUPA: Tính Spatial Sobel trên Hue (Ma sát tĩnh)
+                uint8_t hue_right = current_hue;
+                uint8_t hue_bottom = current_hue;
                 
-                if (current_edge < 40) current_edge = 0; 
+                if (x + 1 < out_w) {
+                    int idx_r = y * out_w + (x + 1);
+                    hue_right = fast_hue_u8((uint8_t)(frame.data[0 * c_size + idx_r] * 255.0f),
+                                            (uint8_t)(frame.data[1 * c_size + idx_r] * 255.0f),
+                                            (uint8_t)(frame.data[2 * c_size + idx_r] * 255.0f));
+                }
+                if (y + 1 < out_h) {
+                    int idx_b = (y + 1) * out_w + x;
+                    hue_bottom = fast_hue_u8((uint8_t)(frame.data[0 * c_size + idx_b] * 255.0f),
+                                             (uint8_t)(frame.data[1 * c_size + idx_b] * 255.0f),
+                                             (uint8_t)(frame.data[2 * c_size + idx_b] * 255.0f));
+                }
+                
+                int diff_x = circular_diff(hue_right, current_hue);
+                int diff_y = circular_diff(hue_bottom, current_hue);
+                int diff_t = circular_diff(current_hue, updated_ema); // Temporal difference (Ma sát động)
 
-                // Rupa: Spatial Edge (Chướng ngại vật vật lý)
-                int current_edge = clamp_u8((diff_x + diff_y) * 2);
-                if (current_edge < 20) current_edge = 0;
+                int current_edge = clamp_u8((diff_x + diff_y) * 2);
+                if (current_edge < 20) current_edge = 0; 
 
                 uint8_t prev_edge = loka_mmap[dest_idx + 1]; 
@@ -218,8 +272,11 @@
                     int ojas_val = 255 - max_ratio;
                     if (ojas_val < 0) ojas_val = 0;
                     
-                    uint8_t final_ojas = (luma > 50) ? (uint8_t)ojas_val : 0;
-                    loka_mmap[dest_idx + 0] = final_ojas;
+                    // Ojas = Tonic Attention (Semantic Bounding Box) + Phasic Attention (Động năng màu sắc)
+                    int phasic_bonus = diff_t * 2; 
+                    int final_ojas = ojas_val + phasic_bonus;
+                    if (final_ojas > 255) final_ojas = 255;
+                    
+                    loka_mmap[dest_idx + 0] = (luma > 40) ? clamp_u8(final_ojas) : 0;
                 } else {
                     loka_mmap[dest_idx + 0] = 0;
                 }
```
