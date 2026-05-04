# Sandbox: Stampede (Nhóm 1 EVO-51)

## 1. RAW DIFF: `samsara_matrix.json`
```diff
@@ -194,6 +194,9 @@
         "SCENT_DEATH_MASK": 128,
         "SCENT_INTEN_MASK": 127,
         "PANIC_FLIGHT_SHIFT": 5,
+        "KINETIC_FRICTION_SHIFT": 3,
+        "STRESS_EXCRETION_SHIFT": 3,
+        "STRESS_EXCRETION_THRESHOLD": 128,
         "PHERO_RESONANCE_SHIFT": 7
     },
     "DEBUG": {
```

## 2. RAW DIFF: `citta/formula_registry.hpp`
```diff
@@ -100,6 +100,19 @@
   return is_invalid * (default_damage + extra_dmg);
 }
 
+// #M-8: [6.Vel × 1.Ten] Kinetic Friction (Ma sát động năng)
+// Vận tốc cao xé rách không gian, tạo ra lực căng ma sát.
+static inline int32_t citta_formula_kinetic_friction(int32_t internal_force, int32_t shift) {
+    return internal_force >> shift;
+}
+
+// #M-9: [1.Ten × 8.Phe] Stress Excretion (Rỉ máu hoảng loạn)
+// Căng thẳng tột độ khiến tế bào bài tiết ra mùi cảnh báo (Necromone)
+static inline int32_t citta_formula_stress_excretion(int32_t tension, int32_t threshold, int32_t shift, int32_t death_mask, int32_t inten_mask) {
+    int32_t is_stressed = -(tension > threshold);
+    int32_t stress_scent = (tension >> shift) & inten_mask;
+    return (death_mask | stress_scent) & is_stressed;
+}
+
 // =====================================================================
 // RUPA SAC UAN (SẮC UẨN - RGB FORMULAS) (#1 - #10)
 // =====================================================================
```

## 3. RAW DIFF: `citta/samsara_metabolism.hpp`
```diff
@@ -211,21 +211,28 @@
       {
         int cur_res = (int)zen::genome::current_dna
             .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
         int excretion = citta_formula_excretion_pheromone(
             cur_res, zen::matrix::physiology::EXCRETION_SHIFT,
             zen::matrix::physiology::SCENT_INTEN_MASK);
             
+        // [M-9: Ten×Phe] Stress Excretion (Rỉ máu hoảng loạn)
+        int cur_tension = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
+        int stress_scent = citta_formula_stress_excretion(
+            cur_tension, zen::matrix::physiology::STRESS_EXCRETION_THRESHOLD,
+            zen::matrix::physiology::STRESS_EXCRETION_SHIFT,
+            zen::matrix::physiology::SCENT_DEATH_MASK,
+            zen::matrix::physiology::SCENT_INTEN_MASK);
+            
+        // Mix: Mùi máu (stress_scent) ghi đè mùi thức ăn (excretion)
+        int mixed_scent = citta_select(stress_scent > 0, stress_scent, excretion);
+
         // [M-2: Siz×Phe] Kích thước khuếch đại mùi bài tiết
         int cur_radius = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
-        excretion = citta_formula_giant_phero(excretion, cur_radius,
-            (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT);
-        // Chi phí bài tiết: tốn reserve
-        int exc_cost = excretion >> zen::matrix::physiology::EXCRETION_COST_SHIFT;
+        int intensity = mixed_scent & zen::matrix::physiology::SCENT_INTEN_MASK;
+        int polarity = mixed_scent & zen::matrix::physiology::SCENT_DEATH_MASK;
+        int amplified = citta_formula_giant_phero(intensity, cur_radius, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT);
+        int final_scent = polarity | (amplified & zen::matrix::physiology::SCENT_INTEN_MASK);
+
+        // Chi phí bài tiết: tốn reserve (nhưng rỉ máu do stress thì không tốn reserve)
+        int is_trail = -(stress_scent == 0);
+        int exc_cost = (excretion >> zen::matrix::physiology::EXCRETION_COST_SHIFT) & is_trail;
         int res_after = citta_clamp(cur_res - exc_cost, 0,
             (int)zen::matrix::topology::VOID_FILLED);
         zen::genome::current_dna
             .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
             (zen::Byte)res_after;
-        // Xịt mùi trail (bit7=0) lên scent_map
-        kaya_kamma_set_scent(i, (unsigned char)excretion);
+        // Xịt mùi (máu hoặc trail) lên scent_map
+        kaya_kamma_set_scent(i, (unsigned char)final_scent);
       }
@@ -284,7 +291,11 @@
             (int)zen::matrix::physiology::PANIC_FLIGHT_SHIFT);
         int internal_force = flight_boost + (sin_speed << 1) + (mig_boost << 1);
+
+        // [M-8: Vel×Ten] Kinetic Friction (Ma sát động năng)
+        int kinetic_friction = citta_formula_kinetic_friction(internal_force, zen::matrix::physiology::KINETIC_FRICTION_SHIFT);
+        zen::genome::dna_punish_tension(kinetic_friction);
+
         kaya_alaya_set_mass(i, (short)internal_force);
```

