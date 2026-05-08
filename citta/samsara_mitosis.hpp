// @dukkha: Máy chém Naraka bắt buộc khai báo nỗi đau.
#pragma once
namespace zen::samsara {
extern "C" void kaya_alaya_set_pacemaker(int cell_idx, int is_pacemaker);
inline void phase_mitosis(unsigned long long start_tick) {
  (void)start_tick;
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
      int m_reserve = (int)zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
      
      // [EVO-76] PHÂN ĐÔI VÔ TÍNH (BINARY FISSION)
      int m_tension = (int)zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
      
      // Kích hoạt Pacemaker (Cầu cứu)
      int is_pacemaker = -(m_reserve < zen::matrix::physiology::PACEMAKER_RESERVE_STARVATION) & -(m_tension > zen::matrix::physiology::PACEMAKER_TENSION_THRESHOLD);

      // Kích hoạt Phân đôi: Không cần giới tính, khối lượng > MITOSIS_RESERVE_THRESHOLD
      int birth_gate_ok = -(m_reserve > zen::matrix::physiology::MITOSIS_RESERVE_THRESHOLD);

      // Kiểm tra Timer (Chỉ đẻ 1 lần mỗi GESTATION_TICKS)
      int m_timer =
          (int)zen::genome::mandala_grid[i]
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_MITOSIS_TIMER];
      int timer_ok = -(m_timer == 0);

      int q_can_birth = birth_gate_ok & timer_ok & is_alive;

      // Bắn trạng thái pacemaker xuống màn hình HUD (Kaya)
      kaya_alaya_set_pacemaker(i, is_pacemaker & 1);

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

        int ci_reuse = best_empty_slot;
        int do_reuse = -(best_empty_slot != -1);
        int ci_append = (int)zen::genome::active_cell_count;

        // [FIX 1] Bẻ gãy Deadlock: Mở cửa nếu Append HOẶC Reuse hợp lệ
        int valid = -(ci_append < (int)zen::genome::max_cell_capacity) | do_reuse;
        int do_birth = valid & q_can_birth;

        // Định tuyến Slot
        int raw_ci = citta_select(do_reuse, ci_reuse, ci_append);

        // [FIX 2] KẸP DUMMY INDEX: Ngăn chặn Segfault Out-of-bounds của Branchless
        // Nếu do_birth = 0, ép ci = 0 để thực hiện thao tác ảo lên F0 (vốn sẽ bị ghi đè lại chính nó)
        int ci = citta_select(do_birth, raw_ci, 0);

        // [EVO-76] Khởi tạo Sinh Sản Phân Đôi
        zen::intercellular::birth_mitosis_init(ci, i, do_birth);

        // Phân nửa năng lượng cho Mẹ và Con (Bảo toàn khối lượng)
        int next_reserve = m_reserve >> 1;
        
        // Mẹ giữ một nửa
        zen::genome::mandala_grid[i]
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
            (zen::Byte)citta_select(do_birth, next_reserve, m_reserve);
            
        // Con nhận một nửa (Ghi đè giá trị ZENO_SCAR_FLOOR tạm thời từ `birth_mitosis_init`)
        zen::genome::mandala_grid[ci]
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
            (zen::Byte)citta_select(do_birth, next_reserve, 
                zen::genome::mandala_grid[ci].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]);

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
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_MITOSIS_TIMER] =
            (zen::Byte)citta_select(
                do_birth, zen::matrix::physiology::GESTATION_TICKS,
                (int)zen::genome::mandala_grid[i].shunyata_void
                    [zen::matrix::topology::VOID_OFFSET_MITOSIS_TIMER]);
      }
    }
  }
}
} // namespace zen::samsara
