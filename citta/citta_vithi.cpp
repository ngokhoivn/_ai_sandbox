// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
// @dukkha: Vòng lặp Samsara là nơi lực ma sát cao nhất, nếu trễ 1 nhịp đồng hồ,
// toàn bộ 341 kiếp sẽ tan biến thành rác thải điện tử.

#include "samsara_boot.hpp"
#include "samsara_metabolism.hpp"
#include "samsara_piston.hpp"
#include "samsara_apoptosis.hpp"
#include "samsara_io.hpp"
#include "samsara_election.hpp"
#include "samsara_birth.hpp"

// ================================================================
// CỘT MỐC SỐ KHÔNG — ZERO-OS SAMSARA MATRIX (Hạt Bụi)
// ================================================================
extern "C" void _start() {
  zen::medulla::ignite_medulla();
  
  unsigned long long w_idx = 0;
  unsigned long long r_idx = 0;
  zen::Byte stream_buffer[zen::matrix::system::STREAM_BUFFER_SIZE_MAX];
  
  zen::samsara::boot(w_idx, r_idx, stream_buffer);

  static int dbg_tick = 0;
  // [BOOT-GRACE] Ân Xá Khai Sinh: vài tick đầu tắt crush pressure
  // để density map ổn định sau reload EEPROM. Lấy hằng số từ SSOT.
  static int boot_grace_ticks = zen::matrix::physiology::BOOT_GRACE_TICKS;

  while (true) {
    unsigned long long start_tick = citta_rdtsc();
    int explode_count = 0;

    zen::samsara::phase_metabolism(explode_count, boot_grace_ticks, dbg_tick);
    zen::samsara::phase_piston();
    zen::samsara::phase_apoptosis(explode_count, dbg_tick);
    
    // [BOUNDARY IO] Cập nhật con trỏ Mmap (Thử lại nếu Python daemon sụp)
    kaya_cakkhu_refresh_io();
    zen::samsara::phase_io(w_idx, r_idx, stream_buffer, dbg_tick);

    int best_queen_idx = 0;
    int best_scar = 0;
    kaya_alaya_clear_all_queens();
    zen::samsara::phase_election(best_queen_idx, best_scar, start_tick, explode_count);
    zen::samsara::phase_birth(best_queen_idx);

    // [STDOUT TELEMETRY] Bắt buộc phát nhịp tim mỗi tick để HUD Python đọc (Cells, Tension).
    // Trước đây nó dựa vào STDIN, nhưng sau khi tắt inject_ojas_to_f0, STDIN rỗng nên bị câm lăng.
    zen::shunyata::pheromone::emit_heartbeat();

    dbg_tick++;
    
    // [PB-8] Pheromone Decay (Cặp 7 Sáng/Tối)
    kaya_kamma_decay_scent(1);
    
    // [EVO-46] In hình lên Membrane và khuếch tán CA
    kaya_kamma_render_membrane(zen::genome::alive_count);
    kaya_kamma_ca_step();
    
    // [EVO-53] Hibernate — Nhịp Thở Sâu mỗi 60.000 tick
    static int tick_since_hibernate = 0;
    tick_since_hibernate++;
    int do_hibernate = -(tick_since_hibernate >= zen::matrix::physiology::HIBERNATE_INTERVAL);
    tick_since_hibernate = citta_select(do_hibernate, 0, tick_since_hibernate);
    
    // Branchless dispatch: hibernate hoặc noop
    void (*hibernate_fns[2])() = { zen::medulla::noop_commit, zen::samsara::hibernate_snapshot };
    hibernate_fns[do_hibernate & 1]();
    
    // [BOOT-GRACE] Đếm ngược Ân Xá bằng toán học branchless (O(1))
    boot_grace_ticks = citta_select(boot_grace_ticks > 0, boot_grace_ticks - 1, 0);

    // Tính lại healing cho S3 (dùng Queen segment 0 — backward compatible)
    int g1_heal_root = 0; // Segment 0 root = Cell 0
    int queen_d0 = (int)zen::genome::mandala_grid[g1_heal_root]
                       .indriya_drawers[zen::matrix::topology::CAKSU_DRAWER_ID];
    int queen_d4 = (int)zen::genome::mandala_grid[g1_heal_root]
                       .indriya_drawers[zen::matrix::topology::KAYA_DRAWER_ID];
    int safe_q_d0 = citta_select(queen_d0 > 0, queen_d0, 0);
    int safe_q_d4 = citta_select(queen_d4 > 0, queen_d4, 0);
    int healing = safe_q_d0 + safe_q_d4;

    unsigned long long dt_real = citta_rdtsc() - start_tick;
    // [BYPASS_OS_BOUNDARY — A49 DEATH]: exit() không thể branchless.
    if (dt_real > zen::matrix::system::LATENCY_LIMIT_CYCLES) { // [BYPASS_OS_BOUNDARY]
      zen::shunyata::pheromone::emit_latency_death();
      zen::syscall::exit(1);
    }
  }
}
