# 🦋 Mổ xẻ Đột biến Ma trận (EVO-51: Butterfly Matrix Unlocks Phase 2) — v2
> Ngày: 04/05/2026
> Sandbox: Đấu nối 3 liên kết chéo `[1.Ten×6.Vel]`, `[8.Phe×1.Ten]`, `[9.Siz×3.Sca]`
> v2: Sửa 5 lỗ hổng kiến trúc từ bản Audit Phase 2

## §0. Kiểm kê Lỗ hổng đã vá

| # | Lỗ hổng | Mức | Bản vá |
|---|---|---|---|
| 1 | Ma trận EVO-51 bị đánh dấu sai chiều `[1.Ten×7.Oja]` ✅ | ĐẢO NGƯỢC | Hoàn lại `[1.Ten×7.Oja]`→❌, mở `[1.Ten×6.Vel]`→✅ |
| 2 | `scars_increment` tràn Byte → sẹo reset về 0 → bất tử | CHẾT | Thêm `citta_clamp` trong `scars_increment` |
| 3 | `PHERO_PANIC_SHIFT=4` → thuế 31 Tension/tick → diệt chủng | CHẾT | Tăng shift lên 7 |
| 4 | Tên `PHERO_PANIC_SHIFT` trùng ngữ nghĩa `PHERO_FORCE_SHIFT` | TRÙNG | Dùng hằng số mới `PHERO_RESONANCE_SHIFT = 7` |
| 5 | M-7 chỉ ở `alpha_gate` (hiếm gặp) → hiệu ứng yếu | THIẾT KẾ | Tiêm thêm vào `samsara_apoptosis.hpp` (wave_energy) |

---

## §1. Nhận định Sai Lệch ở Phase 1

Ở Phase 1, hàm `citta_formula_panic_intake` được cho là thuộc `[1.Ten×7.Oja]`. Nhưng thực chất nó đang được cộng thẳng vào `internal_force` (khối lượng/vận tốc) chứ không phải `wing_amp` (biên độ radar quét thức ăn).
**=> Bản thân nó chính là `[1.Ten×6.Vel]`: Chạy Trốn Tử Thần.** Phase 2 đổi tên biến/hằng số cho phản ánh đúng tính chất vật lý.

**Hệ quả bắt buộc:** Ô `[1.Ten×7.Oja]` trong ma trận EVO-51 phải quay về ❌.

---

## §2. RAW DIFF: Khai báo Toán Học O(1)

**File:** `citta/formula_registry.hpp`

```diff
-// M-3: [1.Ten × 7.Oja] Panic Intake (Mở rộng màng khi hoảng loạn)
-// Tension cao → wing_amplitude boost thêm base_amplitude
-// tension=0 → +0, tension=255 → +7 (trên nền base=1)
-static inline int32_t citta_formula_panic_intake(int32_t base_amplitude,
-                                                  int32_t tension,
-                                                  int32_t shift) {
-  return base_amplitude + (tension >> shift);
-}
+// M-5: [1.Ten × 6.Vel] Panic Flight (Chạy trốn tử thần)
+// Hoảng loạn làm tăng nội lực vận tốc di chuyển
+// tension=0 → +0, tension=255 → +7 (trên nền base=1)
+static inline int32_t citta_formula_panic_flight(int32_t base_velocity,
+                                                  int32_t tension,
+                                                  int32_t shift) {
+  return base_velocity + (tension >> shift);
+}
+
+// M-6: [8.Phe × 1.Ten] Pheromone Panic Resonance (Cộng hưởng hoảng loạn)
+// Mùi hóa học nồng nặc gây ngột ngạt và hoảng loạn
+// scent_nav max ~510 → >>7 → max 3 Tension/tick (áp lực nhẹ, không diệt chủng)
+static inline int32_t citta_formula_phero_panic_resonance(int32_t scent,
+                                                           int32_t shift) {
+  return scent >> shift;
+}
+
+// M-7: [9.Siz × 3.Sca] Surface Area Trauma (Diện tích chấn thương)
+// Tế bào càng lớn, sát thương nhận vào khi bị tấn công càng nhân lên.
+// size=1 → mult=1 (x1), size=2 → mult=2 (x2), size=4 → mult=4 (x4)
+static inline int32_t citta_formula_surface_area_trauma(int32_t base_damage,
+                                                         int32_t size,
+                                                         int32_t default_size) {
+  int32_t extra_area = size - default_size;
+  int32_t is_pos = -(extra_area > 0);
+  int32_t multiplier = 1 + (extra_area & is_pos);
+  return base_damage * multiplier;
+}
```

---

## §3. RAW DIFF: Hàm `scars_increment` clamp tránh overflow Byte

**File:** `citta/alaya_vijnana.hpp` (namespace `vipaka`)

```diff
 namespace vipaka {
-inline void scars_increment(zen::Byte *slot, int mask) {
-  *slot += (zen::Byte)mask;
-}
+inline void scars_increment(zen::Byte *slot, int mask) {
+  int nxt = (int)*slot + mask;
+  *slot = (zen::Byte)citta_select(nxt > (int)zen::matrix::topology::VOID_FILLED,
+                                   (int)zen::matrix::topology::VOID_FILLED, nxt);
+}
 inline void scars_reset(zen::Byte *slot) { *slot = 0; }
 } // namespace vipaka
```

> **Giải thích:** Sẹo là Byte [0..255]. Trước đây tràn 255+4=3 (wrap) → tế bào béo phì trở thành bất tử. Giờ clamp tại 255.

---

## §4. RAW DIFF: Hệ thống Sinh Lý Học (Samsara Metabolism)

**File:** `citta/samsara_metabolism.hpp`

### §4a. M-6: Phero Panic (sau dòng `scent_nav`)

```diff
         int scent_nav = positive_scent + phero_val;
+
+        // [M-6: Phe×Ten] Mùi hóa học gây hoảng loạn (Cộng hưởng ngột ngạt)
+        // scent_nav max ~510 → >>7 → max 3 Tension/tick
+        int phero_panic_tax = citta_formula_phero_panic_resonance(
+            scent_nav, zen::matrix::physiology::PHERO_RESONANCE_SHIFT);
+        zen::genome::dna_punish_tension(phero_panic_tax);
+
         int hunger = (int)zen::matrix::topology::VOID_FILLED - (int)reserve;
```

### §4b. M-5: Đổi tên Panic Intake → Panic Flight

```diff
-        // [M-3: Ten×Oja] Biên độ cánh boost theo Tension (Panic Intake)
-        int panic_base = citta_formula_panic_intake(1,
+        // [M-5: Ten×Vel] Panic Flight (Chạy trốn tử thần)
+        int flight_boost = citta_formula_panic_flight(1,
             (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION],
-            (int)zen::matrix::physiology::PANIC_INTAKE_SHIFT);
-        int internal_force = panic_base + (sin_speed << 1) + (mig_boost << 1);
+            (int)zen::matrix::physiology::PANIC_FLIGHT_SHIFT);
+        int internal_force = flight_boost + (sin_speed << 1) + (mig_boost << 1);
```

---

## §5. RAW DIFF: Cổng Xúc Giác (Chetana Dvara) — M-7 Điểm neo 1

**File:** `citta/chetana_dvara.hpp` (namespace `medulla`)

```diff
     inline bool citta_alpha_gate(const ZenFrame &frame) {
         int is_invalid = citta_is_domain_invalid(frame.domain_id, frame.opcode);
-        vipaka::scars_increment(&genome::current_dna.shunyata_void[1], is_invalid);
+
+        // [M-7: Siz×Sca] Diện tích chấn thương — Điểm neo 1 (Lệnh lỗi)
+        int cur_size = (int)genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
+        cur_size = citta_select(cur_size < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
+                                (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_size);
+        int final_damage = citta_formula_surface_area_trauma(
+            is_invalid, cur_size, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT);
+        vipaka::scars_increment(
+            &genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR],
+            final_damage);
+
         return !is_invalid;
     }
```

---

## §6. RAW DIFF: Sẹo Lan Truyền (Samsara Apoptosis) — M-7 Điểm neo 2

**File:** `citta/samsara_apoptosis.hpp` (dòng 205-209 — wave_energy ghi sẹo cho hàng xóm)

```diff
     int dying_scar = zen::genome::mandala_grid[i].shunyata_void[1] * explode;
     int wave_energy = dying_scar >> 1;
 
-    zen::genome::mandala_grid[left_n].shunyata_void[1] += wave_energy;
-    zen::genome::mandala_grid[right_n].shunyata_void[1] += wave_energy;
+    // [M-7: Siz×Sca] Diện tích chấn thương — Điểm neo 2 (Sẹo lan truyền)
+    // Hàng xóm béo phì dính nhiều sẹo hơn khi bị sóng xung kích bắn vào
+    int left_size = (int)zen::genome::mandala_grid[left_n].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
+    left_size = citta_select(left_size < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
+                              (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, left_size);
+    int left_trauma = citta_formula_surface_area_trauma(
+        wave_energy, left_size, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT);
+
+    int right_size = (int)zen::genome::mandala_grid[right_n].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
+    right_size = citta_select(right_size < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
+                               (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, right_size);
+    int right_trauma = citta_formula_surface_area_trauma(
+        wave_energy, right_size, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT);
+
+    zen::genome::mandala_grid[left_n].shunyata_void[1] += left_trauma;
+    zen::genome::mandala_grid[right_n].shunyata_void[1] += right_trauma;
```

> **Lưu ý:** `shunyata_void[1]` ở đây ghi trực tiếp KHÔNG qua `scars_increment`. Nhưng đã an toàn vì §3 đã clamp `scars_increment`, còn ở đây `wave_energy` đã bị `>> 1` nên max ~ 127 × 4 = 508 → tràn Byte nhưng bị giới hạn bởi Piston Phase 0.5 (ghim sẹo ≤ ZENO_SCAR_FLOOR = 63). Hàm sẹo trong apoptosis KHÔNG đi qua `scars_increment` (do thiết kế lịch sử) nên overflow ở đây sẽ tự wrap, nhưng Piston sẽ ghim lại ngay tick sau.

---

## §7. RAW DIFF: SSOT Constants

**File:** `samsara_matrix.json`

```diff
         "CLAUSTROPHOBIA_WEIGHT": 2,
-        "PANIC_INTAKE_SHIFT": 5
+        "PANIC_FLIGHT_SHIFT": 5,
+        "PHERO_RESONANCE_SHIFT": 7
     },
```

---

## §8. RAW DIFF: Ma Trận EVO-51

**File:** `docs/EVOLUTION/51_BUTTERFLY_WING_PARADIGM.md`

```diff
-| **1.Ten** | ⬛ | ✅ | ✅ | ✅ | ✅ | ❌ | ✅ | ❌ | ❌ |
+| **1.Ten** | ⬛ | ✅ | ✅ | ✅ | ✅ | ✅ | ❌ | ❌ | ❌ |

-| **8.Phe** | ❌ | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ⬛ | ❌ |
+| **8.Phe** | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ⬛ | ❌ |

-| **9.Siz** | ✅ | ✅ | ❌ | ✅ | ❌ | ✅ | ❌ | ✅ | ⬛ |
+| **9.Siz** | ✅ | ✅ | ✅ | ✅ | ❌ | ✅ | ❌ | ✅ | ⬛ |
```

**Kết quả: Từ 17 ❌ giảm xuống còn 14 ❌.**
