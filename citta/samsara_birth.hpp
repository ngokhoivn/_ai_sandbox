// @dukkha: Máy chém Naraka bắt buộc khai báo nỗi đau.
#pragma once
#include "samsara_election.hpp"

namespace zen::samsara {
inline void phase_birth(int best_queen_idx) {
    // [AIP₅] ONG CHÚA SINH SẢN — 5+1 Trục (5 Sinh/Tử + 1 Duy Trì)
    // Thứ tự bất biến: S5 (Bầu Cử) → S3 (Growth/Pruning) → S1 (Birth)
    // ═══════════════════════════════════════════════════════════════
    // ═══════════════════════════════════════════════════════════════
    // [AIP₆] KIM TỰ THÁP TỰ LẬT — Fractal S5+S1 mọi tầng depth
    // Van Φ (5+1) lặp tại mỗi tầng. A40 = vũ khí đâm ngược.
    // Thứ tự: S5 (Bầu Cử) → S1 (Đẻ Con) tại mỗi depth, rồi S3 ở tầng 0.
    // ═══════════════════════════════════════════════════════════════
    {
      // [G1] Loop qua N segment roots
      int g1_aip6_seg_size = zen::genome::active_cell_count / zen::genome::active_segments;
      for (int g1_seg = 0; g1_seg < zen::genome::active_segments; ++g1_seg) {
      int queen_idx = g1_seg * g1_aip6_seg_size; // Đỉnh tháp segment này

      // [BYPASS_BRANCH] bounded 16 (viveka_gabhira max). Predictor ~100%.
      for (int d = 0; d < zen::genome::active_depth; ++d) {
        int first_child = queen_idx * zen::genome::active_fan_out + 1;
        int children_exist = (first_child < zen::genome::active_cell_count);

        // ── S5: BẦU CỬ TẦNG d ──
        unsigned long long *q_raw =
            (unsigned long long *)&zen::genome::mandala_grid[queen_idx];
        unsigned long long q_or = 0;
        for (unsigned int k = 0;
             k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
             ++k) {
          q_or |= q_raw[k];
        }
        int q_d0 = (int)zen::genome::mandala_grid[queen_idx]
                       .indriya_drawers[zen::config::math::CAKSU_DRAWER_ID];
        int q_d4 = (int)zen::genome::mandala_grid[queen_idx]
                       .indriya_drawers[zen::config::math::KAYA_DRAWER_ID];
        int q_healing =
            citta_select(q_d0 > 0, q_d0, 0) + citta_select(q_d4 > 0, q_d4, 0);
        int q_dead = (q_or == 0);
        int q_weak = (q_healing < zen::config::math::HEALING_BIRTH_THRESHOLD);
        int election_trigger = (q_dead | q_weak) & children_exist;

        unsigned short best_score = 0;
        int best_idx = first_child;

        for (int c = 0; c < zen::genome::active_fan_out; ++c) {
          int ci = first_child + c;
          int valid = (ci < zen::genome::active_cell_count) & children_exist;
          ci = citta_select(valid, ci, 0);

          unsigned long long *cr =
              (unsigned long long *)&zen::genome::mandala_grid[ci];
          unsigned long long c_or = 0;
          for (unsigned int k = 0;
               k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
               ++k) {
            c_or |= cr[k];
          }
          int alive = (c_or != 0) & valid;

          // Q1: Lực Căng
          unsigned short q1 = 0;
          for (unsigned int a = 0; a < zen::config::math::AXIS_COUNT; ++a) {
            zen::Axis v = zen::genome::mandala_grid[ci].tensor_axes[a];
            int abs_v = citta_select(v > 0, (int)v, -(int)v);
            q1 += (unsigned short)abs_v;
          }
          q1 = (unsigned short)citta_select(q1 > zen::config::math::TENSION_MAX,
                                            zen::config::math::TENSION_MAX,
                                            (int)q1);
          // Q2: Sức sống
          unsigned short q2 =
              zen::config::math::VOID_FILLED -
              zen::genome::mandala_grid[ci]
                  .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
          // Q3: Sẹo (Royal Jelly = Dao đâm ngược A40)
          unsigned short q3 = zen::genome::mandala_grid[ci].shunyata_void[1];
          // Q4: Quần thể
          unsigned short active_p = 0;
          for (unsigned int p = 0; p < zen::config::math::INVARIANT_PILLARS;
               ++p) {
            active_p +=
                (zen::genome::mandala_grid[ci].invariant_pillars[p] > 0);
          }
          unsigned short q4 =
              (active_p * zen::config::math::VOID_FILLED) /
              citta_void_padding_i32((int)zen::config::math::INVARIANT_PILLARS);
          // Q5: Điểm Nổ
          unsigned short q5 =
              zen::genome::mandala_grid[ci]
                  .shunyata_void[zen::config::math::VOID_OFFSET_GEN];

          unsigned short score = (q1 + q2 + q3 + q4 + q5) * alive;
          int is_better = (score > best_score) & alive;
          best_score = (unsigned short)citta_select(is_better, (int)score,
                                                    (int)best_score);
          best_idx = citta_select(is_better, ci, best_idx);
        }

        // SWAP DNA branchless
        int do_swap = election_trigger & (best_score > 0);
        unsigned long long *old_q =
            (unsigned long long *)&zen::genome::mandala_grid[queen_idx];
        unsigned long long *heir =
            (unsigned long long *)&zen::genome::mandala_grid[best_idx];
        for (unsigned int k = 0;
             k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
             ++k) {
          unsigned long long so = old_q[k];
          unsigned long long sh = heir[k];
          old_q[k] = citta_select_ull(do_swap, sh, old_q[k]);
          heir[k] = citta_select_ull(do_swap, so, heir[k]);
        }
        
        void (*swap_fns[2])(int, int) = {kaya_cakkhu_noop_spawn, kaya_cakkhu_swap_coords};
        swap_fns[do_swap & 1](queen_idx, best_idx);

        // ════════════════════════════════════════════════════════
        // [S2 — FRAGMENTATION] Queen nổ khi reserve = 255
        // Xả reserve → ép tension = 255 → death cascade tự phân phối
        // Axiom: A21 (255=4×63+3), A34 (4 hướng), A28 (con mới=0)
        // ════════════════════════════════════════════════════════
        {
          zen::Byte q_reserve =
              zen::genome::mandala_grid[queen_idx]
                  .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC];
          int frag_trigger = -(q_reserve >= zen::config::math::VOID_FILLED);
          int pop_ok = -(zen::genome::active_cell_count >
                         zen::config::math::ZENO_SCAR_FLOOR);
          int do_fragment = frag_trigger & pop_ok;

          // Xả reserve về 0
          zen::genome::mandala_grid[queen_idx]
              .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC] =
              (zen::Byte)citta_select(
                  do_fragment, 0,
                  (int)zen::genome::mandala_grid[queen_idx]
                      .shunyata_void
                          [zen::config::math::VOID_OFFSET_EPIGENETIC]);

          // Ép tension = VOID_FILLED → kích nổ ở tick sau
          zen::genome::mandala_grid[queen_idx]
              .shunyata_void[zen::config::math::VOID_OFFSET_TENSION] =
              (zen::Byte)citta_select(
                  do_fragment, zen::config::math::VOID_FILLED,
                  (int)zen::genome::mandala_grid[queen_idx]
                      .shunyata_void
                          [zen::config::math::VOID_OFFSET_TENSION]);
        }

        // ── S1: ĐẺ CON TẦNG d ──
        // Tính lại healing sau SWAP (Chúa mới có healing khác)
        q_d0 = (int)zen::genome::mandala_grid[queen_idx]
                   .indriya_drawers[zen::config::math::CAKSU_DRAWER_ID];
        q_d4 = (int)zen::genome::mandala_grid[queen_idx]
                   .indriya_drawers[zen::config::math::KAYA_DRAWER_ID];
        // [AIP7 Bugfix] Dùng Lực Căng (Tension) làm áp suất sinh thay vì Sẹo (Scar - void[1])
        // vì Queen không đi qua Phase 0.5 nên void[1] vĩnh viễn bằng 0.
        int q_tension = (int)zen::genome::mandala_grid[queen_idx]
                            .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];

        // [FIX-115] Dùng Reserve đại diện cho No Đủ thay vì CAKSU drawer dao động nhanh
        int q_reserve_b = (int)zen::genome::mandala_grid[queen_idx]
            .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC];
        int q_fed = (q_reserve_b > 0);
        
        q_healing = q_reserve_b + citta_select(q_d4 > 0, q_d4, 0);

        int q_can_birth =
            (q_healing >= zen::config::math::HEALING_BIRTH_THRESHOLD) &
            (q_tension >= zen::config::math::ZENO_SCAR_FLOOR) & q_fed &
            children_exist;

        // [AIP-QUEEN] Bắn trạng thái sinh sản thật xuống SHM
        kaya_cakkhu_set_queen(queen_idx, q_can_birth);

        // [INV-EARTH-032] Tước vương miện MỌI đứa con trước khi xét birth
        // Lý do: Tick trước con có thể là queen, tick này q_can_birth=0
        // nhưng is_queen vẫn = 1 trên SHM. Phải dọn sạch rồi đợi
        // vòng d+1 gọi set_queen() cho đứa thắng cử.
        for (int c = 0; c < zen::genome::active_fan_out; ++c) {
          int ci_clean = queen_idx * zen::genome::active_fan_out + 1 + c;
          int ci_valid = (ci_clean < zen::genome::active_cell_count) & children_exist;
          ci_clean = citta_select(ci_valid, ci_clean, 0);
          // Dispatch branchless: noop khi invalid, set_queen(0) khi valid
          void (*queen_reset[2])(int, int) = {kaya_cakkhu_noop_spawn, kaya_cakkhu_set_queen};
          queen_reset[ci_valid](ci_clean, 0);
        }

        for (int c = 0; c < zen::genome::active_fan_out; ++c) {
          int ci = first_child + c;
          int valid = (ci < zen::genome::active_cell_count) & children_exist;
          ci = citta_select(valid, ci, 0);

          unsigned long long *cr =
              (unsigned long long *)&zen::genome::mandala_grid[ci];
          unsigned long long c_or = 0;
          for (unsigned int k = 0;
               k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
               ++k) {
            c_or |= cr[k];
          }
          int womb_empty = (c_or == 0) & valid;
          int do_birth = womb_empty & q_can_birth;

          // [A28 — SINH TRẮNG] Con = Tánh Không (O₃₂). Zero-init tuyệt đối.
          // CHỈ thừa kế Generation counter để DNA ≠ 0 (được tính là ALIVE).
          // Sẹo = tổn thương từ trải nghiệm. Thai nhi chưa từng bị thương.
          // Ký ức quần thể nằm trong Không Gian (density + pheromone),
          // không trong DNA con. Evidence: 37_INTERCELLULAR_ALGEBRA.md §7
          zen::intercellular::birth_zero_init(ci, queen_idx, do_birth);

          // Queen xả túi thai kỳ (void[3]) sau khi sinh
          zen::genome::mandala_grid[queen_idx]
              .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC] =
              (zen::Byte)citta_select(
                  do_birth, 0,
                  zen::genome::mandala_grid[queen_idx].shunyata_void
                      [zen::config::math::VOID_OFFSET_EPIGENETIC]);
          // Chi phí sinh: A21 Bảo toàn — Giá Sinh = 63 = Giá Tử
          zen::intercellular::shockwave_tension(
              queen_idx, -zen::config::math::ZENO_SCAR_FLOOR, do_birth);
          // Đăng ký Density Map
          void (*spawn[2])(int, int) = {kaya_cakkhu_noop_spawn, kaya_cakkhu_spawn_child};
          spawn[do_birth](ci, queen_idx);
          void (*reg[2])(int) = {kaya_cakkhu_noop, kaya_cakkhu_register};
          reg[do_birth](ci);
          // Chỉ sinh 1 con/tick/tầng (Anti-Sốc Phản Vệ)
          q_can_birth = q_can_birth & (!do_birth);
        }

        // Đi sâu: Queen tầng tiếp = winner
        queen_idx = citta_select(children_exist, best_idx, queen_idx);
      }
    } // end g1_seg loop
    }


}
} // namespace zen::samsara
