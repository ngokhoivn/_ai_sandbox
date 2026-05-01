// @dukkha: Máy chém Naraka bắt buộc khai báo nỗi đau.
#pragma once
#include "samsara_io.hpp"

namespace zen::samsara {
inline void phase_election(int &best_queen_idx, int &best_scar, unsigned long long start_tick, int explode_count) {
    // [S3v2 — BẢN LƯU KẺ MẠNH NHẤT] Ghi DNA Queen có scar cao nhất
    // Chuyển từ "Di chúc kẻ chết (Cell 0)" sang "Bản lưu kẻ mạnh nhất"
    // Quét N segment roots, tìm Queen có void[1] (scar) max
    // Axiom: A41 (argmax branchless), A49 (giảm syscall),
    //        A28 (reboot = entity mới), A33 (function pointer array)
    // ════════════════════════════════════════════════════════
    {
      // [S3v2] Tìm Queen mạnh nhất (scar cao nhất) bằng chained argmax
      int best_queen_idx = 0;
      int best_scar = (int)zen::genome::mandala_grid[0]
          .shunyata_void[1];
      // Quét segment roots: 0, seg_size, 2*seg_size, ...
      // Với single-Queen: seg_size = active_cell_count → loop 0 lần → Cell 0
      // Khi G1 merge: seg_size = active_cell_count / N_queens
      // [G1] seg_size chia đều cho số segments
      int seg_size = zen::genome::active_cell_count / zen::genome::active_segments;
      for (int q = seg_size; q < zen::genome::active_cell_count; q += seg_size) {
        int q_scar = (int)zen::genome::mandala_grid[q].shunyata_void[1];
        int is_better = -(q_scar > best_scar);
        best_scar = citta_select(is_better, q_scar, best_scar);
        best_queen_idx = citta_select(is_better, q, best_queen_idx);
      }

      zen::Byte q_tension = zen::genome::mandala_grid[best_queen_idx]
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
      zen::Byte q_reserve = zen::genome::mandala_grid[best_queen_idx]
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
      int pop_viable = -(zen::genome::active_cell_count >
                         zen::matrix::physiology::ZENO_SCAR_FLOOR);
      int tension_safe =
          -(q_tension < zen::matrix::physiology::ZENO_SCAR_FLOOR);
      int reserve_safe =
          -(q_reserve < (zen::matrix::topology::VOID_FILLED -
                         zen::matrix::topology::INVARIANT_PILLARS));
      int do_swap = pop_viable & tension_safe & reserve_safe;

      // Always allow auto-save every 1000 ticks to prevent data loss on sudden kills
      zen::medulla::do_metabolism_heartbeat();

      // Only swap current_dna if it's a stable state
      unsigned long long *curr_raw = (unsigned long long *)&zen::genome::current_dna;
      unsigned long long *best_raw = (unsigned long long *)&zen::genome::mandala_grid[best_queen_idx];
      for (unsigned int k = 0; k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE / sizeof(unsigned long long)); ++k) {
          curr_raw[k] = citta_select_ull(do_swap, best_raw[k], curr_raw[k]);
      }
    }
    static unsigned long long prev_z_avg = 0;

    // ════════════════════════════════════════════════════════
    // [S4 — t_c THERMOMETER] Đo nhiệt độ tiến hóa (v2)
    // t_c = explode_count / rdtsc_delta (fixed-point Q8)
    // Axiom: A40 (nén thời gian), A33 (citta_select, no ? :)
    // ════════════════════════════════════════════════════════

    unsigned long long end_tick = citta_rdtsc();
    unsigned long long dt_raw = end_tick - start_tick;
    unsigned long long time_mask =
        -(unsigned long long)(end_tick >= start_tick);
    unsigned long long dt_real = dt_raw & time_mask;
    dt_real = citta_select_ull(dt_real == 0, 1, dt_real); // A47: Void Padding

    // [S4] t_c = explode_count / dt_real (fixed-point Q8)
    unsigned long long safe_div =
        citta_select_ull(dt_real > 0, dt_real, 1);
    unsigned long long t_c_q8 =
        (((unsigned long long)explode_count) << zen::matrix::system::Q8_SHIFT) /
        safe_div;
    (void)t_c_q8; // Telemetry — sẵn sàng cho Election Q5 hoặc STDOUT

    // [5] PHƯƠNG TRÌNH NÉN PHA t_c (A40) & TỰ HOẠI CHI (A50)
    unsigned long long total_z = 0;
    for (int i = 0; i < zen::genome::active_cell_count; ++i) {
      total_z += zen::genome::mandala_grid[i].shunyata_void[1];
    }

    unsigned long long z_avg =
        (total_z << zen::matrix::system::Q16_SHIFT) /
        citta_void_padding_ull(zen::genome::active_cell_count);
    unsigned long long dz =
        citta_select_ull(z_avg >= prev_z_avg, z_avg - prev_z_avg, 0);
    prev_z_avg = z_avg;

    unsigned long long safe_dz =
        citta_void_padding_ull(dz); // A47: chống bùng nổ epoch đầu
    unsigned long long t_c =
        (safe_dz << zen::matrix::system::Q16_SHIFT) / dt_real;

    // ═══════════════════════════════════════════════════════════════

}
} // namespace zen::samsara
