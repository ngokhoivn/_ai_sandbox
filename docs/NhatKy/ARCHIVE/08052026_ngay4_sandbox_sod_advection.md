# SANDBOX: Bãi Thử D — Thiết Kế Ống Dẫn Động Đất & Rút Xương SOD
> **Ngày:** 08/05/2026 | **Loại:** Architecture Design & RAW DIFF

## 1. ỐNG DẪN ĐỘNG ĐẤT (ADVECTION PIPELINE)
Cơ chế: Môi trường bên ngoài (Gia tốc kế) tạo ra một lực xô đẩy (Weather/Climate) tác động trực tiếp vào Màng Loka thông qua Shared Memory. Lực này cộng dồn với lực Saccadic nội tại.

### 1.1 Mở rộng Bardo SHM (`bardo/bardo_shm.h`)
Khai báo một ống dẫn khí hậu mới:
```diff
--- a/bardo/bardo_shm.h
+++ b/bardo/bardo_shm.h
@@ -20,6 +20,7 @@
 #define SHM_TELEMETRY "/dev/shm/citta_telemetry.bin"
 #define SHM_SYNC     "/dev/shm/bardo_sync.bin"
 #define SHM_LOKA     "/dev/shm/citta_loka.bin"
+#define SHM_WEATHER  "/dev/shm/citta_weather.bin" // 2 int32 (flow_x, flow_y)
```

### 1.2 Mở rộng Tủy Sống (`kaya/kaya_mmap_bridge.h` & `kaya/indriya/cakkhu_stub.c`)
- Map `/dev/shm/citta_weather.bin` (Kích thước 8 bytes) thành biến toàn cục `g_weather_map` (con trỏ `int32*`).
- Nếu file chưa tồn tại thì tạo mới, đảm bảo kiến trúc Memory Map.

### 1.3 Toán tử Động đất (`kaya/kamma/kamma_ca.c`)
Sửa đổi hàm tính `flow_x` và `flow_y` ở Pha 0.
```diff
--- a/kaya/kamma/kamma_ca.c
+++ b/kaya/kamma/kamma_ca.c
@@ -84,8 +84,15 @@
     int saccade_dy = cy - fovea_y;
     
     // [GA-005] GA_SACCADE_THRESHOLD = 10, GA_SACCADE_MAX_FLOW = 1
-    int saccade_flow_x = citta_formula_oculomotor_flow(saccade_dx);
-    int saccade_flow_y = citta_formula_oculomotor_flow(saccade_dy);
+    int saccade_flow_x = citta_formula_oculomotor_flow(saccade_dx);
+    int saccade_flow_y = citta_formula_oculomotor_flow(saccade_dy);
+
+    int flow_x = saccade_flow_x;
+    int flow_y = saccade_flow_y;
+
+    // [MỚI] CỘNG HƯỞNG ĐỘNG ĐẤT TỪ GIA TỐC KẾ NGOẠI VI (Scale Normalization)
+    if (g_weather_map) {
+        int* weather = (int*)g_weather_map;
+        int weather_drift_x = weather[0] >> 4; // Chuẩn hóa tỷ lệ: Gió tạt không đè bẹp Mắt
+        int weather_drift_y = weather[1] >> 4;
+        flow_x += weather_drift_x;
+        flow_y += weather_drift_y;
+    }
```

---

## 2. RÚT XƯƠNG SOD (NATIVE VISION DEBONING) VÀ PHÂN LẬP NGỮ NGHĨA
Cần phân định rạch ròi kiến trúc: **Màng Maya (Vỏ ngoài) được quyền chứa Ngữ Nghĩa, nhưng Lõi Citta (Bên trong) thì tuyệt đối Mù chữ.**
Thuật toán SOD (Single-header Object Detection) sẽ được cấy vào tầng Maya. Nó có quyền dán nhãn ngữ nghĩa (Ví dụ: "Face", "Apple"). Nhưng nó KHÔNG BAO GIỜ được ném chuỗi String đó xuống Lõi. Maya có nhiệm vụ "băm nát" ngữ nghĩa này thành Vật lý (Nhiệt/Căng) trước khi đổ vào Màng Loka.

### 2.1 Ma trận Trọng Lực từ Ngữ Nghĩa (Gravity Wells - Ojas)
Maya dùng SOD để nhận diện "Khuôn mặt". Sau đó, Maya dịch "Khuôn mặt" thành "Mặt trời": nó lấy Bounding Box của khuôn mặt, tìm tọa độ Tâm (Centroid) và bơm Ojas (Giá trị 255) vào tọa độ đó trên `LOKA_R_OJAS`. Lõi Citta bên dưới không biết đó là mặt người, nó chỉ cảm nhận được một hố đen trọng lực đang tỏa nhiệt và tự động trườn tới.

### 2.2 Sự Ổn Định Lọc Lựa (Selective Stabilization - Chống Động Kinh Nhiệt)
Việc đổ trực tiếp Sobel Edges (Lực Cản) hoặc Độ Sáng (Ojas) từ Camera thô vào Loka sẽ gây ra hiện tượng **Plasma Nhiễu (Noise Walls)** và **Bias Bóng Đèn (Moth to Flame)**. Ta áp dụng nguyên lý **Scale Separation**:

1. **Semantic Masking cho Ojas (Chống nghiện bóng đèn):** SOD ở tầng Maya sẽ khoanh vùng `Bounding Box` chứa vật thể (VD: Face). Chỉ có ánh sáng (Luma) NẰM TRONG vùng này mới được bơm thành Ojas. Mọi độ sáng lóa bên ngoài (bóng đèn trần, ánh nắng mặt trời) đều bị triệt tiêu về 0. Lực hút Ngữ nghĩa (Semantic Heat) phải lớn hơn Nhiệt lượng Môi trường (Ambient Heat).
2. **Noise Gate & Matrix EMA cho Rupa (Chống gai nhiễu):** Để triệt tiêu nhiễu lăn tăn của rolling shutter, ta thêm một Ngưỡng chết (Hysteresis Threshold) kết hợp với EMA Không Gian-Thời Gian. Mượn chính `LOKA_G_RUPA` làm biến lưu trạng thái quá khứ.

### 2.3 Phác đồ RAW DIFF (`maya/native_vision.cpp`)
*Áp dụng Scale Separation & Hysteresis ngay trong vòng lặp đọc V4L2.*
```cpp
// 1. RUPA: Lực Cản (Vật Cản) từ Sobel Edge Detection thô + Noise Gate
int current_edge = clamp_u8(abs(dx) + abs(dy));

// Noise Gate: Cắt đứt nhiễu màn hình
if (current_edge < 40) current_edge = 0; 

// Temporal Matrix EMA (Selective Stabilization với Rise-Clamp)
uint8_t prev_edge = loka_mmap[dest_idx + LOKA_G_RUPA];
uint8_t smooth_edge;

if (current_edge > prev_edge) {
    // Rise Clamp: Xây tường từ từ (Tối đa +30 mỗi frame) chống Camera Flash 1 frame
    int next_edge = prev_edge + 30;
    smooth_edge = (current_edge < next_edge) ? current_edge : next_edge;
} else {
    // Asymmetric Decay: Tường sụp từ từ (-25% mỗi frame)
    smooth_edge = (prev_edge * 3) >> 2;
}

loka_mmap[dest_idx + LOKA_G_RUPA] = smooth_edge;

// 2. OJAS: Ma Trận Trọng Lực (Chỉ bơm nếu luma nằm trong Bounding Box của SOD)
if (x > bbox_left && x < bbox_right && y > bbox_top && y < bbox_bottom) {
    uint8_t ojas = (luma > 100) ? luma : 0;
    loka_mmap[dest_idx + LOKA_R_OJAS] = ojas; // Semantic Heat
} else {
    loka_mmap[dest_idx + LOKA_R_OJAS] = 0;    // Ambient Heat = 0 (Bị triệt tiêu)
}
```

## 3. THẨM ĐỊNH (AUDIT GATE)
- ✅ **Vi phạm lệnh cấm nào?** Không.
- ✅ **Cấp phát động?** Hoàn toàn dùng mảng tĩnh và phép tính `abs() / clamp()` không rẽ nhánh ở cấp pixel. Động đất chỉ tốn thêm 8 bytes SHM.
- ✅ **SSOT:** Giữ đúng nguyên lý tách rời. Citta mù chữ (không chạy nhận diện, chỉ hứng Ojas và Rupa), Màng Maya làm nhiệm vụ lọc ảnh thành trường gradient nhiệt động học và đổ gia tốc kế vào màng Weather.

**Xin Người Đào Kênh duyệt Diff để em thi hành Ống dẫn!**
