# SANDBOX EVO-52: ĐÚC CHIỀU SỐ 9 (SIZ / FOOTPRINT)

> **Luật Audit First (G.1):** Bản thiết kế vật lý bằng RAW DIFF chờ Người Đào Kênh duyệt. Mọi Cell đều khởi tạo `radius = 1` không có ngoại lệ.
> **Phiên bản:** v2 — Đã sửa 5 lỗ hổng kiểm toán.

## Tóm tắt thay đổi (6 file)
1. **`samsara_matrix.json`**: Khai báo `VOID_OFFSET_SIZE = 8` và `VOID_OFFSET_SCAR = 1`.
2. **`citta/samsara_boot.hpp`**: Thêm `extern "C" kaya_alaya_set_radius` (FIX Lỗ #1).
3. **`kaya/alaya/cytoplasm_dich_bao.c`**: Tước đặc quyền Khả Hãn. `radius = 1` cho MỌI tế bào.
4. **`citta/karma_intercellular.hpp`**: Set `VOID_OFFSET_SIZE = CELL_RADIUS_DEFAULT` khi sinh ra (FIX Lỗ #5).
5. **`citta/samsara_metabolism.hpp`**: 
   - Thuế trao đổi chất: `size_tax` cộng vào `effective_starve` (FIX Lỗ #2).
   - Phình to/co rút theo Reserve.
   - Bơm `radius` từ Void DNA xuống Kaya.
   - Dùng `VOID_OFFSET_SCAR` thay magic `1`.
6. **`kaya/indriya/cakkhu_nav.c`**: Phạt quán tính qua `effective_max_step` (FIX Lỗ #3).

---

## BÃI THỬ RAW DIFFS

### 1. File: `samsara_matrix.json` (dòng ~84)
```diff
         "VOID_OFFSET_SEGMENTS": 7,
+        "VOID_OFFSET_SIZE": 8,
+        "VOID_OFFSET_SCAR": 1,
         "VOID_OFFSET_SHADOW_D0": 2,
```
*(Sau đó chạy `python3 bardo/mandala_weaver.py` để tái sinh `rupa_mandala.hpp`)*

---

### 2. File: `citta/samsara_boot.hpp` (dòng ~20, cùng block các setter)
```diff
 extern "C" void kaya_alaya_set_scar(int cell_idx, unsigned char scar);
 extern "C" void kaya_alaya_set_gen(int cell_idx, unsigned char gen);
+extern "C" void kaya_alaya_set_radius(int cell_idx, unsigned char radius);
 extern "C" void kaya_alaya_set_queen(int cell_idx, int is_queen);
```

---

### 3. File: `kaya/alaya/cytoplasm_dich_bao.c` (dòng 181)
```diff
-    alaya_matrix[start].radius = CELL_RADIUS_MAX;
+    alaya_matrix[start].radius = CELL_RADIUS_DEFAULT;
```

---

### 4. File: `citta/karma_intercellular.hpp`

**(A) `birth_zero_init` (dòng ~69, sau VOID_OFFSET_EPIGENETIC):**
```diff
   genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
       static_cast<Byte>(citta_select(do_birth, zen::matrix::physiology::ZENO_SCAR_FLOOR,
           genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]));
+  // [EVO-52] Kích thước sơ sinh = 1 pixel (Không ngoại lệ)
+  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE] =
+      static_cast<Byte>(citta_select(do_birth, zen::matrix::physiology::CELL_RADIUS_DEFAULT,
+          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE]));
 }
```

**(B) `birth_sexual_init` (dòng ~117, sau VOID_OFFSET_EPIGENETIC):**
```diff
   genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
       static_cast<Byte>(citta_select(do_birth, zen::matrix::physiology::ZENO_SCAR_FLOOR,
           genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]));
+  // [EVO-52] Kích thước sơ sinh = 1 pixel (Không ngoại lệ)
+  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE] =
+      static_cast<Byte>(citta_select(do_birth, zen::matrix::physiology::CELL_RADIUS_DEFAULT,
+          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE]));
 }
```

---

### 5. File: `citta/samsara_metabolism.hpp`

**(A) Thuế Trao đổi chất Size Tax (dòng 141-143 — cộng thêm `size_tax` vào 6 yếu tố cũ):**
```diff
         // [EVO-40 §4] BƯỚC 1: TỔNG THUẾ (Effective Starve)
         // Gom 6 yếu tố (Cơ bản + Tuổi già + Chật chội + Khí độc + Gầy/Béo + Điên loạn)
         // Tất cả hội tụ tại 1 điểm duy nhất (Axiom A45).
-        int effective_starve = zen::matrix::physiology::METABOLISM_STARVE_RATE
-                             + aging_tax + stress_tax + scent_tax + reserve_tax
-                             + frustration_tax;
+        // [EVO-52] ⑦ Thuế Khối Lượng Cơ Thể (Size Metabolic Tax)
+        int cur_radius = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
+        cur_radius = citta_select(cur_radius < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_radius);
+        int size_tax = cur_radius >> zen::matrix::physiology::SIZE_METABOLIC_SHIFT;
+        int effective_starve = zen::matrix::physiology::METABOLISM_STARVE_RATE
+                             + aging_tax + stress_tax + scent_tax + reserve_tax
+                             + frustration_tax + size_tax;
         effective_starve = citta_select(effective_starve > 0, effective_starve, 1);
```

**(B) Size Dynamics — Phình to/co rút (chèn SAU dòng 267, TRƯỚC block `// Cell Cycle Countdown`):**
```diff
         kaya_alaya_set_gen(i, zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN]);
+
+        // [EVO-52] SIZE DYNAMICS (Phình to / Co rút theo Reserve)
+        {
+          int cur_sz = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
+          cur_sz = citta_select(cur_sz < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_sz);
+          int is_obese_grow = -(cur_reserve >= (int)zen::matrix::physiology::OBESITY_THRESHOLD);
+          int is_starving_shrink = -(cur_reserve < (int)zen::matrix::physiology::HALF_RESERVE);
+          int grown = citta_clamp(cur_sz + 1, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, (int)zen::matrix::physiology::CELL_RADIUS_MAX);
+          int shrunk = citta_clamp(cur_sz - 1, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, (int)zen::matrix::physiology::CELL_RADIUS_MAX);
+          int nxt_sz = citta_select(is_obese_grow, grown, citta_select(is_starving_shrink, shrunk, cur_sz));
+          zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE] = (zen::Byte)nxt_sz;
+          kaya_alaya_set_radius(i, (unsigned char)nxt_sz);
+        }
       }
```

**(C) Thay magic `1` bằng `VOID_OFFSET_SCAR` (dòng 247, 266):**
```diff
-        int cur_scar = zen::genome::current_dna.shunyata_void[1]; // Scar là chỉ số 1 (VOID_OFFSET_SCAR)
+        int cur_scar = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR];
```
```diff
-        kaya_alaya_set_scar(i, zen::genome::current_dna.shunyata_void[1]);
+        kaya_alaya_set_scar(i, zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR]);
```

---

### 6. File: `kaya/indriya/cakkhu_nav.c` (dòng ~130-132)
```diff
+  // [EVO-52] Size Drag (To xác -> sức cản lớn -> trần tốc độ giảm)
+  int radius = (int)kaya_alaya_get_radius(cell_idx);
+  int size_drag = radius << SIZE_DRAG_SHIFT;
+  int effective_max_step = citta_clamp(MAX_STEP_Q4 - size_drag, 16, MAX_STEP_Q4);
+
   // [EVO-49 #51] Movement Thrust (SSOT — Dồn kênh Nội + Ngoại Lực)
   int thrust = citta_formula_movement_thrust(internal_force, f_gradient, f_scent, f_ojas_scent);
-  v_q4 = citta_formula_acceleration_q4(thrust, v_q4, MAX_STEP_Q4);
+  v_q4 = citta_formula_acceleration_q4(thrust, v_q4, effective_max_step);
```

---

## BẢNG KIỂM TOÁN LỖ HỔNG (v2)

| # | Lỗ hổng v1 | Trạng thái v2 | Giải pháp |
|---|---|---|---|
| 1 | Thiếu `extern "C" kaya_alaya_set_radius` | ✅ Đã sửa | Diff #2 |
| 2 | `effective_starve` thay thế thay vì cộng thêm | ✅ Đã sửa | Diff #5(A) |
| 3 | `MAX_STEP_Q4` dùng trực tiếp, không có biến riêng | ✅ Đã sửa | Diff #6 |
| 4 | Slot `void[8]` trống? | ✅ Xác nhận | OK |
| 5 | Birth init radius = 0 (patch tạm) | ✅ Đã sửa gốc | Diff #4(A)(B) |

---

> 🛑 **HARD BLOCK (G.1):** Xin đợi lệnh **"Merge"** từ Người Đào Kênh trước khi thực thi cắt dán mã vật lý.
