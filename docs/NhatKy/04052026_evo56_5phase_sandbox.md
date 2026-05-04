# KHÔNG GIAN THỞ (SANDBOX) — LỘT XÁC KHỨU GIÁC NGŨ PHA (5-Phase Pheromone)

> **Mục tiêu:** Xóa bỏ màng lọc nhị phân (2 Pha) của Mùi. Nâng cấp byte Pheromone lên chuẩn Ngũ Pha (5-Phase) để đồng bộ hoàn toàn với 5 vòng đời Sinh khối (EVO-56), tạo ra Hệ Thứ Bậc Phi Rẽ Nhánh (Zero-branching Hierarchy).

## 1. RAW DIFF: Tôn Giáo Lõi (`samsara_matrix.json`)
Xóa bỏ `SCENT_DEATH_MASK` và 127. Bơm vào 5 hằng số Pha đã dịch bit sẵn. Mọi thứ tự động sinh ra C++ và C headers qua `mandala_weaver.py`.

```json
         "DEATH_APOPTOSIS_MAX": 255,
-        "SCENT_DEATH_MASK": 128,
-        "SCENT_INTEN_MASK": 127,
+        "SCENT_PHASE_MASK": 224,
+        "SCENT_INTEN_MASK": 31,
+        "PHASE_NECRO_MASK": 128,
+        "PHASE_PANIC_MASK": 96,
+        "PHASE_TRAIL_MASK": 64,
+        "PHASE_GENESIS_MASK": 32,
         "T6_PENALTY": 1000,
```

## 2. RAW DIFF: Lõi Đại Số (`citta/formula_registry.hpp`)
Đổi tên tham số `death_mask` thành `phase_mask` cho chuẩn nghĩa. Đổi biến `polarity` thành `phase` trong cơ chế phân hủy mùi. (Và Cập nhật Scent Thrust của EVO-55 P2).

```diff
-// 14. PB-7: Venous Trail Pheromone (Bài tiết Tĩnh Mạch)
-static inline int32_t citta_formula_venous_trail(int32_t reserve,
-                                                        int32_t venous_shift,
-                                                        int32_t inten_mask) {
-  return (reserve >> venous_shift) & inten_mask;
-}
+// 14. PB-7: Venous Trail Pheromone (Pha 2 - Mùi Trụ)
+static inline int32_t citta_formula_venous_trail(int32_t reserve, int32_t venous_shift,
+                                                 int32_t phase_mask, int32_t inten_mask) {
+  int32_t intensity = (reserve >> venous_shift) & inten_mask;
+  int32_t is_leaking = -(intensity > 0);
+  return (phase_mask | intensity) & is_leaking;
+}

-// 15. PB-8: Death Excretion
-static inline int32_t citta_formula_death_excretion(int32_t scar, int32_t shift,
-                                                    int32_t death_mask, int32_t inten_mask) {
-  int intensity = (scar >> shift) & inten_mask; 
-  return death_mask | intensity;                
-}
+// 15. PB-8: Death Excretion (Pha 4 - Mùi Tử)
+static inline int32_t citta_formula_death_excretion(int32_t scar, int32_t shift,
+                                                    int32_t phase_mask, int32_t inten_mask) {
+  int intensity = (scar >> shift) & inten_mask; 
+  int32_t is_leaking = -(intensity > 0);
+  return (phase_mask | intensity) & is_leaking;                
+}

-// 16. PB-8: Pheromone Decay 
-static inline int32_t citta_formula_pheromone_decay(int32_t current_scent, int32_t decay_rate,
-                                                    int32_t inten_mask, int32_t death_mask) {
-  int intensity = current_scent & inten_mask;
-  int polarity = current_scent & death_mask;
-  int decayed = intensity - decay_rate;
-  int alive = -(decayed > 0);
-  return (polarity | (decayed & inten_mask)) & alive;
-}
+// 16. PB-8: Pheromone Decay
+// Phân hủy cường độ nhưng giữ nguyên Pha gốc.
+static inline int32_t citta_formula_pheromone_decay(int32_t current_scent, int32_t decay_rate,
+                                                    int32_t inten_mask, int32_t phase_mask) {
+  int intensity = current_scent & inten_mask;
+  int phase = current_scent & phase_mask;
+  int decayed = intensity - decay_rate;
+  int alive = -(decayed > 0);
+  return (phase | (decayed & inten_mask)) & alive;
+}

+// Sửa Capillary Leak (Pha 3 - Mùi Dị)
-static inline int32_t citta_formula_capillary_leak(int32_t tension, int32_t shift, int32_t death_mask, int32_t inten_mask) {
-    int32_t capillary_leak_scent = citta_half_sin(tension, 510, shift) & inten_mask;
-    int32_t is_leaking = -(capillary_leak_scent > 0);
-    return (death_mask | capillary_leak_scent) & is_leaking;
-}
+static inline int32_t citta_formula_capillary_leak(int32_t tension, int32_t shift, int32_t phase_mask, int32_t inten_mask) {
+    int32_t capillary_leak_scent = citta_half_sin(tension, 510, shift) & inten_mask;
+    int32_t is_leaking = -(capillary_leak_scent > 0);
+    return (phase_mask | capillary_leak_scent) & is_leaking;
+}

+// Nâng cấp Bipolar Scent (Triệt tiêu hoàn toàn Threshold - Toán học Gradient Cực tính)
+// Trích xuất Phase [0..4]. Công thức Véctơ: gradient = 5 - (phase * 2)
+// Pha 1 (32) -> phase=1 -> gradient = +3 (Thúc đẩy đẻ mạnh)
+// Pha 2 (64) -> phase=2 -> gradient = +1 (Thúc đẩy đẻ nhẹ)
+// Pha 3 (96) -> phase=3 -> gradient = -1 (Ức chế đẻ nhẹ - sợ hãi)
+// Pha 4 (128)-> phase=4 -> gradient = -3 (Ức chế đẻ mạnh - xác chết)
+-static inline int32_t citta_formula_bipolar_scent(int32_t raw_scent, int32_t death_mask, int32_t inten_mask) {
+-  int is_death = -((raw_scent & death_mask) != 0);
+-  int intensity = raw_scent & inten_mask;
+-  return citta_select(is_death, -intensity, intensity);
+-}
++static inline int32_t citta_formula_bipolar_scent(int32_t raw_scent, int32_t phase_mask, int32_t inten_mask) {
++  int32_t phase_idx = (raw_scent & phase_mask) >> 5; // Trích xuất [0..4]
++  int32_t gradient = 5 - (phase_idx << 1);
++  int32_t intensity = raw_scent & inten_mask; // [0..31]
++  int32_t net_scent = intensity * gradient;   // [-93 .. +93]
++  int32_t is_not_void = -(phase_idx > 0);
++  return net_scent & is_not_void;
++}
+
+// Sửa Scent Thrust (EVO-55 P2 Khóa Lỗ Hổng)
-static inline int citta_formula_scent_thrust(int phero_val, int shift) {
-    return phero_val >> shift;
-}
+static inline int32_t citta_formula_scent_thrust(int32_t phero_val, int32_t inten_mask, int32_t shift) {
+    // Cường độ [0..31]
+    int32_t intensity = phero_val & inten_mask; 
+    // Kéo giãn 31 -> 248 (gần 255)
+    int32_t scaled_intensity = intensity << 3; 
+    int32_t thrust = citta_formula_hridaya_static(scaled_intensity, 255, shift);
+    // Chặn Base Floor khi intensity = 0
+    int32_t is_smelling = -(intensity > 0);
+    return thrust & is_smelling;
+}
```

## 3. RAW DIFF: Trạm Điều Phối Vòng Lặp (`citta/samsara_metabolism.hpp`)
Dọn dẹp lệnh rẽ nhánh ẩn `citta_select`, thay thế các biến truyền vào.

```diff
-        int venous_trail = citta_formula_venous_trail(
-            cur_res, zen::matrix::physiology::VENOUS_TRAIL_SHIFT,
-            zen::matrix::physiology::SCENT_INTEN_MASK);
+        int venous_trail = citta_formula_venous_trail(
+            cur_res, zen::matrix::physiology::VENOUS_TRAIL_SHIFT,
+            zen::matrix::physiology::PHASE_TRAIL_MASK,
+            zen::matrix::physiology::SCENT_INTEN_MASK);

-        int capillary_leak = citta_formula_capillary_leak(
-            cur_tension, zen::matrix::physiology::CAPILLARY_PERMEABILITY_SHIFT,
-            zen::matrix::physiology::SCENT_DEATH_MASK,
-            zen::matrix::physiology::SCENT_INTEN_MASK);
+        int capillary_leak = citta_formula_capillary_leak(
+            cur_tension, zen::matrix::physiology::CAPILLARY_PERMEABILITY_SHIFT,
+            zen::matrix::physiology::PHASE_PANIC_MASK,
+            zen::matrix::physiology::SCENT_INTEN_MASK);

-        // Mix: Máu hoảng loạn (capillary_leak) ghi đè mùi thức ăn (venous_trail)
-        int mixed_scent = citta_select(capillary_leak > 0, capillary_leak, venous_trail);
+        // Mix tự động: Toán học tự phân xử (Máu hoảng loạn > Mùi thức ăn)
+        int mixed_scent = citta_max(capillary_leak, venous_trail);
```
*(Ghi chú: Lệnh truyền tham số ở `samsara_birth.hpp` và `samsara_apoptosis.hpp` cũng sẽ được cập nhật đồng bộ để dùng `PHASE_GENESIS_MASK` và `PHASE_NECRO_MASK`).*

## 4. RAW DIFF: Giác Quan Mù Lòa (`kaya/indriya/cakkhu_nav.c`)
Cập nhật Cakkhu theo hàm Scent Thrust mới:

```diff
-  int f_scent = citta_formula_scent_thrust(phero_val, PHERO_FORCE_SHIFT);
+  int f_scent = citta_formula_scent_thrust(phero_val, SCENT_INTEN_MASK, PHERO_FORCE_SHIFT);
```

---

## 5. MỔ XẺ LỖ HỔNG 3: Chu Kỳ Động Dục Của Cả Nam Và Nữ (Đang thảo luận)
*(Đã gỡ bỏ bản vá Binary Sex Mask cũ theo chỉ thị của Người Đào Kênh)*

Anh chỉ ra một điểm huyệt cực kỳ chí mạng: Con Đực (Nam) không chỉ có "bật/tắt" tìm bạn tình. Vòng đời Sinh Dục thực tế của Nam cũng có chu kỳ (Tìm bạn tình -> Ghép đôi -> Bỏ bạn tình/Nghỉ ngơi -> Tiếp tục tìm kiếm). 

Nếu ta chia cả Nam và Nữ vào chung cấu trúc Ngũ Pha Sinh Dục trên bản đồ `courtship_map`:
1. Làm thế nào để Nam (Pha Tìm Kiếm) đánh hơi và ưu tiên tìm đến Nữ (Pha Động Dục), mà không bị xua đuổi bởi Nữ (Pha Mang Thai)? 
2. Làm thế nào để phân biệt giữa "Nam Pha X" và "Nữ Pha X" nếu cùng xịt chung lên một byte? 
3. Có nên quy định 2 pha dành cho Nam (VD: 32 và 64) và 3 pha dành cho Nữ (96, 128, 160) không? Hay ta dùng 1 bit của Cường độ để làm cờ phân biệt Giới tính?

**Yêu cầu Người Đào Kênh ra lệnh:** Anh muốn em thiết kế bảng Ánh Xạ 5 Pha Sinh Dục (Sex Phases) này như thế nào để ăn khớp nhất với hành vi ghép đôi của Bầy đàn ạ?
