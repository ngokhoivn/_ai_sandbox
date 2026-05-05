# Nhật Ký: EVO-55 Phase 4 - Kinetic Taxes (Triệt tiêu Động cơ vĩnh cửu)
**Ngày:** 05/05/2026
**Trạng thái:** 🟢 MERGED (Đã lấp mã và qua kiểm toán AGNI)

## 1. Chứng Cứ Hộc Máu (AGNI Output)
Em đã thêm Luật `PerpetualMotionGate (INV-CORE-125)` vào `ditthogha.py`. Máy chém Naraka đã hạ lệnh tử hình:
```text
  💀 [INV-CORE-125|HOẠI TỬ] citta/samsara_metabolism.hpp:0
     -> [EVO-55] ĐỘNG CƠ VĨNH CỬU DETECTED! Tế bào di chuyển nhưng không tiêu hao Reserve. Bắt buộc đánh thuế Động Năng!

  💀 [INV-CORE-125|HOẠI TỬ] citta/samsara_metabolism.hpp:0
     -> [EVO-55] VỎ BỌC BẤT TỬ DETECTED! Tế bào chạy với vận tốc cực đại nhưng không chịu Crash Damage (Sca).
```

## 2. Mã Nguồn Giải Phẫu (RAW DIFF)

### Diff 1: `samsara_matrix.json`
Thêm 2 hằng số điều hướng lượng tử (shift) vào mục `PHYSIOLOGY`.

```diff
     "MIGRATION_BOOST": 3,
     "KINETIC_FRICTION_SHIFT": 1,
+    "KINETIC_METABOLIC_SHIFT": 3,
+    "CRASH_DAMAGE_SHIFT": 4,
     
     "SCENT_PHASE_MASK": 1,
```

### Diff 2: `citta/formula_registry.hpp`
Cấy 2 Primitive O(1) để chuyển đổi Động Năng thành Thuế:

```diff
 // M-8: [6.Vel × 1.Ten] Kinetic Friction (Ma sát động năng)
 // Vận tốc cao xé rách không gian, tạo ra lực căng ma sát.
 static inline int32_t citta_formula_kinetic_friction(int32_t internal_force, int32_t shift) {
     return internal_force >> shift;
 }
 
+// [6.Vel × 2.Res] Kinetic Metabolic Tax (Thuế Động Năng)
+static inline int32_t citta_formula_kinetic_metabolism(int32_t internal_force, int32_t shift) {
+    return internal_force >> shift;
+}
+
+// [6.Vel × 3.Sca] Crash Damage (Va Đập Vật Lý)
+static inline int32_t citta_formula_crash_damage(int32_t internal_force, int32_t shift) {
+    return internal_force >> shift;
+}
+
 // M-9: [1.Ten × 8.Phe] Capillary Leak (Rỉ Máu Mao Mạch - Pha 3)
```

### Diff 3: `citta/samsara_metabolism.hpp`
Khóa đầu ra của `internal_force` bằng cách trừ máu và cộng sẹo tương ứng với vận tốc.

```diff
       int flight_boost = citta_formula_panic_flight(
           1,
           (int)zen::genome::current_dna
               .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION],
           (int)zen::matrix::topology::VOID_FILLED,
           zen::matrix::physiology::PANIC_FLIGHT_SHIFT);
       int internal_force = flight_boost + (sin_speed << 1) + (mig_boost << 1);
 
+      // [6.Vel × 2.Res] Kinetic Metabolic Tax (Thuế Động Năng)
+      int kinetic_tax = citta_formula_kinetic_metabolism(
+          internal_force, zen::matrix::physiology::KINETIC_METABOLIC_SHIFT);
+      cur_reserve = citta_clamp(cur_reserve - kinetic_tax, 0, (int)zen::matrix::topology::VOID_FILLED);
+      zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] = (zen::Byte)cur_reserve;
+
+      // [6.Vel × 3.Sca] Crash Damage (Va Đập Vật Lý)
+      int crash_damage = citta_formula_crash_damage(
+          internal_force, zen::matrix::physiology::CRASH_DAMAGE_SHIFT);
+      cur_scar = citta_clamp(cur_scar + crash_damage, 0, (int)zen::matrix::topology::VOID_FILLED);
+      zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR] = (zen::Byte)cur_scar;
+
       // [M-8: Vel×Ten] Kinetic Friction (Ma sát động năng)
       int kinetic_friction = citta_formula_kinetic_friction(
           internal_force, zen::matrix::physiology::KINETIC_FRICTION_SHIFT);
```
