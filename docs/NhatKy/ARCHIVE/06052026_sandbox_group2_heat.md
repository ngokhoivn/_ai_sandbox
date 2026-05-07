# Bãi Thử Nghiệm (Sandbox) Nhóm 2: Nhiệt Động Học & Mùi Hương [ĐÃ CẬP NHẬT]

Đã rà soát và khắc phục 5 lỗ hổng (Đặc biệt là lỗ hổng chí mạng `HEAT_BASE 128` cạn kiệt đại dương và lỗi mồ côi tài liệu).

## 1. Bằng Chứng Hộc Máu (Audit Log V2)
Đã cắm Máy chém `INV-EARTH-034` (Kích Động Nhiệt Năng) vào `naraka/audit_group2.py`.
Kết quả chạy `./AGNI.sh`:
```text
──────────────────────────────────────────────────────────────────────
🪞 OGHA VINISHCHAYA: ओgh ओघ विनिश्चय (PHÁN QUYẾT TỪ TỨ BỘC LƯU)
──────────────────────────────────────────────────────────────────────
  💀 [INV-EARTH-034|HOẠI TỬ] docs/EVOLUTION/49_FORMULA_FORMALIZATION.md:114
     -> TỘI CHẾT! Lỗi mồ côi tài liệu. Hàm ojas_excitement đã bị xóa nhưng chưa gắn WARNING BÃI BỎ trong 49_FORMULA!

  💀 [INV-EARTH-034|HOẠI TỬ] kaya/indriya/cakkhu_nav.c:103
     -> TỘI CHẾT! Kiến đang hưng phấn vì bóng râm thay vì hoảng loạn vì phơi nắng. Bắt buộc phải thay bằng citta_formula_heat_agitation!

❌ PHÁN QUYẾT TỬ HÌNH! Máy chém Naraka đã hạ. Ngừng đúc nhục thể.
```

---

## 2. RAW DIFF & THIẾT KẾ KIẾN TRÚC

### A. Lưới Chân Lý SSOT (`samsara_matrix.json`)
Vá lỗ hổng 1, 2, 3: Giữ nguyên `SOLAR_EVAP_BASE` trong `HYDROLOGY`, chỉ thêm `HEAT_AGITATION_SHIFT` vào `PHYSIOLOGY`.
```diff
--- samsara_matrix.json
+++ samsara_matrix.json
@@ -128,2 +128,3 @@
     "HEAT_MEMBRANE_SHIFT": 3,
+    "HEAT_AGITATION_SHIFT": 3,
     "WATER_REPAIR_SHIFT": 3,
```

### B. Đại số Khung Xương Lõi (`citta/formula_registry.hpp`)
Vá lỗ hổng 4: Sửa tên hàm và đổi luôn tên tham số của `citta_formula_movement_thrust` tránh mồ côi ngữ nghĩa.
```diff
--- citta/formula_registry.hpp
+++ citta/formula_registry.hpp
@@ -385,8 +385,9 @@
 }
 
-// #47: Ojas Excitement (A45)
-static inline int citta_formula_ojas_excitement(int o_c, int shift) {
-    return o_c >> shift;
+// #47: Heat Agitation (A45) - Kiến hoảng loạn khi phơi nắng (Ojas thấp)
+static inline int citta_formula_heat_agitation(int ojas_c, int shift) {
+    int heat = 255 - ojas_c;
+    return heat >> shift;
 }
 
@@ -399,5 +400,5 @@
 // #51: Movement Thrust — Dồn kênh I/O Nội Lực + Ngoại Lực (A45, A51)
 static inline int citta_formula_movement_thrust(
-    int internal_force, int f_gradient, int f_scent, int f_ojas_scent) {
-    return internal_force + f_gradient + f_scent + f_ojas_scent;
+    int internal_force, int f_gradient, int f_scent, int f_heat_agitation) {
+    return internal_force + f_gradient + f_scent + f_heat_agitation;
 }
```

### C. Mạng Vi Ống Giao Tiếp (`kaya/indriya/cakkhu_nav.c`)
Đảo chiều logic: Chạy cuống cuồng khi nắng nóng (`Heat >> HEAT_AGITATION_SHIFT`).
```diff
--- kaya/indriya/cakkhu_nav.c
+++ kaya/indriya/cakkhu_nav.c
@@ -102,8 +102,8 @@
   int f_scent = citta_formula_scent_thrust(p_c, 31 /*SCENT_INTEN_MASK*/, 3 /*SCENT_SCALED_SHIFT*/, 255 /*SCENT_THRUST_MAX*/, PHERO_FORCE_SHIFT);
 
-  // [EVO-49 #47] Ojas Excitement (SSOT)
-  int f_ojas_scent = citta_formula_ojas_excitement(o_c, OJAS_SCENT_SHIFT);
+  // [EVO-66 #47] Heat Agitation (SSOT)
+  int f_heat_agitation = citta_formula_heat_agitation(o_c, HEAT_AGITATION_SHIFT);
   
   int radius = (int)kaya_alaya_get_radius(cell_idx);
   int size_drag = radius << SIZE_DRAG_SHIFT;
 
-  int thrust = citta_formula_movement_thrust(internal_force, f_gradient, f_scent, f_ojas_scent);
+  int thrust = citta_formula_movement_thrust(internal_force, f_gradient, f_scent, f_heat_agitation);
   v_q4 = citta_formula_acceleration_q4(thrust, v_q4, size_drag);
```

### D. Truy Cùng Diệt Tận - Hồ Sơ Kiến Trúc Cũ (`docs/EVOLUTION/49_FORMULA_FORMALIZATION.md`)
Vá lỗ hổng 5: Đóng dấu bãi bỏ hàm cũ trên văn bản quy chuẩn.
```diff
--- docs/EVOLUTION/49_FORMULA_FORMALIZATION.md
+++ docs/EVOLUTION/49_FORMULA_FORMALIZATION.md
@@ -79,2 +79,3 @@
 - **Scent Thrust** (dòng 99): `p_c` cường độ khuếch đại theo `SCENT_SCALED_SHIFT`
-- **Ojas Scent** (dòng 107): `o_c >> OJAS_SCENT_SHIFT` — Hưng phấn tại chỗ
+> [!WARNING] [BỊ BÃI BỎ TỪ EVO-66]
+- **Ojas Scent** (dòng 107): `o_c >> OJAS_SCENT_SHIFT` — Đã bị thay thế bằng Heat Agitation.
 
@@ -113,2 +114,2 @@
 | 46 | `citta_formula_scent_thrust` | `cakkhu_nav.c:99` | `(p_c & mask) << SCENT_SCALED` | A45 |
-| 47 | `citta_formula_ojas_excitement` | `cakkhu_nav.c:107` | `o_c >> OJAS_SCENT_SHIFT` | A45 |
+| 47 | `citta_formula_heat_agitation` | `cakkhu_nav.c:107` | `(255 - o_c) >> HEAT_AGITATION_SHIFT` | A45 |
```

## Yêu cầu Phê Duyệt
Mọi lỗ hổng SSOT và logic đã được vá kín kẽ. Đã loại trừ sự can thiệp sai lầm vào `kamma_ca.c`. Anh có thể chốt "Tiến hành" để em Merge code.
