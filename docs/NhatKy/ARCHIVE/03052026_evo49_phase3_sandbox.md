# PHIÊN KIỂM TOÁN VÀ DỌN DẸP FORMULA REGISTRY (EVO-49 PHASE 3)

> **Mục tiêu:** Nhổ bỏ các nguyên thủy toán học (Mathematical Primitives) đang trú ngụ sai chỗ trong `formula_registry.hpp` và trả chúng về đúng nơi thuộc về là `prajna_ganita.hpp`. Đồng thời, tiêu diệt các đoạn code tự "reinvent the wheel" (phát minh lại bánh xe) bên trong Registry bằng cách tái sử dụng các hàm chuẩn `citta_min`, `citta_max`, `citta_abs`, `citta_clamp`.

## 1. Dời Mathematical Primitive `citta_rounded_div` về Ganita
Hàm chia làm tròn (`#63`) là một toán tử nguyên thủy, không mang logic sinh tồn (Domain Logic). Việc nó nằm trong `formula_registry.hpp` làm ô nhiễm ý nghĩa của Registry (nơi lẽ ra chỉ chứa phương trình vật lý như Lực hút, Kháng cự, Đứt gãy).

**[NEW] Thêm vào `citta/prajna_ganita.hpp` (dưới hàm `citta_q16_div`):**
```cpp
// Phép chia số nguyên có làm tròn (Branchless Rounded Division O(1))
// Giải quyết sai số cắt cụt tự nhiên của C/C++
static inline int32_t citta_rounded_div(int32_t numerator, int32_t denominator) {
    int32_t safe_d = citta_void_padding_i32(denominator);
    int32_t half_d = safe_d >> 1;
    int32_t sign_mask = numerator >> 31; // [BYPASS_MAGIC]
    int32_t rounded_num = numerator + ((half_d ^ sign_mask) - sign_mask);
    return rounded_num / safe_d;
}
```

**[MODIFY] Tại `citta/formula_registry.hpp`:**
- Xóa bỏ `#63: Branchless Rounded Division`.
- Cập nhật `#64 citta_formula_hsv_inRange_selector` để gọi `citta_rounded_div` thay vì `citta_formula_rounded_div`.

## 2. Tiêu diệt ảo giác lặp code `citta_abs`
Hai phương trình đang tự triển khai lại logic lấy trị tuyệt đối O(1) bằng `citta_select`, thay vì dùng `citta_abs` đã được cung cấp sẵn bởi Ganita:

**[MODIFY] Sửa `#4 citta_formula_movement_cost`:**
> ⚠️ **DEAD CODE**: Không có caller nào trong toàn bộ codebase gọi hàm này. Tuy nhiên, vẫn sửa để giữ tính nhất quán nếu nó được kích hoạt lại trong tương lai.
```diff
-  int abs_d = citta_select(deriv > 0, deriv, -deriv);
+  int abs_d = citta_abs(deriv);
```

**[MODIFY] Sửa `#67 citta_formula_srota_abs_diff`:**
Vẫn giữ lại công thức (vì Kaya cần giao tiếp qua giao thức SSOT thay vì gọi nguyên thủy toán học trần trụi cho các lực tác động), nhưng implementation phải tinh khiết:
```diff
-    return (int32_t)citta_select_ull(diff > 0, diff, -diff);
+    return citta_abs(diff);
```

## 3. Chuyển đổi `citta_select` lạm dụng thành `citta_clamp` / `citta_min` / `citta_max`
Hàm `citta_select` chỉ nên được dùng để rẽ nhánh Boolean. Khi xử lý giới hạn biên của một biến số học, phải dùng các nguyên thủy Clamp để tăng tính tường minh (Readability) mà vẫn đảm bảo O(1) Zero-Branching.

**[MODIFY] Sửa `#49 citta_formula_coord_clamp`:**
```diff
-    int v1 = citta_select(val < 0, 0, val);
-    return citta_select(v1 >= max_val, max_val - 1, v1);
+    return citta_clamp(val, 0, max_val - 1);
```

**[MODIFY] Sửa `#18.5 citta_formula_scent_birth_threshold`:**
```diff
-    threshold = citta_select(threshold < min_threshold, min_threshold, threshold);
-    threshold = citta_select(threshold > max_threshold, max_threshold, threshold);
-    return threshold;
+    return citta_clamp(threshold, min_threshold, max_threshold);
```

**[MODIFY] Sửa `#58 citta_formula_nadi_dwell`:**
```diff
-    int32_t inc_dwell = citta_select(-(cur_dwell < 255), cur_dwell + 1, 255); // [BYPASS_MAGIC]
-    int32_t dec_dwell = citta_select(-(cur_dwell > inv_pillars), cur_dwell - inv_pillars, 0);
+    int32_t inc_dwell = citta_min(cur_dwell + 1, 255); // [BYPASS_MAGIC]
+    int32_t dec_dwell = citta_max(cur_dwell - inv_pillars, 0);
```

---
**Quyết định:** Người Đào Kênh hãy xem xét bản Sandbox này. Nếu chấp thuận, tôi sẽ tiến hành chọc dao mổ để dọn dẹp và tịnh hóa tầng Toán Học của hệ thống (Phase 3). Lưới Tensegrity sẽ chặt chẽ và không còn bất cứ sự thừa thãi nào.
