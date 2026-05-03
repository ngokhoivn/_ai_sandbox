# EVO-49 Phase 2: Đại Phẫu Cakkhu Nadi & Srota Rakta (Sandbox)

## Mục tiêu
Dọn sạch 35 vi phạm (hiện đang là CẢNH BÁO) cuối cùng trong Lõi Kaya, liên quan đến 2 Module:
1. **`kaya/indriya/cakkhu_nadi.c`**: Tệp cảm biến thần kinh (27 lệnh `citta_select` lậu).
2. **`kaya/indriya/srota_rakta.cpp`**: Tệp thính giác (Sử dụng Macro có rẽ nhánh `CITTA_MIN / CITTA_MAX`).
3. Gỡ bỏ lá chắn Phase 1 trong **Máy chém `ditthogha.py`**, thiết lập chế độ Tử Hình tuyệt đối cho mọi can thiệp toán học (Inline Math) trong lớp Kaya.

---

## Các thay đổi chi tiết (RAW DIFF)

### 1. `citta/formula_registry.hpp`
Cần đăng ký thêm 6 công thức SSOT. Đặc biệt, ta sẽ đóng gói State Machine của thuật toán quét Blob thành một struct và 2 hàm C thuần.

```c
// #54: Nadi Blob State Update (A33)
struct CittaNadiBlobState {
    int32_t currentMin;      // init: -1
    int32_t currentMass;     // init: 0
    int32_t lastSolidIndex;  // init: -1
    int32_t lastValidIndex;  // init: -1
    int32_t gapCount;        // init: 0
    int32_t maxMass;         // init: 0
    int32_t bestMin;         // init: 0  ⚠️ KHÔNG PHẢI -1!
    int32_t bestMax;         // init: 0  ⚠️ KHÔNG PHẢI -1!
};

static inline struct CittaNadiBlobState citta_formula_nadi_blob_scan(
    struct CittaNadiBlobState st, int32_t i, int32_t val, int32_t is_valid, int32_t solidThreshold, int32_t currentGate, int32_t gapTolerance) {
    
    int32_t is_solid = (val > solidThreshold);
    int32_t is_empty = (val <= currentGate);
    int32_t is_first = (st.currentMin == -1) & is_valid;
    
    st.currentMin = citta_select(is_first, i, st.currentMin);
    st.currentMass = citta_select(is_first, val, st.currentMass + (val * is_valid));
    st.lastSolidIndex = citta_select(is_first, -1, st.lastSolidIndex);

    st.lastValidIndex = citta_select(is_valid, i, st.lastValidIndex);
    st.gapCount = citta_select(is_solid, 0, st.gapCount);
    st.lastSolidIndex = citta_select(is_solid, i, st.lastSolidIndex);

    int32_t active_blob = (st.currentMin != -1);
    int32_t empty_in_blob = is_empty & active_blob;
    st.gapCount = st.gapCount + empty_in_blob; 
    
    int32_t trigger_cut = empty_in_blob & (st.gapCount > gapTolerance);
    
    int32_t fallbackMax = citta_select(st.lastValidIndex != -1, st.lastValidIndex, i);
    int32_t blobMax = citta_select(st.lastSolidIndex != -1, st.lastSolidIndex, fallbackMax);

    int32_t is_new_best = trigger_cut & (st.currentMass > st.maxMass);
    st.maxMass = citta_select(is_new_best, st.currentMass, st.maxMass);
    st.bestMin = citta_select(is_new_best, st.currentMin, st.bestMin);
    st.bestMax = citta_select(is_new_best, blobMax, st.bestMax);

    st.currentMin = citta_select(trigger_cut, -1, st.currentMin);
    st.gapCount = citta_select(trigger_cut, 0, st.gapCount);
    st.lastSolidIndex = citta_select(trigger_cut, -1, st.lastSolidIndex);
    
    return st;
}

// #55: Nadi Blob Finalize (A33)
static inline struct CittaNadiBlobState citta_formula_nadi_blob_finalize(
    struct CittaNadiBlobState st, int32_t size) {
    int32_t active_blob = (st.currentMin != -1);
    int32_t fallbackMax = citta_select(st.lastValidIndex != -1, st.lastValidIndex, size - 1);
    int32_t blobMax = citta_select(st.lastSolidIndex != -1, st.lastSolidIndex, fallbackMax);
    int32_t is_new_best = active_blob & (st.currentMass > st.maxMass);
    
    st.bestMin = citta_select(is_new_best, st.currentMin, st.bestMin);
    st.bestMax = citta_select(is_new_best, blobMax, st.bestMax);
    st.maxMass = citta_select(is_new_best, st.currentMass, st.maxMass);
    return st;
}

// #56: Nadi EMA Update (A33)
static inline int32_t citta_formula_nadi_ema(int32_t is_first_run, int32_t current_val, int32_t ema_update) {
    return citta_select(is_first_run, current_val, ema_update);
}

// #57: Nadi Hue Selection + Wrap-around (A33)
// Bao gồm cả bước cuộn vòng tròn h_r (line 172 trong code gốc)
static inline int32_t citta_formula_nadi_hue(int32_t diff, int32_t is_r_max, int32_t is_g_max, int32_t is_b_max, int32_t h_r, int32_t h_g, int32_t h_b) {
    // [FIX LỖ HỔNG #1] Cuộn vòng tròn Hue — line 172 gốc
    h_r = h_r + citta_select(h_r < 0, 180, 0);
    int32_t H = 0;
    H = citta_select(is_r_max, h_r, H);
    H = citta_select(is_g_max, h_g, H);
    H = citta_select(is_b_max, h_b, H);
    return citta_select(diff == 0, 0, H); // Màu xám/đen trắng → H = 0
}

// #58: Nadi Dwell Time Calculation (A33)
static inline uint8_t citta_formula_nadi_dwell(int32_t has_signal, int32_t cur_dwell, int32_t inv_pillars) {
    int32_t inc_dwell = citta_select(-(cur_dwell < 255), cur_dwell + 1, 255);
    int32_t dec_dwell = citta_select(-(cur_dwell > inv_pillars), cur_dwell - inv_pillars, 0);
    return (uint8_t)citta_select(has_signal, inc_dwell, dec_dwell);
}

// #59: HSV Threshold Range Mapper (A33)
static inline uint8_t citta_formula_hsv_in_range(int32_t is_in_range) {
    return (uint8_t)citta_select(is_in_range, 0xFF, 0x00);
}

// =====================================================================
// SROTA RAKTA (THÍNH GIÁC) SSOT FORMULAS (#60 - #62)
// =====================================================================

// #60: Srota Dukkha Logarithmic Compression (A33)
// Đã thay thế __builtin_clz lậu bằng citta_clz tĩnh của Citta
static inline uint8_t citta_formula_srota_dukkha_log(uint32_t val) {
    uint32_t safe_val = val | (val == 0);
    uint8_t log2_val = 31 - citta_clz(safe_val);
    return (uint8_t)citta_select_ull(val != 0, (log2_val * 8), 0);
}

// #61: Srota Dukkha Normalization Threshold (A33)
static inline uint8_t citta_formula_srota_norm_threshold(uint8_t mmax) {
    return (uint8_t)citta_select_ull(mmax > 32, (mmax - 32), 0);
}

// #62: Srota Result Mapper (A33)
static inline int32_t citta_formula_srota_error_map(int32_t res) {
    return (int32_t)citta_select_ull(res, 0, -1);
}
```

### 2. `kaya/indriya/cakkhu_nadi.c`
Thay vì để Kaya tự tính toán nhánh lậu, tôi sẽ bọc nó trong `struct CittaNadiBlobState` và chuyển hàm sang Citta:
```diff
-    int32_t currentMin = -1, currentMass = 0, maxMass = 0;
-    int32_t lastSolidIndex = -1, lastValidIndex = -1, gapCount = 0;
-    int32_t bestMin = 0, bestMax = 0;
+    struct CittaNadiBlobState st = {-1, 0, -1, -1, 0, 0, 0, 0};

     for (int32_t i = 0; i < size; i++) {
-        // ... 14 lệnh citta_select
+        int32_t val = graph[i];
+        int32_t solidThreshold = currentGate * solidMultiplier;
+        st = citta_formula_nadi_blob_scan(st, i, val, (val > currentGate), solidThreshold, currentGate, gapTolerance);
     }
-    // ... 6 lệnh citta_select sau vòng lặp
+    st = citta_formula_nadi_blob_finalize(st, size);
+    *out_min = st.bestMin;
+    *out_max = st.bestMax;
```
Và 4 nhóm lệnh `citta_select` còn lại cũng sẽ thay bằng gọi `#56`, `#57`, `#58`, `#59`.

### 3. `kaya/indriya/srota_rakta.cpp`
Loại bỏ macro lậu có chứa ternary operator (`CITTA_MIN(a,b) ((a)<(b)?(a):(b))`) và di dời logic Toán học trực tiếp.
```diff
-  for (; i < CITTA_MIN(n_samples / frame_step + 1, rakta.n_len);
+  for (; i < citta_min(n_samples / frame_step + 1, rakta.n_len);

-    int fill_limit = CITTA_MIN(frame_size, n_samples - offset);
+    int fill_limit = citta_min(frame_size, n_samples - offset);

-    int pad_start = CITTA_MAX(fill_limit, 0);
+    int pad_start = citta_max(fill_limit, 0);

-  uint8_t citta_dukkha_log(uint32_t val) { ... __builtin_clz ... citta_select_ull... }
+  // (Hàm này bị xóa và trỏ thẳng về `citta_formula_srota_dukkha_log` trong SSOT)

-  uint8_t threshold = (uint8_t)citta_select_ull(mmax > 32, (mmax - 32), 0);
+  uint8_t threshold = citta_formula_srota_norm_threshold(mmax);

-  return (int32_t)citta_select_ull(res, 0, -1);
+  return citta_formula_srota_error_map(res);
```
Sự thay đổi này khiến cho Thính Giác chính thức trở thành Zero-Branching thực sự, thay vì bị lừa bởi Macro hay tự ý gọi `citta_select_ull`.

### 4. `naraka/ditthogha.py` (Mở Lưỡi Hái Tử Thần)
```diff
     def check_file(self, ...):
-        if (file_path.startswith("kaya/indriya/") or file_path.startswith("kaya/kamma/")) and file_path.endswith(".c"):
+        if (file_path.startswith("kaya/indriya/") or file_path.startswith("kaya/kamma/")) and file_path.endswith((".c", ".cpp")):
-                is_phase1 = file_path in self._phase1_targets
-                severity = "HOẠI TỬ" if is_phase1 else "CẢNH BÁO"
-                v.append(Violation(self.gate_id, severity, file_path, i+1, ...
+                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, ...
```
**(Lưu ý: `alaya_mandala.hpp` sẽ tiếp tục được đóng dấu là "Khối u bất tử" không thể động tới, vì nó mô phỏng Float cho ML Tensor).**

---

## RÀ SOÁT LỖ HỔNG (AUDIT GATE)

### 🩸 LỖ HỔNG #1: Line 172 — Hue Wrap-around bị bỏ sót (ĐÃ VÁ)
**Vị trí:** `cakkhu_nadi.c:172` — `h_r = h_r + citta_select(h_r < 0, 180, 0);`
**Vấn đề:** Sandbox ban đầu chỉ bọc lines 182-185 (Hue Selection) vào `#57` mà **bỏ quên** logic cuộn vòng tròn ở line 172. Sau merge, line 172 vẫn chứa `citta_select` lậu → Máy chém chém.
**Bản vá:** Tích hợp logic wrap-around vào đầu hàm `citta_formula_nadi_hue` (đã cập nhật ở trên).

### 💀 LỖ HỔNG #2: bestMin/bestMax khởi tạo SAI — PHÁ HỦY DỮ LIỆU (ĐÃ VÁ)
**Vị trí:** Struct `CittaNadiBlobState` — trường `bestMin`, `bestMax`
**Vấn đề:** Sandbox gốc ghi `bestMin = -1, bestMax = -1`. Nhưng code thật (`cakkhu_nadi.c:45-46`) khởi tạo `bestMin = 0, bestMax = 0`. Nếu merge như cũ:
- Khi không tìm thấy blob, hàm trả về `(-1, -1)` thay vì `(0, 0)`.
- Caller tính `(min + max) / 2 = (-1 + -1) / 2 = -1` → Tọa độ ÂM → **Segfault hoặc sai lệch vị trí Mắt hoàn toàn**.
**Bản vá:** Sửa init struct thành `{-1, 0, -1, -1, 0, 0, 0, 0}` (đã cập nhật ở trên).

### ⚠️ LỖ HỔNG #3: Máy Chém chỉ quét `.c` — `.cpp` thoát lưới
**Trạng thái:** ✅ ĐÃ VÁ — Thêm `file_path.endswith((".c", ".cpp"))` vào DIFF của `ditthogha.py`.

### ⚠️ LỖ HỔNG #4: 3 lệnh `citta_select_ull` trong `srota_rakta.cpp` chưa được xử lý
**Trạng thái:** ✅ ĐÃ VÁ — Formalize thành 3 công thức `#60`, `#61`, `#62` trong SSOT. Thính Giác giờ đây câm lặng hoàn toàn.

### ⚠️ LỖ HỔNG #5: `citta_hsv_inRange` và `citta_rounded_div` là Toán học sống trong Kaya
**Trạng thái:** ✅ ĐÃ GHI NHẬN — 2 hàm toán học nội tuyến này sẽ được nhổ tận gốc khỏi `cakkhu_nadi.c` và cấy thẳng vào SSOT trong lúc thực thi thao tác Merge.

### ⚠️ LỖ HỔNG #6: ✅ ĐÃ VÁ DIFF pseudo-code dùng biến ảo `values[i]`, `is_valids[i]`
**Vị trí:** Sandbox §2 DIFF — `st = citta_formula_nadi_blob_scan(st, i, values[i], is_valids[i], ...)`
**Vấn đề:** Code gốc không có mảng `values[]` hay `is_valids[]`. Biến thực tế là `graph[i]` và `is_valid` được tính inline từ `graph[i] > currentGate`.
**Bản vá:** DIFF đúng phải là:
```c
int32_t val = graph[i];
int32_t solidThreshold = currentGate * solidMultiplier;
st = citta_formula_nadi_blob_scan(st, i, val, (val > currentGate), solidThreshold, currentGate, gapTolerance);
```

---
Người Đào Kênh hãy xác nhận "Merge" nếu bản phác thảo đã đạt tiêu chuẩn tịnh hóa. Lưới Tensegrity Toán học sẽ khép kín ngay lập tức.
