# Nhật Ký: EVO-62 - RELATIVISTIC METABOLISM (Thuyết Tương Đối Sinh Học)
**Ngày:** 05/05/2026
**Trạng thái:** 🟢 MERGED (Đã lấp mã và qua kiểm toán AGNI)

## 1. Chứng Cứ Hộc Máu (AGNI Output)
Luật `RelativisticMetabolismGate (INV-CORE-126)` đã được đặt vào Naraka để ép buộc kiến trúc phải bẻ cong Không-Thời gian. Máy chém đã hạ:
```text
  💀 [INV-CORE-126|HOẠI TỬ] citta/samsara_metabolism.hpp:0
     -> [EVO-62] VỎ BỌC TĨNH! Tế bào chưa biết tự lành khi no và tự xé màng khi hoảng loạn.
```

## 2. Mã Nguồn Giải Phẫu (RAW DIFF)

### Diff 1: `samsara_matrix.json`
Thêm 2 mỏ neo tĩnh để làm cơ sở cho sự tịnh tiến tương đối tính.

```diff
     "KINETIC_FRICTION_SHIFT": 1,
     "KINETIC_METABOLIC_SHIFT": 3,
     "CRASH_DAMAGE_SHIFT": 4,
+    "NATURAL_HEALING_BASE_SHIFT": 8,
+    "SELF_MUTILATION_BASE_SHIFT": 8,
     
     "SCENT_PHASE_MASK": 1,
```

### Diff 2: `citta/formula_registry.hpp`
Cấy 2 Primitive O(1) nhận trực tiếp Lực uốn cong của Sóng Cuộc Đời (`life_wave`):

```diff
+// [2.Res × 3.Sca] Tự Chữa Lành (Natural Healing)
+// (4 - life_wave): Sóng thấp (life_wave=0) -> Shift nhỏ -> Lành siêu tốc (Wolverine).
+static inline int32_t citta_formula_natural_healing(int32_t reserve, int32_t life_wave, int32_t base_shift) {
+    int32_t shift = base_shift - (4 - life_wave);
+    shift = citta_clamp(shift, 0, 31);
+    return reserve >> shift;
+}
+
+// [1.Ten × 3.Sca] Rối Loạn Tự Hoại (Self Mutilation)
+// life_wave cao (life_wave=4) -> Shift nhỏ -> Hoảng loạn xé rách màng siêu tốc.
+static inline int32_t citta_formula_self_mutilation(int32_t tension, int32_t life_wave, int32_t base_shift) {
+    int32_t shift = base_shift - life_wave;
+    shift = citta_clamp(shift, 0, 31);
+    return tension >> shift;
+}
```

### Diff 3: `citta/samsara_metabolism.hpp`
Đan chéo trục Thời gian (Gen) và Giới tính (Chirality) vào tương tác Nội Lực (Ten, Res).

```diff
       // Đọc Tension và Scar hiện tại để tính thuế Tâm lý học
       int cur_t = zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
       int cur_scar = zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR];
       int tension_tax = cur_t >> zen::matrix::physiology::TENSION_METABOLIC_SHIFT;
       int trauma_tax = cur_scar >> zen::matrix::physiology::TRAUMA_METABOLIC_SHIFT;
 
+      // [EVO-62] Thuyết Tương Đối Sinh Học (Relativistic Metabolism)
+      int life_wave = citta_relaxation_wave_shift(gen, chirality);
+      
+      // [2.Res × 3.Sca] Tự chữa lành: Sóng thấp -> Chữa lành siêu tốc
+      int natural_healing = citta_formula_natural_healing(
+          (int)reserve, life_wave, zen::matrix::physiology::NATURAL_HEALING_BASE_SHIFT);
+      
+      // [1.Ten × 3.Sca] Tự hoại: Sóng cao -> Xé rách màng siêu tốc
+      int self_mutilation = citta_formula_self_mutilation(
+          cur_t, life_wave, zen::matrix::physiology::SELF_MUTILATION_BASE_SHIFT);
+
       // [EVO-55 P3: 4.Den×1.Ten & 4.Den×3.Sca] Áp Lực Không Gian
       // Mật độ láng giềng (0..8) tạo ra Lực Hoảng Loạn (Tension) và Sát thương Vật lý (Scar).
       // 1. Ngột Ngạt (Crowding Panic)
       int crowding_panic = t6_density << zen::matrix::physiology::DENSITY_PANIC_SHIFT;
       zen::genome::dna_punish_tension(crowding_panic);
       
-      // 2. Giẫm Đạp (Crushing Damage)
-      int crush_damage = t6_density >> zen::matrix::physiology::DENSITY_CRUSH_SHIFT;
-      cur_scar = citta_clamp(cur_scar + crush_damage, 0, (int)zen::matrix::topology::VOID_FILLED);
-      zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR] = (zen::Byte)cur_scar;
+      // 2. Cân bằng động lực học Sẹo (Scar Dynamics): +Crush +Mutilation -Healing
+      int crush_damage = t6_density >> zen::matrix::physiology::DENSITY_CRUSH_SHIFT;
+      int net_scar_delta = crush_damage + self_mutilation - natural_healing;
+      cur_scar = citta_clamp(cur_scar + net_scar_delta, 0, (int)zen::matrix::topology::VOID_FILLED);
+      zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR] = (zen::Byte)cur_scar;
```
