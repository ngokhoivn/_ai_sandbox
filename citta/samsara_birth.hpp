// @dukkha: Máy chém Naraka bắt buộc khai báo nỗi đau.
#pragma once
#include "samsara_election.hpp"

namespace zen::samsara {
inline void phase_birth(int best_queen_idx) {
  // ═══════════════════════════════════════════════════════════════
  // [S1] SINH SẢN HỮU TÍNH (SEXUAL REPRODUCTION)
  // ═══════════════════════════════════════════════════════════════
  {
    // ════════════════════════════════════════════════════════════════
    // [SEXUAL REPRODUCTION] Mọi Nữ Giới Đều Là Mẹ (Worker = Mẹ)
    // Phá vỡ chokepoint O(1) Top-Down cũ. Bây giờ quét O(N) mọi cell.
    // Nếu là Cái (Gen lẻ) + No + Đủ không gian + Ngửi mùi Đực → Đẻ!
    // ════════════════════════════════════════════════════════════════
    // [EVO-63 Round 23] XÓA SỔ THẦN QUAN SINH SẢN (Birth Commissar)
    // Triết lý: Tự do sinh đẻ → Áp suất mật độ chọn lọc tự nhiên.
    // Mỗi cá thể tự quyết định dựa trên điều kiện cục bộ (A55 Hemodynamic).
    // crowding_panic + density_crush → Apoptosis tự nhiên khi quá đông.

    for (int i = 0; i < zen::genome::active_cell_count; ++i) {
      // 1. Kiểm tra Cell có đang sống không?
      unsigned long long *cr =
          (unsigned long long *)&zen::genome::mandala_grid[i];
      unsigned long long c_or = 0;
      for (unsigned int k = 0; k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE /
                                    sizeof(unsigned long long));
           ++k) {
        c_or |= cr[k];
      }
      int is_alive = -(c_or != 0);

      // 2. Lấy thông tin sinh học của Cell (Mother)
      int m_gen = (int)zen::genome::mandala_grid[i]
                      .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
      int chirality = m_gen & 1; // 1 = Reverse Time (Nữ), 0 = Forward Time (Nam)
      int m_reserve =
          (int)zen::genome::mandala_grid[i]
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];

      // Lấy thông tin Môi trường (Density, Courtship Scent, Raw Scent)
      unsigned short sx = 0, sy = 0;
      kaya_alaya_get_coords(i, &sx, &sy);
      int local_d = kaya_alaya_get_density((int)sx, (int)sy);
      int courtship_smell = kaya_cakkhu_get_courtship((int)sx, (int)sy);
      int raw_scent = kaya_cakkhu_get_scent((int)sx, (int)sy);

      // [EVO-11/14 §FOSSIL] Tính Ngưỡng Đẻ Động từ Scent Map
      int net_scent = citta_formula_bipolar_scent(raw_scent,
          zen::matrix::physiology::SCENT_PHASE_MASK,
          zen::matrix::physiology::SCENT_INTEN_MASK,
          zen::matrix::physiology::SCENT_PHASE_SHIFT,
          zen::matrix::physiology::SCENT_BIPOLAR_GRADIENT_BASE);
          
      int reproductive_pressure = citta_formula_reproductive_pressure(
          m_reserve,
          chirality,
          net_scent,
          zen::matrix::physiology::NECRO_SHIFT_BASE);

      // [EVO-57 §FOSSIL] Triệt tiêu BIRTH_DENSITY_MAX. Sinh sản giờ đây là cuộc đấu tranh
      // giữa Áp suất sinh dục nội tại và Lực cản khuếch tán của môi trường.
      // [EVO-58] Chirality Birth Gate
      int birth_gate_ok = citta_formula_chirality_birth_gate(
          reproductive_pressure, local_d,
          zen::matrix::physiology::DENSITY_RESISTANCE_SHIFT,
          courtship_smell,
          zen::matrix::physiology::SCENT_INTEN_MASK);

      // Kiểm tra Timer (Chỉ đẻ 1 lần mỗi GESTATION_TICKS)
      int m_timer =
          (int)zen::genome::mandala_grid[i]
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER];
      int timer_ok = -(m_timer == 0);

      int q_can_birth = birth_gate_ok & timer_ok & is_alive;

      // Bắn trạng thái sinh sản xuống màn hình HUD (Kaya)
      int q_can_birth_bit = q_can_birth & 1;
      int true_queen_flag = citta_select(i == best_queen_idx, 2, 0);
      kaya_alaya_set_queen(i, q_can_birth_bit | true_queen_flag);

      // 4. [EVO-56 §4] Cổng Quản Lý Bộ Nhớ (Slot Recycling vs Append Mode)
      // Quét tìm Slot Hư Không TRƯỚC vòng lặp Birth quyết định
      {
        int best_empty_slot = -1;
        for (int scan = 1; scan < zen::genome::active_cell_count; ++scan) {
            int e_gen = (int)zen::genome::mandala_grid[scan]
                .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
            int e_size = (int)zen::genome::mandala_grid[scan]
                .shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
            // Hư Không = Gen==0 (đã chết) VÀ Size==0 (đã bị ăn hết xác)
            int is_empty = -(e_gen == 0) & -(e_size == 0);
            // Branchless: Liên tục ghi đè, giữ slot trống cuối cùng
            best_empty_slot = citta_select(is_empty, scan, best_empty_slot);
        }

        int ci_append = (int)zen::genome::active_cell_count;
        int valid = -(ci_append < (int)zen::genome::max_cell_capacity);
        int do_birth = valid & q_can_birth;

        // Chọn Tái Chế hoặc Mở Rộng
        int ci_reuse = best_empty_slot;
        int do_reuse = -(best_empty_slot != -1);
        int ci = citta_select(do_reuse, ci_reuse, ci_append);

        // [SEXUAL INIT] Lai tạo DNA từ Mother (i) và Courtship Pheromone
        zen::intercellular::birth_sexual_init(ci, i, do_birth, courtship_smell);

        // Mother xả túi thai kỳ (trừ Reserve)
        zen::genome::mandala_grid[i]
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
            (zen::Byte)citta_select(
                do_birth, 0,
                zen::genome::mandala_grid[i].shunyata_void
                    [zen::matrix::topology::VOID_OFFSET_EPIGENETIC]);

        // Chi phí sinh: Mother nạp thêm Tension (Sẹo hóa thạch)
        int cur_mother_t = zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
        int nxt_mother_t = cur_mother_t + (zen::matrix::physiology::ZENO_SCAR_FLOOR * do_birth);
        zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] =
            (zen::Byte)citta_clamp(nxt_mother_t, 0, (int)zen::matrix::topology::VOID_FILLED);

        // [INV-CORE-053] Fractal Trauma: Đứa trẻ sinh ra gánh thêm sẹo (1 điểm)
        // vào Tế Bào Cha (Structural Parent) O(1)
        int structural_parent = (ci - 1) / zen::genome::active_fan_out;
        int cur_parent_t = zen::genome::mandala_grid[structural_parent].shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
        int nxt_parent_t = cur_parent_t + (1 * do_birth);
        zen::genome::mandala_grid[structural_parent].shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] =
            (zen::Byte)citta_clamp(nxt_parent_t, 0, (int)zen::matrix::topology::VOID_FILLED);

        // Đăng ký Density Map
        void (*spawn[2])(int, int) = {kaya_cakkhu_noop_spawn,
                                      kaya_alaya_spawn_child};
        spawn[do_birth != 0](ci, i);
        void (*reg[2])(int) = {kaya_cakkhu_noop, kaya_alaya_register};
        reg[do_birth != 0](ci);

        // Mở rộng mảng CHỈ KHI append (không tái chế)
        zen::genome::active_cell_count += (do_birth != 0) & (~do_reuse);

        // [PB-7] Reset birth_timer của Mẹ khi đẻ
        zen::genome::mandala_grid[i]
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER] =
            (zen::Byte)citta_select(
                do_birth, zen::matrix::physiology::GESTATION_TICKS,
                (int)zen::genome::mandala_grid[i].shunyata_void
                    [zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER]);
      }
    }
  }
}
} // namespace zen::samsara
