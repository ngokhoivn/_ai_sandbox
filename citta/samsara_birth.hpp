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
    // [§3 PARABOL] Birth Budget = alive × (K - alive) >> (AXIS+DRAWER)
    // Lên chậm, giữ đỉnh lâu (40-60% K), xuống nhanh
    // Shift = AXIS_COUNT + DRAWER_COUNT = 13 (dẫn xuất, không hardcode)
    int global_birth_token = citta_formula_parabolic_birth_budget(
        (int)zen::genome::active_cell_count,
        (int)zen::genome::max_cell_capacity,
        zen::matrix::topology::AXIS_COUNT + zen::matrix::topology::DRAWER_COUNT,
        zen::matrix::physiology::BIRTH_DENSITY_MAX);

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
      int m_sex = m_gen & 1; // 1 = Female, 0 = Male
      int m_reserve =
          (int)zen::genome::mandala_grid[i]
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];

      // Lấy thông tin Môi trường (Density, Courtship Scent, Raw Scent)
      unsigned short sx = 0, sy = 0;
      kaya_alaya_get_coords(i, &sx, &sy);
      int local_d = kaya_alaya_get_density((int)sx, (int)sy);
      int courtship_smell = kaya_cakkhu_get_courtship((int)sx, (int)sy);
      int raw_scent = kaya_cakkhu_get_scent((int)sx, (int)sy);

      // [EVO-39 / EVO-40] Tính Ngưỡng Đẻ Động từ Scent Map
      int net_scent = citta_formula_bipolar_scent(raw_scent,
          zen::matrix::physiology::SCENT_DEATH_MASK,
          zen::matrix::physiology::SCENT_INTEN_MASK);
          
      int birth_threshold = citta_formula_scent_birth_threshold(
          net_scent,
          zen::matrix::physiology::HALF_RESERVE,
          zen::matrix::physiology::NECRO_SHIFT_BASE,
          zen::matrix::topology::DRAWER_COUNT - 1, // [EVO-43] Tăng cường khuếch đại (Shift 5) để ép ngưỡng xuống tận 64 (Gần bằng ngưỡng 63 ZENO_SCAR_FLOOR)
          zen::matrix::physiology::BIRTH_THRESHOLD_MIN,
          zen::matrix::physiology::BIRTH_THRESHOLD_MAX);

      // 3. Đánh giá Cổng Sinh Sản (Sexual Birth Gate)
      int birth_gate_ok = citta_formula_sexual_birth_gate(
          m_sex, m_reserve, courtship_smell, local_d,
          birth_threshold, // ← Ngưỡng ĐỘNG
          zen::matrix::physiology::BIRTH_DENSITY_MAX,
          zen::matrix::physiology::SCENT_DEATH_MASK,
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

      // 4. [APPEND MODE] Sinh con vào cuối mảng, mở rộng quần thể
      // Chỉ sinh 1 con/tick/mẹ. Giới hạn bởi max_cell_capacity (RAM).
      {
        int ci = (int)zen::genome::active_cell_count;
        int valid = -(ci < (int)zen::genome::max_cell_capacity);
        int do_birth = valid & q_can_birth & -(global_birth_token > 0);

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
        zen::intercellular::shockwave_tension(
            i, zen::matrix::physiology::ZENO_SCAR_FLOOR, do_birth);

        // [INV-CORE-053] Fractal Trauma: Đứa trẻ sinh ra gánh thêm sẹo (1 điểm)
        // vào Tế Bào Cha (Structural Parent) O(1)
        int structural_parent = (ci - 1) / zen::genome::active_fan_out;
        zen::intercellular::shockwave_tension(structural_parent, 1, do_birth);

        // Đăng ký Density Map
        void (*spawn[2])(int, int) = {kaya_cakkhu_noop_spawn,
                                      kaya_alaya_spawn_child};
        spawn[do_birth != 0](ci, i);
        void (*reg[2])(int) = {kaya_cakkhu_noop, kaya_alaya_register};
        reg[do_birth != 0](ci);

        // [APPEND] Mở rộng quần thể khi đẻ thành công
        zen::genome::active_cell_count += (do_birth != 0);
        // [PA4] Tiêu thụ token — chỉ 1 con/tick toàn hệ
        global_birth_token -= (do_birth != 0);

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
