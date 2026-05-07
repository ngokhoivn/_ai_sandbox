# SANDBOX: Phase 3 G6 - Hô Hấp Kỵ Khí (O2 Density Limit)
> **Ngày:** 07/05/2026
> **Mục tiêu:** Implement G6 từ bảng kiểm toán EVO-66. Vùng chen chúc O2 cạn → Kiến hô hấp kỵ khí: Đốt năng lượng M × 2 và thải ra Độc (Phe_B) thay vì Mùi cơ bản.

## 1. Mổ Xẻ Cơ Chế (Dissection)

### 1.1. Lỗ Hổng Hiện Tại
1. **Chưa có giới hạn Oxy (O2 Limit):** Tụ tập bao nhiêu kiến cũng chỉ bị phạt hoảng loạn (Tension) hoặc sẹo (Scar). Năng lượng tiêu hao (M) không tăng.
2. **Thiếu cơ chế tiết Độc (Phe_B):** Cơ bắp `kaya_kamma_set_scent` hiện tại CHỈ ghi vào kênh `MEMBRANE_G_HURT` (Phe_G). Kênh `MEMBRANE_B_PHERO` (Phe_B) đang bị bỏ trống hoặc chỉ dùng để vẽ Queen.
3. **Mất liên kết Hô hấp kỵ khí → Acid:** Khi thiếu O2, vi khuẩn hô hấp kỵ khí sẽ sinh ra Acid Lactic (Toxin). Trong Citta, điều này phải làm tăng Phe_B trên môi trường.

### 1.2. Giải Pháp Branchless
- Thêm `ANAEROBIC_DENSITY_LIMIT = 4` vào `samsara_matrix.json`.
- Định nghĩa `anaerobic_mask = -(t6_density > ANAEROBIC_DENSITY_LIMIT)` trong `samsara_metabolism.hpp`.
- Nếu `anaerobic_mask == 0xFFFFFFFF`:
  - `effective_starve` nhân đôi: `effective_starve += (effective_starve & anaerobic_mask)`
  - Rỉ máu mao mạch (`capillary_leak`) xả thẳng thành Toxin (Phe_B): Tạo hàm `kaya_kamma_set_toxin` để cộng gộp Độc vào môi trường.

---

## 2. Bằng Chứng Hộc Máu (Naraka Log)

```bash
$ python3 naraka/audit_g6_o2_limit.py

[NARAKA-ERROR] 🔴 PHÁT HIỆN LỖ HỔNG SINH THÁI (ECOLOGICAL LEAK)
Bằng chứng vật lý:
1. Thiếu hàm kaya_kamma_set_toxin trong kamma_phero.c
2. Thiếu ANAEROBIC_DENSITY_LIMIT trong samsara_matrix.json
3. Kiến tụ tập đông đúc không hề bị phạt ngạt thở (M *= 2) trong samsara_metabolism.hpp.
Vi phạm EVO-66 §3.1 (Hô Hấp Kỵ Khí).
Trạng thái: THẤT BẠI (EXIT CODE 1)
```

---

## 3. RAW DIFF Đề Xuất

### DIFF 1: `samsara_matrix.json`
```diff
--- a/samsara_matrix.json
+++ b/samsara_matrix.json
@@ -156,6 +156,7 @@
     "VELOCITY_WIND_SHIFT": 2,
     "KINETIC_METABOLIC_SHIFT": 2,
     "CRASH_DAMAGE_SHIFT": 2,
     "KINETIC_FRICTION_SHIFT": 1,
+    "ANAEROBIC_DENSITY_LIMIT": 4,
     "CELL_RADIUS_DEFAULT": 8,
```

### DIFF 2: `kaya/kamma/kamma_phero.c`
Thêm hàm cơ bắp xả Độc (Phe_B).
```diff
--- a/kaya/kamma/kamma_phero.c
+++ b/kaya/kamma/kamma_phero.c
@@ -25,2 +25,14 @@
 }
 
+// [EVO-66 §3.1] Hô Hấp Kỵ Khí sinh Acid Lactic (Toxin/Phe_B)
+void kaya_kamma_set_toxin(int cell_idx, unsigned char val) {
+    unsigned short cx, cy;
+    kaya_alaya_get_coords(cell_idx, &cx, &cy);
+    int map_idx = cy * CAKKHU_W + cx;
+    long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
+    static zen_u8 dummy[4] = {0};
+    zen_u8 *ptr_mem = (zen_u8 *)(((long)(g_membrane_map + map_idx * 4) & valid_mem) | ((long)dummy & ~valid_mem));
+    
+    // Cộng dồn Acid vào Kênh B (Độc)
+    int cur = ptr_mem[MEMBRANE_B_PHERO];
+    int nxt = cur + val;
+    ptr_mem[MEMBRANE_B_PHERO] = (zen_u8)citta_formula_cascade_select(-(nxt > 255), 255, nxt);
+}
```

### DIFF 3: `citta/antara_setu.h`
Cầu nối C/C++.
```diff
--- a/citta/antara_setu.h
+++ b/citta/antara_setu.h
@@ -211,2 +211,3 @@
 void kaya_kamma_set_scent(int cell_idx, unsigned char val);
+void kaya_kamma_set_toxin(int cell_idx, unsigned char val);
```

### DIFF 4: `citta/samsara_metabolism.hpp`
Cài đặt `anaerobic_mask` vào lõi Samsara.
```diff
--- a/citta/samsara_metabolism.hpp
+++ b/citta/samsara_metabolism.hpp
@@ -321,6 +321,11 @@
       effective_starve =
           citta_select(effective_starve > 0, effective_starve, 1);
           
+      // [EVO-66 §3.1] Hô Hấp Kỵ Khí (Anaerobic Respiration)
+      // Nếu mật độ t6_density > D_LIMIT → Thiếu O2, M *= 2
+      int anaerobic_mask = -(t6_density > (int)zen::matrix::physiology::ANAEROBIC_DENSITY_LIMIT);
+      effective_starve = effective_starve + (effective_starve & anaerobic_mask);
+
       // [EVO-66 §Nhóm 2] Ngủ Đông (Emergent Sporulation)
@@ -512,6 +517,10 @@
       
       // Lưu lại để xịt sau khi tính Gió Động Năng
       pending_scent_emission = final_scent;
+
+      // [EVO-66 §3.1] Hô Hấp Kỵ Khí xả Acid Lactic (Phe_B)
+      int toxin_emission = capillary_leak & anaerobic_mask;
+      kaya_kamma_set_toxin(i, (unsigned char)toxin_emission);
     }
```

> Thưa Người Đào Kênh, bản mổ xẻ trên đã trình bày rõ Lỗ hổng và Cơ chế vật lý thay thế. Bằng chứng kiểm toán cũng đã được chuẩn bị. Xin phê duyệt để em vung đao!
