// @dukkha: Máy chém Naraka bắt buộc khai báo nỗi đau.
#pragma once
#include "samsara_boot.hpp"

namespace zen::samsara {
inline void phase_metabolism(int &explode_count, int boot_grace_ticks, int dbg_tick) {
    constexpr int DBG_TICK_LIMIT = zen::matrix::debug::DEBUG_TICK_LIMIT;
    // [DEBUG BEACON] B4: Đầu tick (branchless: write to fd=2 khi tick<limit, fd=-1 khi không)
    int dbg_fd_b4 = citta_select(dbg_tick < DBG_TICK_LIMIT, zen::matrix::system::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b4, "[B4] TICK\n", zen::matrix::debug::BEACON_LEN_B4);

    // [1] LUÔN MỞ CỬA CHO NHỊP TIM ĐẬP ĐỒNG BỘ MẠNG LƯỚI (A50: chỉ tick active cells)
    for (int i = 0; i < zen::genome::active_cell_count; ++i) {
      // Death Gate Branch: Skip dead cells (Branch Predictor hit 99%)
      unsigned long long *dna_raw = (unsigned long long *)&zen::genome::mandala_grid[i];
      unsigned long long dna_or = 0;
      for (unsigned int k = 0; k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE / sizeof(unsigned long long)); ++k) {
        dna_or |= dna_raw[k];
      }
      if (dna_or == 0) continue; // [BYPASS_BRANCH]

      zen::genome::current_dna = zen::genome::mandala_grid[i];

      // --- SCAR MASS: Truyền Khối Lượng Sẹo xuống Nhục Thể (Phase 4.6) ---
      int scar = zen::genome::current_dna.shunyata_void[1];
      int mass = citta_select(scar > 0, -scar, 1);
      kaya_cakkhu_set_mass(i, (short)mass);
      // -------------------------------------------------------------------

      // Pha 1: Cakkhu Quang Hợp (Đọc từ Nhục Thể)
      int ojas = kaya_cakkhu_read(i);
      zen::tension::feed_ojas(0, ojas); // Bơm Ojas vào Drawer 0

      // ════════════════════════════════════════════════════════
      // [DENSITY CRUSH — NGÒI NỔ HÔ HẤP]
      // Khi 5D bị nén (density > 2^D → ojas < 0), áp suất mật
      // độ BƠM TRỰC TIẾP vào tension. Đây là cơ chế hô hấp:
      //   ojas < 0 = không gian bị nén = áp suất tăng
      //   tension += |ojas| / PISTON_FACTOR
      //   tension >= 255 → PHÁT NỔ → Death Cascade → THỞ RA
      //
      // Axiom: A40 (Phase Transition khi nén đến kỳ dị)
      //        A21 (Nổ → sóng xung kích bảo toàn)
      //        A45 (Homeostasis 63 = điểm cân bằng)
      // Evidence: breathing.md §III, 00_ZEN_VISION.md §7
      // ════════════════════════════════════════════════════════
      int crush = citta_select(ojas < 0, -ojas, 0);
      int grace_active = -(boot_grace_ticks > 0);
      int crush_pressure = (crush / zen::matrix::topology::PISTON_FACTOR) & ~grace_active;
      int cur_t = zen::genome::current_dna
                      .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
      int nxt_t = cur_t + crush_pressure;
      zen::genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] =
          (zen::Byte)citta_select(nxt_t > zen::matrix::topology::VOID_FILLED,
                                  zen::matrix::topology::VOID_FILLED, nxt_t);

      // ════════════════════════════════════════════════════════
      // [S1 — RESERVE POUCH] Tầng 1: Dự trữ Đơn bào
      // Cell no (ojas>0) → tích void[3] += 1 (clamp 255)
      // Cell đói (ojas<0) → tiêu void[3] -= 1 (clamp 0)
      // Tầng 2 Quần thể: Σ void[3] = Rắn mập/ốm (EMERGENT)
      //
      // Axiom: A28 (void[3]=0 khi sinh — ĐÃ CÓ trong birth_zero_init)
      //        A21 (reserve = ojas dư tích lũy, bảo toàn)
      //        A33 (branchless — citta_select)
      // ════════════════════════════════════════════════════════
      {
        zen::Byte reserve =
            zen::genome::current_dna
                .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
        int ojas_pos = -(ojas > 0);
        int ojas_neg = -(ojas < 0);
        int can_add = ojas_pos & -(reserve < zen::matrix::topology::VOID_FILLED);
        int can_sub = ojas_neg & -(reserve > 0);
        int r_add = (int)reserve + (1 & can_add);
        int r_sub = (int)reserve - (1 & can_sub);
        int nxt_r = citta_select(ojas_pos, r_add,
                                 citta_select(ojas_neg, r_sub, (int)reserve));
        zen::genome::current_dna
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
            (zen::Byte)nxt_r;
      }

      // ════════════════════════════════════════════════════════
      // [S6 — OVERFED PRESSURE] Tức Bụng → Phải Đẻ
      // Khi reserve đã đầy (255) VÀ vẫn no (ojas > 0):
      //   Năng lượng dư → dội ngược thành Tension
      //   tension += SHUNYATA_VOID_INC (12/tick) → chạm 63 sau 6 tick
      // Axiom: A21 (Bảo toàn — năng lượng phải đi đâu đó)
      //        A40 (Phase Transition — nén đến kỳ dị thì nổ)
      //        A45 (Homeostasis 63 = điểm cân bằng)
      //        A33 (Zero Branching — branchless mask)
      // Evidence: 30042026_ngay14.md Round 3 §Overfed Pressure
      // ════════════════════════════════════════════════════════
      {
        int cur_reserve = (int)zen::genome::current_dna
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
        int overfed = -(ojas > 0) & -(cur_reserve >= (int)zen::matrix::topology::VOID_FILLED);
        int overfed_pressure =
            zen::matrix::physiology::SHUNYATA_VOID_INC & overfed;
        int cur_t_s6 = (int)zen::genome::current_dna
                           .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
        int nxt_t_s6 = cur_t_s6 + overfed_pressure;
        zen::genome::current_dna
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] =
            (zen::Byte)citta_select(
                nxt_t_s6 > (int)zen::matrix::topology::VOID_FILLED,
                (int)zen::matrix::topology::VOID_FILLED, nxt_t_s6);
      }

      // [CP-2 — I/O BOTTLENECK FIX] do_metabolism_heartbeat() đã được
      // chuyển ra cuối tick (dòng ~657). Trước đây nó chạy N lần/tick
      // (N = active_cell_count ≈ 335K), mỗi lần ghi EEPROM = syscall.
      // Gây nghẽn I/O: chỉ 4 ticks/s. Giờ chạy 1 lần/tick cho Cell 0.
      zen::genome::mandala_grid[i] = zen::genome::current_dna;
    }
    // [DEBUG BEACON] B5: Qua cell loop 1
    int dbg_fd_b5 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                 zen::matrix::system::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b5, "[B5] CELLS\n",
                        zen::matrix::debug::BEACON_LEN_B5);

    // ============================================================

}
} // namespace zen::samsara
