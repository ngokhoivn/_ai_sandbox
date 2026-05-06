# Bãi Thử: Trụ 2 - Động Học (Velocity/Kinetics) & Chuẩn Hóa Intent-Driven

**Mục tiêu**: Xóa bỏ hiện tượng "Cơ bắp tự suy nghĩ" trong cơ thể Đơn bào.

---

## ⚠️ PHÁT HIỆN BỔ SUNG TỪ RÀ SOÁT LẦN CUỐI

Ngoài `kaya/indriya/cakkhu_nav.c`, hàm `kaya_cakkhu_read` còn có **MỘT BẢN SAO** tại `kaya/indriya/cakkhu_bardo.c:28` (Phiên bản đơn giản chỉ trả lại `g_cakkhu_last_ojas`). Bản sao này KHÔNG quét radar, KHÔNG di chuyển. Nghĩa là:
- Hàm tên `kaya_cakkhu_read` có **2 implementation** trong 2 file `.c` khác nhau. Linker chọn 1 tùy thứ tự link.
- `samsara_io.hpp:110` gọi `kaya_cakkhu_read(0)` để đọc Ojas của cell 0 (hàm này hiện tại resolve sang bản bardo).

Ngoài ra, hàm `kaya_cakkhu_read` trong `cakkhu_nav.c` vừa quét radar, vừa tính lực, vừa di chuyển, vừa trả `ojas`. Hiện tại `samsara_metabolism.hpp:38` gọi hàm này → kiến bị di chuyển tại thời điểm "mở mắt" (TRƯỚC khi Citta tính toán mọi thuế).

---

## 1. Giao Diện Liên Kết

### `citta/samsara_boot.hpp` (dòng 11)

```diff
-extern "C" int kaya_cakkhu_read(int cell_idx);
+extern "C" void kaya_kamma_execute_movement(int cell_idx, int amplitude, int internal_force);
```

> `kaya_cakkhu_read` vẫn tồn tại ở `cakkhu_bardo.c` phục vụ `samsara_io.hpp`, nhưng KHÔNG CÒN dùng cho metabolism hay navigation.

---

## 2. Thể Nhục Thể (`kaya/indriya/cakkhu_nav.c`)

**XÓA HOÀN TOÀN hàm cũ `kaya_cakkhu_read`. Thay bằng 2 hàm tách biệt:**

```diff
-// §G.3 — NÃO (Cascade Navigation) — Điều hướng đa tầng Ojas → Phero → Jitter
-int kaya_cakkhu_read(int cell_idx) {
-
-  int ret_ojas = 0;
-  unsigned short cx = 0, cy = 0;
-  kaya_alaya_get_coords(cell_idx, &cx, &cy);
-
-  static int tick_salt = 0;
-  tick_salt += -(cell_idx == 0);  // [EVO-49] Toan hoc SSOT
-  int dynamic_salt = cell_idx ^ tick_salt;
-
-  // ================================================================
-  // [EVO-51] ROSE RADAR — Quét k cánh trên trường Ojas & Pheromone
-  // ... (TOÀN BỘ 26 dòng quét radar dòng 26-93) ...
-  // ================================================================
-  // ... (TOÀN BỘ Cascade Navigation Select dòng 96-109) ...
-
-  // Chuẩn hóa hướng đi về {-1, 0, +1}
-  int dx = citta_sign(final_dx);
-  int dy = citta_sign(final_dy);
-
-  int local_d = kaya_alaya_get_density((int)cx, (int)cy);
-  
-  // [EVO-63] Tính Lực Trốn Chạy & Di Cư
-  int flight_boost = citta_formula_panic_flight(1, tension, 255, 5 /*PANIC_FLIGHT_SHIFT*/);
-  // [EVO-64 Round 32] Phanh Gấp (Brake)
-  int is_feeding = -(o_c > 0);
-  flight_boost = citta_formula_cascade_select(is_feeding, 1, flight_boost);
-  int mig_boost = citta_formula_migration_pressure(reserve, local_d, 3, 3);
-  int sin_speed = amplitude >> 2;
-
-  // [EVO-49 #51] Dồn Nội Lực
-  int internal_force = flight_boost + (sin_speed << 1) + (mig_boost << 1);
-
-  // Áp dụng cản trở sinh học
-  internal_force = citta_formula_senility_drag(gen, internal_force, SENILITY_DRAG_SHIFT);
-  internal_force = citta_formula_scar_cripple(scar, internal_force, SCAR_CRIPPLE_SHIFT);
-  
-  // Kích thước cản trở vật lý
-  int radius = (int)kaya_alaya_get_radius(cell_idx);
-  internal_force = citta_formula_viscous_size_drag(radius, internal_force, 6, 1);
-
-  int diff = best_ojas - o_c;
-  // ... (Tính f_gradient, f_scent, f_ojas_scent) ...
-
-  radius = (int)kaya_alaya_get_radius(cell_idx);
-  int size_drag = radius << SIZE_DRAG_SHIFT;
-
-  int thrust = citta_formula_movement_thrust(internal_force, f_gradient, f_scent, f_ojas_scent);
-  v_q4 = citta_formula_acceleration_q4(thrust, v_q4, size_drag);
-  
-  int step = v_q4 >> 4;
-  step = citta_formula_ensure_min_step(step, 1);
-  
-  dx = dx * step;
-  dy = dy * step;
-  // ... (Tính nx, ny, coord_clamp) ...
-
-  kaya_alaya_update_position(cell_idx, nx, ny, v_q4);
-
-  // [PB-2] T6 Cannibalism
-  ret_ojas = best_ojas;
-
-  // [PB-7] Chi phí di chuyển hình sin
-  int actual_step = citta_formula_cascade_select(completely_lost, 1, step);
-  int move_cost = actual_step >> 1;
-  ret_ojas = ret_ojas - move_cost;
-
-  return ret_ojas;
-}
+static int nav_tick_salt = 0;
+
+// §G.3a — CHỈ ĐỌC OJAS MÙ (Không quét, không di chuyển)
+int kaya_cakkhu_read_ojas(int cell_idx) {
+  unsigned short cx = 0, cy = 0;
+  kaya_alaya_get_coords(cell_idx, &cx, &cy);
+  nav_tick_salt += -(cell_idx == 0);
+  int dynamic_salt = cell_idx ^ nav_tick_salt;
+  return kaya_cakkhu_read_ojas_exported(cx, cy, dynamic_salt);
+}
+
+// §G.3b — NHẬN INTENT TỪ CITTA ĐỂ DI CHUYỂN (INV-EARTH-001)
+void kaya_kamma_execute_movement(int cell_idx, int amplitude, int internal_force) {
+  unsigned short cx = 0, cy = 0;
+  kaya_alaya_get_coords(cell_idx, &cx, &cy);
+  int dynamic_salt = cell_idx ^ nav_tick_salt;
+  unsigned short theta = (unsigned short)((nav_tick_salt * 4096) + (cell_idx * 7919));
+
+  // Lấy reserve, gen CHỈ cho tính k_q4 (Radar scan)
+  int reserve = (int)kaya_alaya_get_reserve(cell_idx);
+  int gen = (int)kaya_alaya_get_gen(cell_idx);
+  int v_q4 = (int)kaya_alaya_get_last_step(cell_idx);
+  int k_q4 = citta_formula_k_genetic_drag(reserve, v_q4, gen, 2);
+  k_q4 = citta_clamp(k_q4, 16, 2048);
+
+  // ==== RADAR QUÉT (Giữ nguyên) ====
+  int best_ojas = kaya_cakkhu_read_ojas_exported(cx, cy, dynamic_salt);
+  int best_phero = kaya_cakkhu_read_phero_exported(cx, cy, dynamic_salt);
+  int o_c = best_ojas;
+  int p_c = best_phero;
+  int best_ojas_dx = 0, best_ojas_dy = 0;
+  int best_phero_dx = 0, best_phero_dy = 0;
+
+  #define ROSE_SCAN_STEPS 8
+  // ... (Macro ROSE_SCAN_ONE giữ nguyên y hệt) ...
+  ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE;
+  ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE;
+  #undef ROSE_SCAN_ONE
+  #undef ROSE_SCAN_STEPS
+
+  // ==== CHỌN HƯỚNG (Giữ nguyên) ====
+  int no_ojas_diff = (best_ojas == o_c);
+  int completely_lost = no_ojas_diff & (best_phero == p_c);
+  int final_dx = citta_formula_cascade_select(no_ojas_diff, best_phero_dx, best_ojas_dx);
+  int final_dy = citta_formula_cascade_select(no_ojas_diff, best_phero_dy, best_ojas_dy);
+  int default_dx = (int32_t)((((int64_t)amplitude * (int64_t)citta_q16_sin_fast(theta + 16384)) + 32768) >> 16);
+  int default_dy = (int32_t)((((int64_t)amplitude * (int64_t)citta_q16_sin_fast(theta)) + 32768) >> 16);
+  final_dx = citta_formula_cascade_select(completely_lost, default_dx, final_dx);
+  final_dy = citta_formula_cascade_select(completely_lost, default_dy, final_dy);
+  int dx = citta_sign(final_dx);
+  int dy = citta_sign(final_dy);
+
+  // ==== XÓA BỎ KHỐI TÍNH TOÁN KÉP (20 dòng) ====
+  // flight_boost, mig_boost, senility_drag, scar_cripple, viscous_drag — TẤT CẢ ĐÃ BỊ XÓA
+  // internal_force đến từ Citta qua tham số hàm.
+
+  // ==== NGOẠI LỰC (Giữ nguyên) ====
+  int diff = best_ojas - o_c;
+  int f_gradient = citta_formula_gradient_force(diff, OJAS_FORCE_SHIFT);
+  int f_scent = citta_formula_scent_thrust(p_c, 31, 3, 255, PHERO_FORCE_SHIFT);
+  int f_ojas_scent = citta_formula_ojas_excitement(o_c, OJAS_SCENT_SHIFT);
+  int radius = (int)kaya_alaya_get_radius(cell_idx);
+  int size_drag = radius << SIZE_DRAG_SHIFT;
+
+  int thrust = citta_formula_movement_thrust(internal_force, f_gradient, f_scent, f_ojas_scent);
+  v_q4 = citta_formula_acceleration_q4(thrust, v_q4, size_drag);
+  int step = v_q4 >> 4;
+  step = citta_formula_ensure_min_step(step, 1);
+  dx = dx * step;
+  dy = dy * step;
+  int nx = (int)cx + dx;
+  int ny = (int)cy + dy;
+  nx = citta_formula_coord_clamp(nx, CAKKHU_W);
+  ny = citta_formula_coord_clamp(ny, CAKKHU_H);
+
+  kaya_alaya_update_position(cell_idx, nx, ny, v_q4);
+  // XÓA BỎ ret_ojas, move_cost. Hàm void — không trả gì.
+}
```

---

## 3. Tâm Lộ Trình Citta (`citta/samsara_metabolism.hpp`)

### 3.1 Đổi Cakkhu Read (dòng 37-38)

```diff
-    // Pha 1: Cakkhu Quang Hợp (Đọc từ Nhục Thể)
-    int ojas = kaya_cakkhu_read(i);
+    // Pha 1: Cakkhu Quang Hợp (Chỉ Đọc, KHÔNG di chuyển)
+    int ojas = kaya_cakkhu_read_ojas(i);
```

### 3.2 Truyền Intent Di Chuyển (chèn SAU dòng 490, TRƯỚC dòng 492 "Gió Động Năng")

```diff
      internal_force = citta_formula_viscous_size_drag(
          cur_size, internal_force, zen::matrix::topology::DRAWER_COUNT, 1);

+     // ========================================================
+     // 🚀 CHUYỂN GIAO Ý ĐỊNH VẬT LÝ XUỐNG CƠ BẮP (INV-EARTH-001)
+     // Cơ bắp chỉ nhận lệnh, không tự tính toán.
+     // ========================================================
+     // Đảm bảo Radar quét tối thiểu 4 pixels
+     wing_amp = citta_formula_cascade_select(-(wing_amp < 4), 4, wing_amp);
+     kaya_kamma_execute_movement(i, wing_amp, internal_force);

      // [EVO-55] [6.Vel × 8.Phe] Gió Động Năng (Wind Dilution)
```

---

## 4. Xử Lý Bản Sao Trong `cakkhu_bardo.c` (dòng 28-31)

`cakkhu_bardo.c` chứa bản `kaya_cakkhu_read` đơn giản (trả `g_cakkhu_last_ojas`). File này dùng cho binary `kaya_cakkhu_bardo` (Bare-metal daemon riêng). **GIỮ NGUYÊN** vì nó phục vụ `samsara_io.hpp:110` và chạy trong context khác (không link cùng `cakkhu_nav.c`).

---

## 5. Call Site `samsara_io.hpp:110` (KHÔNG sửa)

```cpp
kaya_kamma_set_ojas(citta_select(is_caksu & frame_intact, caksu_ojas,
                                  kaya_cakkhu_read(0)));
```
Hàm này gọi bản `cakkhu_bardo.c` (trả `g_cakkhu_last_ojas`). Không liên quan đến navigation. **GIỮ NGUYÊN.**

---

## 6. Tóm Lược Các Dòng Bị Xóa Trong `cakkhu_nav.c`

| Dòng | Nội dung bị xóa | Lý do |
|---|---|---|
| 15-16 | `int kaya_cakkhu_read(int cell_idx) {` | Thay bằng 2 hàm mới |
| 18 | `int ret_ojas = 0;` | Không còn trả ojas |
| 22-24 | `static int tick_salt = 0;` | Chuyển thành `static int nav_tick_salt` ở file scope |
| 33-37 | `reserve, tension, scar, gen` đọc từ SHM | **tension, scar bị xóa** (dùng cho flight_boost cũ) |
| 44-48 | `amplitude = citta_formula_wing_amplitude(...)` | Nhận từ tham số `amplitude` thay vì tự tính |
| 115-134 | **20 dòng tính toán kép** (`flight_boost`, `mig_boost`, `senility_drag`, `scar_cripple`, `viscous_drag`) | Đã được Citta tính xong, nạp qua tham số `internal_force` |
| 150-151 | `radius = kaya_alaya_get_radius(...)` lần 2 | Chuyển thành `int radius =` (lần đầu) |
| 174-182 | `ret_ojas`, `move_cost`, `return ret_ojas` | Xóa sạch. Hàm void. |
