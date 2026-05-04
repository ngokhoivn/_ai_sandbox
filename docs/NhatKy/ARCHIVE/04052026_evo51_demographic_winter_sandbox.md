# Sandbox: Mùa Đông Nhân Khẩu (Nhóm 3 EVO-51)

## 1. RAW DIFF: `samsara_matrix.json`
```diff
@@ -194,6 +194,9 @@
         "PANIC_FLIGHT_SHIFT": 5,
         "KINETIC_FRICTION_SHIFT": 3,
         "STRESS_EXCRETION_SHIFT": 3,
+        "GEN_DWARFISM_SHIFT": 6,
+        "GEN_FEED_PENALTY_SHIFT": 7,
+        "GEN_DENSITY_SHIFT": 7,
         "STRESS_EXCRETION_THRESHOLD": 128,
         "PHERO_RESONANCE_SHIFT": 7
     },
```

## 2. RAW DIFF: `citta/samsara_metabolism.hpp`
```diff
@@ -98,7 +98,11 @@
         int aging_tax = zen::matrix::physiology::AGING_TAX_MAX - citta_select(vitality > zen::matrix::physiology::AGING_TAX_MAX, zen::matrix::physiology::AGING_TAX_MAX, vitality);
 
         // [EVO-39] ② Stress (Density / 16)
-        int stress_tax = t6_density >> zen::matrix::physiology::DENSITY_STRESS_SHIFT;
+        // [M-12: Gen×Den] Ngưỡng Chịu Đựng Mật Độ (Population Ceiling)
+        // Thế hệ càng cao, càng nhạy cảm với sự chật chội.
+        int gen_density_penalty = gen >> zen::matrix::physiology::GEN_DENSITY_SHIFT;
+        int effective_density_shift = citta_max(1, (int)zen::matrix::physiology::DENSITY_STRESS_SHIFT - gen_density_penalty);
+        int stress_tax = t6_density >> effective_density_shift;
 
         // [EVO-39] ③ Scent (Bipolar & AIP₆ Depth Amplification)
         int raw_scent = kaya_cakkhu_get_scent(t6_sx, t6_sy);
@@ -165,8 +169,13 @@
         // ☀️ Mặt Trời: nạp = food >> EXCRETION_SHIFT (giữ nguyên công thức cũ)
         // 🌙 Mặt Trăng: nạp = food >> (EXCRETION_SHIFT + LUNAR_FEED_PENALTY) (chậm 4x)
         int solar_feed = food_only >> zen::matrix::physiology::EXCRETION_SHIFT;
         int lunar_feed = food_only >> (zen::matrix::physiology::EXCRETION_SHIFT
                        + zen::matrix::physiology::LUNAR_FEED_PENALTY);
-        int ojas_feed = citta_select(is_solar, solar_feed,
-                       citta_select(is_lunar, lunar_feed, 0));
+        int raw_ojas_feed = citta_select(is_solar, solar_feed,
+                            citta_select(is_lunar, lunar_feed, 0));
+        
+        // [M-11: Gen×Oja] Aging Metabolism (Chứng Chán Ăn Tuổi Già)
+        // Thế hệ càng cao, hấp thụ càng kém.
+        int aging_feed_penalty = gen >> zen::matrix::physiology::GEN_FEED_PENALTY_SHIFT;
+        int ojas_feed = raw_ojas_feed >> aging_feed_penalty;
 
         int effective_eat = citta_select(ojas_feed > effective_starve, ojas_feed, effective_starve);
@@ -322,12 +331,17 @@
 
         // [EVO-52] SIZE DYNAMICS (Phình to / Co rút theo Reserve)
         {
           int cur_sz = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
           cur_sz = citta_select(cur_sz < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_sz);
+          
+          // [M-10: Gen×Siz] Generational Dwarfism (Lùn hóa Đa Hệ)
+          // Thế hệ càng cao, trần kích thước càng giảm.
+          // Dùng lại biến `gen` từ dòng 92 (cùng scope, không bị ghi lại trong pipeline).
+          int effective_max_sz = citta_max((int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, 
+                                           (int)zen::matrix::physiology::CELL_RADIUS_MAX - (gen >> zen::matrix::physiology::GEN_DWARFISM_SHIFT));
+                                           
           int is_obese_grow = -(cur_reserve >= (int)zen::matrix::physiology::OBESITY_THRESHOLD);
           int is_starving_shrink = -(cur_reserve < (int)zen::matrix::physiology::HALF_RESERVE);
-          int grown = citta_clamp(cur_sz + 1, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, (int)zen::matrix::physiology::CELL_RADIUS_MAX);
-          int shrunk = citta_clamp(cur_sz - 1, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, (int)zen::matrix::physiology::CELL_RADIUS_MAX);
+          int grown = citta_clamp(cur_sz + 1, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, effective_max_sz);
+          int shrunk = citta_clamp(cur_sz - 1, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, effective_max_sz);
           int nxt_sz = citta_select(is_obese_grow, grown, citta_select(is_starving_shrink, shrunk, cur_sz));
           // nxt_sz cũng phải clamp lại một lần cuối phòng trường hợp cur_sz đang > effective_max_sz (khi cha mẹ to đẻ con lùn)
+          nxt_sz = citta_clamp(nxt_sz, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, effective_max_sz);
           zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE] = (zen::Byte)nxt_sz;
           kaya_alaya_set_radius(i, (unsigned char)nxt_sz);
         }
```
