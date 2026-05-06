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
      // [S3v2] Tìm Queen mạnh nhất (Phase Space C5) bằng chained argmax
      best_queen_idx = 1; // KHÔNG shadow biến global, khởi tạo bằng 1 (bỏ qua Cell 0)
      int best_score = -1;
      
      // [EVO-14 §FOSSIL] A47 Void Padding
      int safe_segments = zen::genome::active_segments + (zen::genome::active_segments == 0);
      int seg_size = zen::genome::active_cell_count / safe_segments;
      int safe_seg = citta_select(seg_size > 0, seg_size, 1);
      
      // Quét segment roots: 0, seg_size, 2*seg_size, ...
      for (int i_q = 0; i_q < zen::genome::active_cell_count; i_q += safe_seg) {
        int q = citta_select(i_q == 0, 1, i_q); // Bỏ qua 0 (Khả Hãn), chọn 1 làm root
        auto& cell = zen::genome::mandala_grid[q];
        
        // Q1 (Tension): Σ|axes[i]|
        int q1_raw = 0;
        for (int i = 0; i < zen::matrix::topology::AXIS_COUNT; ++i) {
            int ax = (int)cell.tensor_axes[i];
            q1_raw += citta_select(ax > 0, ax, -ax);
        }
        int q1_tension = citta_select(q1_raw > zen::matrix::topology::VOID_FILLED, zen::matrix::topology::VOID_FILLED, q1_raw);
        
        // Q2 (Ojas): VOID_FILLED - void[TENSION]
        int void_tension = (int)cell.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
        int q2_ojas = zen::matrix::topology::VOID_FILLED - void_tension;
        
        // Q3 (Scar): apoptosis scar = void[1]
        int q3_scar = (int)cell.shunyata_void[1];
        
        // Q4 (Population): active(pillars) × 255 / PILLARS
        int active_pillars = 0;
        for (int p = 0; p < zen::matrix::topology::INVARIANT_PILLARS; ++p) {
            active_pillars += -(cell.invariant_pillars[p] > 0);
        }
        int q4_pop = (active_pillars * zen::matrix::topology::VOID_FILLED) / zen::matrix::topology::INVARIANT_PILLARS;
        
        // Q5 (t_c): void[GEN]
        int q5_tc = (int)cell.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
        
        int q_score = citta_formula_election_score(q1_tension, q2_ojas, q3_scar, q4_pop, q5_tc);
        
        int is_better = -(q_score > best_score);
        best_score = citta_select(is_better, q_score, best_score);
        best_queen_idx = citta_select(is_better, q, best_queen_idx);
      }

      zen::Byte q_tension = zen::genome::mandala_grid[best_queen_idx]
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
      zen::Byte q_reserve = zen::genome::mandala_grid[best_queen_idx]
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
      int q_gen = zen::genome::mandala_grid[best_queen_idx]
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
      int pop_viable = -(zen::genome::active_cell_count >
                         zen::matrix::physiology::ZENO_SCAR_FLOOR);
      int tension_safe =
          -(q_tension < zen::matrix::physiology::ZENO_SCAR_FLOOR);
      int queen_alive = -(q_gen > 0);
      int do_swap = pop_viable & tension_safe & queen_alive;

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
