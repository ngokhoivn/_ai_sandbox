# 🦋 Mổ xẻ Đột biến Ma trận (EVO-51: Butterfly Matrix Unlocks) — v2
> Ngày: 04/05/2026
> Sandbox: Đấu nối 4 liên kết chéo `[1.Ten×7.Oja]`, `[3.Sca×9.Siz]`, `[9.Siz×8.Phe]`, `[1.Ten×9.Siz]`
> v2: Sửa 5 lỗ hổng kiến trúc từ bản Audit

## §0. Kiểm kê Lỗ hổng đã vá

| # | Lỗ hổng | Mức | Bản vá |
|---|---|---|---|
| 1 | Phá vỡ ABI `tension_pump` (đổi chữ ký) | CHẾT | Tách hàm mới `citta_formula_claustrophobia_tax`. KHÔNG sửa `tension_pump` |
| 2 | Diff ảo nhắm sai file `karma_sankhara.hpp` | CHẾT | Chuyển toàn bộ diff sang `samsara_metabolism.hpp` (nơi có pipeline thực) |
| 3 | Overflow `(size*size)>>4` | ĐẢO NGƯỢC | Xem §1 bên dưới — thuế quá nhẹ chứ không quá nặng |
| 4 | Biến lơ lửng `intake_radius`, `emit_intensity` | ẢO GIÁC | Đấu nối vào `wing_amplitude` và `excretion_pheromone` thực tế |
| 5 | Trùng chức năng Sca×Siz vs `wing_amplitude` | PHẠT KÉP | Tách: `scar_retraction` chỉ cho hình dáng vật lý (HUD), `wing_amplitude` cho hành vi |

---

## §1. Mổ xẻ Lỗ hổng 3: Nghịch lý Thuế Béo Phì

### Dữ kiện thực tế từ SSOT:
- `CELL_RADIUS_DEFAULT = 1` (sàn)
- `CELL_RADIUS_MAX = 4` (trần)
- `SIZE_METABOLIC_SHIFT = 2` (thuế ăn hiện tại: `size >> 2`)
- Dải kích thước thực tế: **[1, 2, 3, 4]** — chỉ 4 giá trị!

### Bảng mổ xẻ: `(size * size) >> SHIFT` trong dải [1..4]

| Size | size² | >>2 | >>3 | >>4 | >>6 |
|---:|---:|---:|---:|---:|---:|
| 1 | 1 | 0 | 0 | 0 | 0 |
| 2 | 4 | 1 | 0 | 0 | 0 |
| 3 | 9 | 2 | 1 | 0 | 0 |
| **4** | **16** | **4** | **2** | **1** | **0** |

### Kết luận đảo ngược:
Sandbox v1 lo sợ Overflow (`size=255 → 65025`), nhưng thực tế `CELL_RADIUS_MAX = 4`. Phép `size * size` **không bao giờ vượt 16**. Mọi shift `>>4` trở lên đều **bằng 0 vĩnh viễn** = công thức chết lâm sàng.

### Thiết kế lại: Thuế Tuyến Tính Có Ngưỡng

Với dải chỉ [1..4], phép bình phương không đủ tạo gradient. Thay bằng **thuế tuyến tính có ngưỡng kích hoạt**:

```
// Chỉ đánh thuế khi size > DEFAULT (1)
// size=1 → 0, size=2 → 2, size=3 → 4, size=4 → 6
claustrophobia_tax = (size - CELL_RADIUS_DEFAULT) * CLAUSTROPHOBIA_WEIGHT
```

Với `CLAUSTROPHOBIA_WEIGHT = 2` (đề xuất thêm SSOT constant):

| Size | Tax | Hiệu ứng (Tension +N/tick) |
|---:|---:|:---|
| 1 | 0 | Không thuế — bình thường |
| 2 | 2 | Nhẹ — hơi khó chịu |
| 3 | 4 | Trung bình — muốn phân bào |
| **4** | **6** | Nặng — phải phân bào hoặc chết trong ~40 tick |

> [!IMPORTANT]
> Gradient thuế [0, 2, 4, 6] tạo ra áp lực đủ để ép tế bào béo phì phải hành động, nhưng không gây chết tức thì. Với Tension MAX = 255 và thuế = 6/tick, tế bào size=4 có ~40 tick (~2 giây) để phân bào trước khi nổ.

---

## §2. Bản Đồ Diff: `citta/formula_registry.hpp`
Chỉ **THÊM** hàm mới. KHÔNG sửa chữ ký hàm cũ.

```diff
--- a/citta/formula_registry.hpp
+++ b/citta/formula_registry.hpp
@@ sau hàm citta_formula_tension_pump (KHÔNG SỬA hàm này)
+
+// =========================================================================
+// THE BUTTERFLY MATRIX UNLOCKS (Mở khóa 4 trục EVO-51)
+// =========================================================================
+
+// M-1: [3.Sca × 9.Siz] Retraction Reflex (Rụt vòi khi đau)
+// CHỈ dùng cho HÌNH DÁNG VẬT LÝ (HUD display, va chạm).
+// KHÔNG dùng cho hành vi quét radar (đã xử lý bởi wing_amplitude).
+// [EVO-51 Audit] Tách biệt shape vs behavior để tránh Double Penalty.
+static inline int32_t citta_formula_scar_retraction(int32_t raw_size, int32_t scar) {
+  // scar >> 2: Sẹo ăn mòn 25% kích thước mỗi đơn vị sẹo
+  int32_t effective_size = raw_size - (scar >> 2);
+  // Branchless floor: không cho < 1 (tế bào vẫn tồn tại ở size=1)
+  int32_t is_dead = -(effective_size <= 0);
+  return (effective_size & ~is_dead) | (1 & is_dead);
+}
+
+// M-2: [9.Siz × 8.Phe] Giant Pheromone (Gió khổng lồ)
+// Size khuếch đại cường độ mùi bài tiết.
+// size=1 → +0, size=4 → +3 (trên nền base_phero)
+static inline int32_t citta_formula_giant_phero(int32_t base_phero, int32_t size,
+                                                 int32_t default_size) {
+  return base_phero + (size - default_size);
+}
+
+// M-3: [1.Ten × 7.Oja] Panic Intake (Mở rộng màng khi hoảng loạn)
+// Tension cao → wing_amplitude boost thêm base_amplitude
+// tension=0 → +0, tension=255 → +7 (trên nền base=1)
+static inline int32_t citta_formula_panic_intake(int32_t base_amplitude,
+                                                  int32_t tension) {
+  return base_amplitude + (tension >> 5);
+}
+
+// M-4: [1.Ten × 9.Siz] Claustrophobia Tax (Thuế béo phì)
+// Tuyến tính có ngưỡng: chỉ phạt khi size > default.
+// size=1→0, size=2→weight, size=3→2*weight, size=4→3*weight
+static inline int32_t citta_formula_claustrophobia_tax(int32_t size,
+                                                        int32_t default_size,
+                                                        int32_t weight) {
+  int32_t excess = size - default_size;
+  int32_t is_pos = -(excess > 0);
+  return (excess * weight) & is_pos;
+}
```

## §3. Bản Đồ Diff: `citta/samsara_metabolism.hpp`
Đấu nối vào pipeline THỰC TẾ (nơi có `cur_radius`, `cur_reserve`, `effective_starve`).

```diff
--- a/citta/samsara_metabolism.hpp
+++ b/citta/samsara_metabolism.hpp
@@ -142,6 +142,7 @@
         int cur_radius = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
         cur_radius = citta_select(cur_radius < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_radius);
         int size_tax = cur_radius >> zen::matrix::physiology::SIZE_METABOLIC_SHIFT;
+        // [M-4: Ten×Siz] Thuế béo phì: Tế bào lớn chịu Tension nội tại
+        int claustro_tax = citta_formula_claustrophobia_tax(
+            cur_radius, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
+            zen::matrix::physiology::CLAUSTROPHOBIA_WEIGHT);
+        zen::genome::dna_punish_tension(claustro_tax);
         int effective_starve = zen::matrix::physiology::METABOLISM_STARVE_RATE
                              + aging_tax + stress_tax + scent_tax + reserve_tax
                              + frustration_tax + size_tax;
@@ -264,6 +264,11 @@
         // sin_speed ∈ [0,2] → << 1 → [0,4]
         // mig_boost ∈ {0,3} → << 1 → {0,6}
         // Tổng max = 10 → Terminal Velocity = 10 pixels/tick (~0.5s ramp-up)
+        // [M-3: Ten×Oja] Biên độ cánh boost theo Tension (Panic Intake)
+        int panic_base = citta_formula_panic_intake(1,
+            (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION]);
+        // panic_base thay thế hằng số 1 trong internal_force
         int internal_force = 1 + (sin_speed << 1) + (mig_boost << 1);
+        internal_force = internal_force + (panic_base - 1); // Cộng phần boost từ Panic
         kaya_alaya_set_mass(i, (short)internal_force);
@@ -268,6 +273,13 @@
         kaya_alaya_set_scar(i, zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR]);
         kaya_alaya_set_gen(i, zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN]);

+        // [M-1: Sca×Siz] Hình dáng vật lý co rụt theo Sẹo (CHỈ cho display)
+        int display_size = citta_formula_scar_retraction(
+            cur_radius,
+            (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR]);
+        // Ghi display_size vào Kaya để HUD vẽ đúng (không ảnh hưởng wing_amplitude)
+        kaya_alaya_set_radius(i, (unsigned char)display_size);

         // [EVO-52] SIZE DYNAMICS (Phình to / Co rút theo Reserve)
```

## §4. Bản Đồ Diff: `citta/samsara_metabolism.hpp` — Mùi Khổng Lồ (M-2)
Nơi tính excretion pheromone:

```diff
--- a/citta/samsara_metabolism.hpp (trong block tính Pheromone)
+++ b/citta/samsara_metabolism.hpp
@@ Nơi gọi citta_formula_excretion_pheromone:
-        int excrete = citta_formula_excretion_pheromone(cur_reserve, ...);
+        // [M-2: Siz×Phe] Kích thước khuếch đại mùi bài tiết
+        int base_excrete = citta_formula_excretion_pheromone(cur_reserve, ...);
+        int excrete = citta_formula_giant_phero(base_excrete, cur_radius,
+            (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT);
```

## §5. Bản Đồ Diff: `samsara_matrix.json` — Thêm SSOT Constant

```diff
--- a/samsara_matrix.json
+++ b/samsara_matrix.json
@@ trong block PHYSIOLOGY:
+    "CLAUSTROPHOBIA_WEIGHT": 2,
```

## §6. Bản Đồ Diff: `docs/EVOLUTION/51_BUTTERFLY_WING_PARADIGM.md`
Đổi `❌` thành `✅` trong ma trận cho 4 ô đã mở khóa.

```diff
--- a/docs/EVOLUTION/51_BUTTERFLY_WING_PARADIGM.md
+++ b/docs/EVOLUTION/51_BUTTERFLY_WING_PARADIGM.md
@@ Ma trận 9x9
-| **1.Ten** | ⬛ | ✅ | ✅ | ✅ | ✅ | ❌ | ❌ | ❌ | ❌ |
+| **1.Ten** | ⬛ | ✅ | ✅ | ✅ | ✅ | ❌ | ✅ | ❌ | ✅ |
-| **3.Sca** | ✅ | - | ⬛ | - | ✅ | ✅ | ❌ | ✅ | ❌ |
+| **3.Sca** | ✅ | - | ⬛ | - | ✅ | ✅ | ❌ | ✅ | ✅ |
-| **9.Siz** | ❌ | ✅ | ❌ | ✅ | ❌ | ✅ | ❌ | ❌ | ⬛ |
+| **9.Siz** | ❌ | ✅ | ❌ | ✅ | ❌ | ✅ | ❌ | ✅ | ⬛ |
```
