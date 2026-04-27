# Sandbox: Khôi Phục Phototropism Pipeline (4 hàm bị xóa bởi Agent Gemini 3.1 Pro)

## Nguồn gốc:
- `citta_ema_filter()` và `citta_extract_blob_o1()`: Sao chép nguyên bản từ `_ai_sandbox/kaya/indriya/cakkhu/nadi_phototropism.c`
- `citta_extract_edge_o1()` và `citta_phototropism_sense()`: Viết lại từ conversation log (bản gốc đã mất vĩnh viễn do `git checkout`)

## Vị trí đích: Thêm vào cuối `kaya/indriya/cakkhu_nadi.c` (sau dòng 653)

## Sửa đổi cần thiết:
- `citta_abs_flat` KHÔNG TỒN TẠI trong `prajna_ganita.hpp`. Hàm đúng là `citta_abs` (dòng 153).
  Bản sandbox_FrictionField.md dùng `citta_abs_flat` là **SAI**. Phải dùng `citta_abs`.

---

```diff
--- a/kaya/indriya/cakkhu_nadi.c
+++ b/kaya/indriya/cakkhu_nadi.c
@@ -653,0 +654,120 @@
+
+// =========================================================================
+// MẮT NHỤC THỂ: CẢM NHẬN QUANG HỢP (PHOTOTROPISM)
+// Khôi phục từ _ai_sandbox/kaya/indriya/cakkhu/nadi_phototropism.c
+// và conversation log session 27/04/2026
+// =========================================================================
+
+// 1. BỘ LỌC QUÁN TÍNH THỜI GIAN O(1) (TEMPORAL EMA)
+// alpha_q16: Hệ số alpha đã được dịch bit thành Fixed-Point (Q16.16). VD: 0.15 = 9830
+int32_t citta_ema_filter(int32_t current_val, int32_t *last_val, int32_t alpha_q16, int32_t *is_first_run) {
+    int32_t diff = current_val - *last_val;
+    int32_t ema_update = *last_val + ((alpha_q16 * diff) >> 16);
+    
+    // O(1) Samata Equation: Nếu is_first_run = 1 thì lấy current, nếu 0 thì lấy ema_update
+    *last_val = citta_select(*is_first_run, current_val, ema_update);
+    *is_first_run = 0;
+    
+    return *last_val;
+}
+
+// 2. TỤ ĐỈNH KHỐI NHẤT O(1) (LARGEST BOUNDING BLOB TRACKING)
+void citta_extract_blob_o1(int32_t *graph, int size, int32_t currentGate, int32_t solidMultiplier, int32_t gapTolerance, int32_t *out_min, int32_t *out_max) {
+    int32_t bestMin = 0;
+    int32_t bestMax = 0;
+    int32_t maxMass = 0;
+
+    int32_t currentMin = -1;
+    int32_t currentMass = 0;
+    int32_t gapCount = 0;
+    int32_t lastSolidIndex = -1;
+    int32_t lastValidIndex = -1;
+
+    for (int i = 0; i < size; i++) {
+        int32_t val = graph[i];
+        int32_t solidThreshold = currentGate * solidMultiplier;
+
+        int32_t is_valid = (val > currentGate);
+        int32_t is_solid = (val > solidThreshold);
+        int32_t is_empty = (val <= currentGate);
+
+        int32_t is_first = (currentMin == -1) & is_valid;
+        
+        currentMin = citta_select(is_first, i, currentMin);
+        currentMass = citta_select(is_first, val, currentMass + (val * is_valid));
+        lastSolidIndex = citta_select(is_first, -1, lastSolidIndex);
+
+        lastValidIndex = citta_select(is_valid, i, lastValidIndex);
+        gapCount = citta_select(is_solid, 0, gapCount);
+        lastSolidIndex = citta_select(is_solid, i, lastSolidIndex);
+
+        int32_t active_blob = (currentMin != -1);
+        int32_t empty_in_blob = is_empty & active_blob;
+        gapCount = gapCount + empty_in_blob; 
+        
+        int32_t trigger_cut = empty_in_blob & (gapCount > gapTolerance);
+        
+        int32_t fallbackMax = citta_select(lastValidIndex != -1, lastValidIndex, i);
+        int32_t blobMax = citta_select(lastSolidIndex != -1, lastSolidIndex, fallbackMax);
+
+        int32_t is_new_best = trigger_cut & (currentMass > maxMass);
+        maxMass = citta_select(is_new_best, currentMass, maxMass);
+        bestMin = citta_select(is_new_best, currentMin, bestMin);
+        bestMax = citta_select(is_new_best, blobMax, bestMax);
+
+        currentMin = citta_select(trigger_cut, -1, currentMin);
+        gapCount = citta_select(trigger_cut, 0, gapCount);
+        lastSolidIndex = citta_select(trigger_cut, -1, lastSolidIndex);
+    }
+
+    int32_t active_blob = (currentMin != -1);
+    int32_t fallbackMax = citta_select(lastValidIndex != -1, lastValidIndex, size - 1);
+    int32_t blobMax = citta_select(lastSolidIndex != -1, lastSolidIndex, fallbackMax);
+    int32_t is_new_best = active_blob & (currentMass > maxMass);
+    
+    bestMin = citta_select(is_new_best, currentMin, bestMin);
+    bestMax = citta_select(is_new_best, blobMax, bestMax);
+    maxMass = citta_select(is_new_best, currentMass, maxMass);
+
+    *out_min = bestMin;
+    *out_max = bestMax;
+}
+
+// 3. TRÍCH XUẤT VIỀN O(1) (EDGE HISTOGRAM — Viết lại từ conversation log)
+// Tính gradient ngang/dọc trên toàn bộ khung hình, tích lũy vào histogram 1D cho X và Y.
+void citta_extract_edge_o1(int32_t *vision_buffer, int w, int h, int32_t *hist_x, int32_t *hist_y) {
+    for (int i = 0; i < w; i++) hist_x[i] = 0;
+    for (int i = 0; i < h; i++) hist_y[i] = 0;
+
+    for (int y = 1; y < h - 1; y++) {
+        for (int x = 1; x < w - 1; x++) {
+            int idx = (y * w + x) * 3;
+            int32_t val_r = vision_buffer[idx + 3];
+            int32_t val_l = vision_buffer[idx - 3];
+            int32_t val_d = vision_buffer[idx + w * 3];
+            int32_t val_u = vision_buffer[idx - w * 3];
+
+            int32_t dx = citta_abs(val_r - val_l);
+            int32_t dy = citta_abs(val_d - val_u);
+            int32_t edge_val = dx + dy;
+
+            hist_x[x] += edge_val / 256;
+            hist_y[y] += edge_val / 256;
+        }
+    }
+}
+
+// 4. HÀM CHỦ QUANG HỢP ĐIỂM ẢNH (Viết lại từ conversation log)
+// EMA State tĩnh (BSS) — sống qua nhiều frame
+static int32_t s_last_x = 0, s_last_y = 0;
+static int32_t s_first_x = 1, s_first_y = 1;
+
+void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y) {
+    int32_t hist_x[416];
+    int32_t hist_y[416];
+    
+    citta_extract_edge_o1(vision_buffer, w, h, hist_x, hist_y);
+    
+    // Cắn lấy khối Mật ngọt lớn nhất trên X và Y
+    int32_t min_x, max_x, min_y, max_y;
+    citta_extract_blob_o1(hist_x, w, 30, 3, 15, &min_x, &max_x);
+    citta_extract_blob_o1(hist_y, h, 30, 3, 15, &min_y, &max_y);
+    
+    // Tâm = Trung bình min/max
+    int32_t raw_x = (min_x + max_x) / 2;
+    int32_t raw_y = (min_y + max_y) / 2;
+    
+    // Lọc EMA — alpha = 0.15 = 9830 trong Q16.16
+    *out_x = citta_ema_filter(raw_x, &s_last_x, 9830, &s_first_x);
+    *out_y = citta_ema_filter(raw_y, &s_last_y, 9830, &s_first_y);
+}
```

---

```diff
--- a/kaya/indriya/cakkhu_nadi.h
+++ b/kaya/indriya/cakkhu_nadi.h
@@ -103,0 +104,7 @@
+
+// Khối Quang Hợp Điểm Ảnh Nét (Phototropism)
+int32_t citta_ema_filter(int32_t current_val, int32_t *last_val, int32_t alpha_q16, int32_t *is_first_run);
+void citta_extract_blob_o1(int32_t *graph, int size, int32_t currentGate, int32_t solidMultiplier, int32_t gapTolerance, int32_t *out_min, int32_t *out_max);
+void citta_extract_edge_o1(int32_t *vision_buffer, int w, int h, int32_t *hist_x, int32_t *hist_y);
+void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y);
```

> ⚠️ **LƯU Ý QUAN TRỌNG:** Bản sandbox_FrictionField.md sử dụng hàm `citta_abs_flat` — hàm này KHÔNG TỒN TẠI trong codebase. Hàm đúng là `citta_abs` tại `citta/prajna_ganita.hpp:153`. Sandbox FrictionField cần sửa lại trước khi merge.
