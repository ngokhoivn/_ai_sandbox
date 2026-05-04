# Sandbox: Quang Hợp (Nhóm 2 EVO-51)

## 1. RAW DIFF: `samsara_matrix.json`
```diff
@@ -204,6 +204,7 @@
         "GEN_DENSITY_SHIFT": 7,
         "STRESS_EXCRETION_THRESHOLD": 128,
         "PHERO_RESONANCE_SHIFT": 7,
+        "OJAS_CALM_SHIFT": 4
     },
```

## 2. RAW DIFF: `citta/samsara_metabolism.hpp`

### 2a. M-13 [7.Oja × 1.Ten] — Quang Hợp An Thần
Tiêm SAU dòng `int ojas_feed = raw_ojas_feed >> aging_feed_penalty;` (dòng ~180)
```diff
@@ -180,6 +180,11 @@
         int aging_feed_penalty = gen >> zen::matrix::physiology::GEN_FEED_PENALTY_SHIFT;
         int ojas_feed = raw_ojas_feed >> aging_feed_penalty;
         
+        // [M-13: Oja×Ten] Quang Hợp An Thần (Photosynthesis Calming)
+        // Đứng trong ánh sáng và ăn no → căng thẳng xoa dịu.
+        int calm_amount = (ojas_feed >> zen::matrix::physiology::OJAS_CALM_SHIFT) & is_feeding;
+        zen::genome::dna_punish_tension(-calm_amount);
+        
         // [EVO-41 §4] BƯỚC 3: GHI SỔ NỢ/CÓ VÀO DẠ DÀY (Reserve Record)
```

### 2b. M-15 [7.Oja × 3.Sca] — Quang Hợp Chữa Lành
Tiêm SAU dòng ghi reserve vào DNA (dòng ~192), TRƯỚC Obesity Gate
```diff
@@ -192,6 +197,13 @@
         zen::genome::current_dna
             .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] = (zen::Byte)nxt_r;
 
+        // [M-15: Oja×Sca] Quang Hợp Chữa Lành (Photosynthesis Healing)
+        // Đứng trong ánh sáng và no bụng → vết thương từ từ lành.
+        // do_heal = -1 khi cả 2 điều kiện thỏa → scar - 1. Ngược lại → 0.
+        int cur_scar = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR];
+        int is_well_fed = -(nxt_r >= (int)zen::matrix::physiology::HALF_RESERVE);
+        int do_heal = is_feeding & is_well_fed;
+        int healed_scar = citta_clamp(cur_scar + do_heal, 0, (int)zen::matrix::topology::VOID_FILLED);
+        zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR] = (zen::Byte)healed_scar;
+
         // [EVO-39] ⑦ T7 — Obesity Gate (Béo phì = Nổ tức thì)
```
