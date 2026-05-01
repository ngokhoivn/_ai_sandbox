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
             k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE / sizeof(unsigned long long));
             ++k) {
          q_or |= q_raw[k];
        }
        int q_d0 = (int)zen::genome::mandala_grid[queen_idx]
                       .indriya_drawers[zen::matrix::topology::CAKSU_DRAWER_ID];
        int q_d4 = (int)zen::genome::mandala_grid[queen_idx]
                       .indriya_drawers[zen::matrix::topology::KAYA_DRAWER_ID];
        int q_healing =
            citta_select(q_d0 > 0, q_d0, 0) + citta_select(q_d4 > 0, q_d4, 0);
        int q_dead = (q_or == 0);
        int q_weak = (q_healing < zen::matrix::physiology::HEALING_BIRTH_THRESHOLD);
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
               k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE / sizeof(unsigned long long));
               ++k) {
            c_or |= cr[k];
          }
          int alive = (c_or != 0) & valid;

          // ════════════════════════════════════════════════════════
          // [OUROBOROS ELECTION] Bầu Cử Vật Lý
          // Tước bỏ quyền Toàn Tri (đọc DNA nội tại Q1->Q5) của Ong Chúa.
          // Bầu cử giờ đây hoàn toàn mù quáng, dóng xuống bản đồ Không gian (SHM).
          // Áp suất = Mật độ (Cắn đuôi) + Mồi Xanh (Ojas) + Mồi Xanh Dương (Pheromone).
          // Axiom: A34 (Locality), A33 (Nhất Niệm Vô Phân).
          // ════════════════════════════════════════════════════════
          unsigned short cx = 0, cy = 0;
          kaya_alaya_get_coords(ci, &cx, &cy);
          int val_ojas = kaya_cakkhu_get_ojas(cx, cy);
          int val_phero = kaya_cakkhu_get_phero(cx, cy);
          int density = kaya_alaya_get_density(cx, cy);
          int pressure = citta_formula_election_score(density, val_ojas, val_phero);
          unsigned short score = (unsigned short)(citta_select(pressure > 0, pressure, 0)) * alive;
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
             k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE / sizeof(unsigned long long));
             ++k) {
          unsigned long long so = old_q[k];
          unsigned long long sh = heir[k];
          old_q[k] = citta_select_ull(do_swap, sh, old_q[k]);
          heir[k] = citta_select_ull(do_swap, so, heir[k]);
        }
        // [LỖI ĐÃ SỬA] Xóa lệnh gọi kaya_cakkhu_swap_coords(queen_idx, best_idx).
        // Chỉ hoán đổi Linh hồn (DNA), không hoán đổi Thể xác (Tọa độ vật lý).
        // Thể xác của đứa con sẽ trở thành vật chứa mới cho Nữ hoàng!

        // ════════════════════════════════════════════════════════
        // [S2 — FRAGMENTATION] Queen nổ khi reserve = 255
        // Xả reserve → ép tension = 255 → death cascade tự phân phối
        // Axiom: A21 (255=4×63+3), A34 (4 hướng), A28 (con mới=0)
        // ════════════════════════════════════════════════════════
        {
          zen::Byte q_reserve =
              zen::genome::mandala_grid[queen_idx]
                  .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
          int frag_trigger = -(q_reserve >= zen::matrix::topology::VOID_FILLED);
          int pop_ok = -(zen::genome::active_cell_count >
                         zen::matrix::physiology::ZENO_SCAR_FLOOR);
          int do_fragment = frag_trigger & pop_ok;

          // Xả reserve về 0
          zen::genome::mandala_grid[queen_idx]
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
              (zen::Byte)citta_select(
                  do_fragment, 0,
                  (int)zen::genome::mandala_grid[queen_idx]
                      .shunyata_void
                          [zen::matrix::topology::VOID_OFFSET_EPIGENETIC]);

          // Ép tension = VOID_FILLED → kích nổ ở tick sau
          zen::genome::mandala_grid[queen_idx]
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] =
              (zen::Byte)citta_select(
                  do_fragment, zen::matrix::topology::VOID_FILLED,
                  (int)zen::genome::mandala_grid[queen_idx]
                      .shunyata_void
                          [zen::matrix::topology::VOID_OFFSET_TENSION]);
        }

        // ── S1: ĐẺ CON TẦNG d ──
        // Tính lại healing sau SWAP (Chúa mới có healing khác)
        q_d0 = (int)zen::genome::mandala_grid[queen_idx]
                   .indriya_drawers[zen::matrix::topology::CAKSU_DRAWER_ID];
        q_d4 = (int)zen::genome::mandala_grid[queen_idx]
                   .indriya_drawers[zen::matrix::topology::KAYA_DRAWER_ID];
        // [AIP7 Bugfix] Dùng Lực Căng (Tension) làm áp suất sinh thay vì Sẹo (Scar - void[1])
        // vì Queen không đi qua Phase 0.5 nên void[1] vĩnh viễn bằng 0.
        int q_tension = (int)zen::genome::mandala_grid[queen_idx]
                            .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];

        // [FIX-115] Dùng Reserve đại diện cho No Đủ thay vì CAKSU drawer dao động nhanh
        int q_reserve_b = (int)zen::genome::mandala_grid[queen_idx]
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
        
        q_healing = q_reserve_b + citta_select(q_d4 > 0, q_d4, 0);

        // [PB-5] PHANH MẬT ĐỘ & THỨC ĂN
        unsigned short q_cx = 0, q_cy = 0;
        kaya_alaya_get_coords(queen_idx, &q_cx, &q_cy);
        int q_ojas = kaya_cakkhu_get_ojas(q_cx, q_cy);
        
        int local_density = kaya_alaya_get_density((int)q_cx, (int)q_cy);
        int q_birth_timer = (int)zen::genome::mandala_grid[queen_idx]
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER];
        
        // [PB-7] Đọc necromone tại vị trí Queen
        int q_necromone = kaya_cakkhu_get_scent(q_cx, q_cy);
        int necro_val = citta_formula_bipolar_scent(
            q_necromone, zen::matrix::physiology::SCENT_DEATH_MASK,
            zen::matrix::physiology::SCENT_INTEN_MASK);
        int abs_necro = citta_select(necro_val < 0, -necro_val, 0);
        
        // Gọi SSOT Formula Registry v2
        int birth_gate_ok = citta_formula_birth_gate_v2(
            q_birth_timer, q_reserve_b, q_ojas, local_density, abs_necro,
            zen::matrix::physiology::HALF_RESERVE,
            zen::matrix::physiology::BIRTH_DENSITY_MAX,
            zen::matrix::physiology::NECROMONE_BIRTH_BLOCK);

        int q_can_birth =
            (q_healing >= zen::matrix::physiology::HEALING_BIRTH_THRESHOLD) &
            (q_tension >= zen::matrix::physiology::ZENO_SCAR_FLOOR) & 
            birth_gate_ok & children_exist;

        // [AIP-QUEEN] Bắn trạng thái sinh sản thật xuống SHM
        kaya_alaya_set_queen(queen_idx, q_can_birth);

        for (int c = 0; c < zen::genome::active_fan_out; ++c) {
          int ci = first_child + c;
          int valid = (ci < zen::genome::active_cell_count) & children_exist;
          ci = citta_select(valid, ci, 0);

          unsigned long long *cr =
              (unsigned long long *)&zen::genome::mandala_grid[ci];
          unsigned long long c_or = 0;
          for (unsigned int k = 0;
               k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE / sizeof(unsigned long long));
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
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
              (zen::Byte)citta_select(
                  do_birth, 0,
                  zen::genome::mandala_grid[queen_idx].shunyata_void
                      [zen::matrix::topology::VOID_OFFSET_EPIGENETIC]);
          // Chi phí sinh: A21 Bảo toàn — Giá Sinh = 63 = Giá Tử
          zen::intercellular::shockwave_tension(
              queen_idx, -zen::matrix::physiology::ZENO_SCAR_FLOOR, do_birth);
          // Đăng ký Density Map
          void (*spawn[2])(int, int) = {kaya_cakkhu_noop_spawn, kaya_alaya_spawn_child};
          spawn[do_birth](ci, queen_idx);
          void (*reg[2])(int) = {kaya_cakkhu_noop, kaya_alaya_register};
          reg[do_birth](ci);
          // Chỉ sinh 1 con/tick/tầng (Anti-Sốc Phản Vệ)
          q_can_birth = q_can_birth & (!do_birth);
          // [PB-7] Reset birth_timer của Mẹ khi đẻ (Cell Cycle re-enter G1)
          zen::genome::mandala_grid[queen_idx]
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER] =
              (zen::Byte)citta_select(do_birth,
                  zen::matrix::physiology::GESTATION_TICKS,
                  (int)zen::genome::mandala_grid[queen_idx]
                      .shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER]);
        }

        // Đi sâu: Queen tầng tiếp = winner
        queen_idx = citta_select(children_exist, best_idx, queen_idx);
      }
    } // end g1_seg loop
    }


}
} // namespace zen::samsara
