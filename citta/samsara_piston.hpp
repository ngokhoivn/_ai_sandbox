// @dukkha: Máy chém Naraka bắt buộc khai báo nỗi đau.
#pragma once
#include "samsara_metabolism.hpp"

namespace zen::samsara {
inline void phase_piston() {
    // [PHASE 0.5 — PISTON] Sẹo Bimodal + Đẩy Excess (mỗi tick, mỗi cell)
    // ============================================================
    for (int pi = 1; pi < zen::genome::active_cell_count; ++pi) {
      unsigned long long *pi_dna =
          (unsigned long long *)&zen::genome::mandala_grid[pi];
      unsigned long long pi_or = 0;
      for (unsigned int pk = 0;
           pk < (zen::matrix::topology::CELL_ALIGNMENT_SIZE / sizeof(unsigned long long));
           ++pk) {
        pi_or |= pi_dna[pk];
      }
      int pi_alive = (pi_or != 0);

      int raw_scar = zen::genome::mandala_grid[pi].shunyata_void[1];
      int below_zeno = (raw_scar < zen::matrix::physiology::ZENO_SCAR_FLOOR);

      // Excess = phần tràn trên ZENO (0 nếu dưới ngưỡng)
      int excess = citta_select(below_zeno, 0,
                                raw_scar - zen::matrix::physiology::ZENO_SCAR_FLOOR);
      int push_a = excess / zen::matrix::topology::PISTON_FACTOR; // Hướng A: Tensor
      // Hướng B: push_a (Pheromone) — TẠM HOÃN
      int push_c =
          excess /
          zen::matrix::topology::PISTON_FACTOR; // Hướng C: Epigenetic reserve

      // Bimodal: xóa (0) hoặc ghim trần (63)
      zen::genome::mandala_grid[pi].shunyata_void[1] = (zen::Byte)citta_select(
          pi_alive,
          citta_select(below_zeno, 0, zen::matrix::physiology::ZENO_SCAR_FLOOR), 0);

      // HƯỚNG A: excess/3 → tensor_axes[6] (Van Tim Manas↔Śūnyatā)
      int cur_ax6 = (int)zen::genome::mandala_grid[pi]
                        .tensor_axes[zen::matrix::topology::AXIS_ID_6];
      int next_ax6 = cur_ax6 + citta_select(pi_alive, push_a, 0);
      zen::genome::mandala_grid[pi].tensor_axes[zen::matrix::topology::AXIS_ID_6] =
          (zen::Axis)citta_select(
              next_ax6 > zen::matrix::physiology::SIGNED_BYTE_PIVOT,
              zen::matrix::physiology::SIGNED_BYTE_PIVOT, next_ax6);

      // HƯỚNG C: excess/3 → void[3] (Epigenetic Reserve cho thế hệ sau)
      int cur_res =
          zen::genome::mandala_grid[pi]
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
      int next_res = cur_res + citta_select(pi_alive, push_c, 0);
      zen::genome::mandala_grid[pi]
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
          (zen::Byte)citta_select(next_res > zen::matrix::topology::VOID_FILLED,
                                  zen::matrix::topology::VOID_FILLED, next_res);
    }


}
} // namespace zen::samsara
