// @dukkha: Máy chém Naraka bắt buộc khai báo nỗi đau.
#pragma once
#include "samsara_piston.hpp"

namespace zen::samsara {
inline void phase_apoptosis(int &explode_count, int dbg_tick) {
  constexpr int DBG_TICK_LIMIT = zen::matrix::debug::DEBUG_TICK_LIMIT;
  static zen::Byte scream_buffer[zen::matrix::topology::SCREAM_BUFFER_MAX_SIZE];
  static int scream_idx = 0;

  // [2] SOFT APOPTOSIS & FRACTAL TRAUMA (A50: chỉ cascade trong active cells)
  for (int i = 1; i < zen::genome::active_cell_count; ++i) {
    // Death Gate Branch: Skip dead cells (Branch Predictor hit 99%)
    unsigned long long *dna_raw =
        (unsigned long long *)&zen::genome::mandala_grid[i];
    unsigned long long dna_or = 0;
    for (unsigned int k = 0; k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE /
                                  sizeof(unsigned long long));
         ++k) {
      dna_or |= dna_raw[k];
    }
    if (dna_or == 0)
      continue; // [BYPASS_LIFE_DEATH]

    int explode =
        (zen::genome::mandala_grid[i]
             .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] >=
         zen::matrix::topology::VOID_FILLED);
    explode_count += explode; // [S4] Tích lũy số vụ nổ/tick
    // [G1] Segmentation: parent tính CỤC BỘ trong segment
    // [EVO-14 §FOSSIL] A47 Void Padding
    int safe_segments_a =
        zen::genome::active_segments + (zen::genome::active_segments == 0);
    int g1_seg_size_a = zen::genome::active_cell_count / safe_segments_a;
    int g1_local_i_a = i % g1_seg_size_a;
    int g1_root_a = (i / g1_seg_size_a) * g1_seg_size_a;
    int g1_is_root_a = (g1_local_i_a == 0);
    int g1_local_parent_a = (g1_local_i_a - 1) / zen::genome::active_fan_out;
    int parent = citta_select(g1_is_root_a, i, g1_root_a + g1_local_parent_a);
    int current_scar = zen::genome::mandala_grid[parent].shunyata_void[1];
    int added_scar =
        (zen::matrix::topology::VOID_FILLED / zen::genome::active_fan_out) *
        explode;

    // [EVO-14 §FOSSIL] Loại bỏ logic Sacrifice cũ (tràn sẹo của cha).
    // Cell nổ → chết ngay lập tức (apply_death) + bắn Tension cho hàng xóm (apply_scar).
    int apply_scar = explode;
    int apply_death = explode;

    // [SUB-BEACON] B5a: Scar calc done
    int dbg_fd_b5a = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                  zen::matrix::system::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b5a, "[B5a] SCR\n",
                        zen::matrix::debug::BEACON_LEN_B5A);

    // [BẦY KIẾN NHẶT XÁC] Phân phối sẹo cho 4 hướng: cha + left + right +
    // affinity (A21+A34)
    int scar_per_neighbor =
        added_scar / zen::matrix::physiology::SWARM_SCAVENGE_DIRS;
    int scar_remainder =
        added_scar -
        scar_per_neighbor * zen::matrix::physiology::SWARM_SCAVENGE_DIRS;

    // [OUROBOROS RING] Bỏ qua 0 (Khả Hãn), vòng kiến thợ từ 1 đến N-1 khép
    // vòng
    int is_first_ant = (i == 1);
    int left_n = (i - 1) * (!is_first_ant) +
                 (zen::genome::active_cell_count - 1) * is_first_ant;

    int is_last = (i == zen::genome::active_cell_count - 1);
    int right_n = (i + 1) * (!is_last) + 1 * is_last;

    // [HỐ GIUN CỘNG HƯỞNG §9 - FIXED] Nhảy tới tế bào cùng trạng thái dormant
    // 1. Ép kiểu unsigned char để triệt tiêu Sign Extension (Tránh nã đạn vào Cell 0)
    unsigned int h1 = (unsigned char)zen::genome::mandala_grid[i].tensor_axes[zen::matrix::topology::AXIS_ID_1];
    unsigned int h2 = (unsigned char)zen::genome::mandala_grid[i].tensor_axes[zen::matrix::topology::AXIS_ID_2];
    unsigned int h3 = (unsigned char)zen::genome::mandala_grid[i].tensor_axes[zen::matrix::topology::AXIS_ID_3];
    unsigned int h4 = (unsigned char)zen::genome::mandala_grid[i].tensor_axes[zen::matrix::topology::AXIS_ID_4];

    // 2. Phân kỳ Hash 16-bit (0 -> 65535) để hố giun có thể nhảy xuyên không gian
    
    unsigned int dormant_hash = (h1 << 8) ^ (h2 << 4) ^ (h3 << 2) ^ h4; // [BYPASS_MAGIC] Các hằng số 8, 4, 2 chỉ là offset dịch bit để dàn trải hash

    // 3. Cuộn không gian (Modulo Wrap-around) thay vì Clamp kẹp phải, tránh nén sẹo vào phần tử cuối mảng
    // [INV-CORE-120] +1 để cấm index 0 (Cell 0 = EEPROM Brain)
    unsigned int raw_target = (unsigned int)i ^ dormant_hash;
    int affinity_idx = 1 + (int)(raw_target % (unsigned int)(zen::genome::active_cell_count - 1));

    // [SUB-BEACON] B5a1: Index calc OK — ghi parent
    int dbg_fd_b5a1 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                   zen::matrix::system::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b5a1, "[B5a1]IDX\n",
                        zen::matrix::debug::BEACON_LEN_B5A);

    // ════════════════════════════════════════════════════════════
    // [CP-2 — HỐ GIUN TẬP THỂ (WORMHOLE GROUP TENSION)]
    // Khi cell[i] nổ (explode=1), sẹo KHÔNG ghi vào void[1] (Scar)
    // vì Phase 0.5 Piston sẽ ghim nó tại 63 → không bao giờ đủ
    // để giết ai. Thay vào đó, bắn thẳng vào void[0] (TENSION)
    // của TOÀN BỘ 4 hàng xóm: Cha, Trái, Phải, Affinity.
    //
    // Hiệu ứng Physarum: Co rút cục bộ (Local Contraction)
    //   Cell nổ → Cha.tension += ~85 → Cha nổ tick sau (Rắn Cắn Đuôi)
    //           → Trái.tension += ~63 → lan NGANG
    //           → Phải.tension += ~63 → lan NGANG
    //           → Affinity.tension += ~63 → nhảy XA (Hố Giun)
    //   → Tạo vùng chết cục bộ = THỞ RA
    //   → Density giảm → ojas dương → crush=0 → HÍT VÀO
    //
    // Axiom: A21 (Bảo toàn năng lượng), A40 (Phase Transition)
    // Evidence: breathing.md §IX, sandbox_wormhole.md
    // ════════════════════════════════════════════════════════════
    zen::intercellular::shockwave_tension(
        parent, scar_per_neighbor + scar_remainder, apply_scar);

    // [SUB-BEACON] B5a2: parent write OK — ghi left
    int dbg_fd_b5a2 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                   zen::matrix::system::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b5a2, "[B5a2]PAR\n",
                        zen::matrix::debug::BEACON_LEN_B5A);

    zen::intercellular::shockwave_tension(left_n, scar_per_neighbor,
                                          apply_scar);

    // [SUB-BEACON] B5a3: left write OK — ghi right
    int dbg_fd_b5a3 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                   zen::matrix::system::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b5a3, "[B5a3]LFT\n",
                        zen::matrix::debug::BEACON_LEN_B5A);

    zen::intercellular::shockwave_tension(right_n, scar_per_neighbor,
                                          apply_scar);

    // [SUB-BEACON] B5a4: right write OK — ghi affinity
    int dbg_fd_b5a4 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                   zen::matrix::system::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b5a4, "[B5a4]RGT\n",
                        zen::matrix::debug::BEACON_LEN_B5A);

    zen::intercellular::shockwave_tension(affinity_idx, scar_per_neighbor,
                                          apply_scar);

    // [SUB-BEACON] B5a5: affinity write OK — parent_tension
    int dbg_fd_b5a5 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                   zen::matrix::system::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b5a5, "[B5a5]AFF\n",
                        zen::matrix::debug::BEACON_LEN_B5A);

    zen::Byte &parent_tension =
        zen::genome::mandala_grid[parent]
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
    parent_tension = citta_select(
        apply_death, zen::matrix::topology::VOID_FILLED, parent_tension);

    // ════════════════════════════════════════════════════════════
    // [PB-6 — NECROMONE] Xịt mùi chết lên ô vật lý khi cell nổ
    // Ghi vào g_scent_map (RIÊNG) — không đè camera pheromone
    // bit7=1 (alarm) | bit6..0 = cường độ tension (clamp 127)
    // Axiom: A21 (sẹo biến thành mùi), A33 (branchless)
    // ════════════════════════════════════════════════════════════
    {
      int dying_tension =
          (int)zen::genome::mandala_grid[i]
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
      int death_scent = citta_formula_death_excretion(
          dying_tension,
          zen::matrix::physiology::VENOUS_TRAIL_COST_SHIFT - 1, // shift=1
          zen::matrix::physiology::SCENT_PHASE_NECRO_MASK,
          zen::matrix::physiology::SCENT_INTEN_MASK);
      kaya_kamma_set_scent(i, (unsigned char)(death_scent & (-explode)));
    }

    // ════════════════════════════════════════════════════════════
    // [PB-7 — TROPHALLAXIS] Truyền thức ăn qua Hố Giun
    // Fick's Law: reserve chảy từ cell no → cell đói
    // Chạy MỌI TICK (không chỉ khi nổ) — cell sống chia sẻ liên tục
    // Cùng 4 hàng xóm: parent, left, right, affinity
    // Axiom: A21 (Bảo toàn), A33 (branchless)
    // ════════════════════════════════════════════════════════════
    {
      int alive =
          -(zen::genome::mandala_grid[i]
                .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] > 0);
      zen::intercellular::trophallaxis_share(i, parent, alive);
      zen::intercellular::trophallaxis_share(i, left_n, alive);
      zen::intercellular::trophallaxis_share(i, right_n, alive);
      zen::intercellular::trophallaxis_share(i, affinity_idx, alive);
    }

    // [SUB-BEACON] B5b: Neighbor writes done
    int dbg_fd_b5b = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                  zen::matrix::system::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b5b, "[B5b] NBR\n",
                        zen::matrix::debug::BEACON_LEN_B5B);

    // ── A21 SÓNG TẦN SỐ VÀ TIẾNG KHÓC ──────────────────────
    // [CP-3 — PHEROMONE SCAR] Wave energy ghi vào void[1] (Scar)
    // KHÁC với Hố Giun ở trên (ghi vào void[0] = Tension).
    // Lý do: Phase 0.5 ghim Scar ở 63 (ZENO_SCAR_FLOOR) — đây
    // chính xác là ngưỡng Birth Gate yêu cầu để sinh con mới.
    // → Tế bào ở RÌA vụ nổ nhận sẹo qua wave = đủ 63 = có thể
    //   làm Queen sinh con vào vùng trống vừa nổ = REBIRTH.
    // → "Sẹo lan truyền theo Pheromone" + "vẫn có thể reset".
    // ─────────────────────────────────────────────────────────
    int dying_scar = zen::genome::mandala_grid[i].shunyata_void[1] * explode;
    int wave_energy = dying_scar >> 1;

    // [M-7: Siz×Sca] Diện tích chấn thương — Điểm neo 2 (Sẹo lan truyền)
    // Hàng xóm béo phì dính nhiều sẹo hơn khi bị sóng xung kích bắn vào
    int left_size = (int)zen::genome::mandala_grid[left_n].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
    left_size = citta_select(left_size < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
                              (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, left_size);
    int left_trauma = citta_formula_surface_area_trauma(
        wave_energy, left_size, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT);

    int right_size = (int)zen::genome::mandala_grid[right_n].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
    right_size = citta_select(right_size < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
                               (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, right_size);
    int right_trauma = citta_formula_surface_area_trauma(
        wave_energy, right_size, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT);

    zen::genome::mandala_grid[left_n].shunyata_void[1] += left_trauma;
    zen::genome::mandala_grid[right_n].shunyata_void[1] += right_trauma;

    // [CP-2 — SCREAM BUFFER MID-FLUSH] Với Hố Giun Tập Thể,
    // số lượng chết/tick có thể vượt 32 (buffer cũ). Flush giữa
    // vòng lặp khi buffer gần đầy để không mất tiếng khóc.
    // Branchless: ghi vào fd=-1 (no-op) khi chưa đầy.
    int should_flush =
        (scream_idx >= zen::matrix::topology::SCREAM_BUFFER_SAFE_LIMIT);
    int fd_to_write =
        citta_select(should_flush, zen::matrix::system::SYS_STDERR, -1);
    zen::syscall::write(fd_to_write, scream_buffer, scream_idx);
    scream_idx = citta_select(should_flush, 0, scream_idx);

    scream_buffer[scream_idx] = zen::matrix::opcode::SCREAM_SYNC;
    scream_buffer[scream_idx + 1] = zen::matrix::opcode::SCREAM_DEATH;
    scream_buffer[scream_idx + 2] = (zen::Byte)i;
    scream_buffer[scream_idx + zen::matrix::topology::SCREAM_OFFSET_ENERGY] =
        (zen::Byte)dying_scar;

    scream_idx += zen::matrix::topology::SCREAM_PACKET_SIZE * explode;
    // -------------------------------------

    // [SUB-BEACON] B5c: Wave energy done
    int dbg_fd_b5c = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                  zen::matrix::system::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b5c, "[B5c] WAV\n",
                        zen::matrix::debug::BEACON_LEN_B5C);

    // [PHASE 4.6] Xóa khối lượng sẹo khỏi Density Map TRƯỚC khi DNA bị zeroed
    // (Ngăn Hố Đen Vĩnh Cửu — LH3)
    int do_unregister = apply_death;
    // Hack branchless: gọi unregister qua mảng function pointer
    void (*unreg_table[2])(int) = {kaya_cakkhu_noop, kaya_alaya_unregister};
    unreg_table[do_unregister](i);

    // [SUB-BEACON] B5d: Unregister done
    int dbg_fd_b5d = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                  zen::matrix::system::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b5d, "[B5d] URG\n",
                        zen::matrix::debug::BEACON_LEN_B5D);

    // Gộp 4 vòng lặp rườm rà thành 1 khối Đại số Động lực O(1) (A51)
    // [EVO-56 Phase 1] Bẫy Hư Vô: Tước đoạt Tension, Reserve, Gen.
    // GIỮ LẠI Size (Sinh Khối cho Cannibalism) và Scar (Nỗi Đau cho Grief).
    // Các trục khác (Velocity, Indriya, Axes) tự đóng băng vì Gen=0 → Death Gate chặn tick.

    zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] =
        (zen::Byte)citta_select(apply_death, 0,
            (int)zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION]);

    zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
        (zen::Byte)citta_select(apply_death, 0,
            (int)zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]);

    zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] =
        (zen::Byte)citta_select(apply_death, 0,
            (int)zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN]);

    // [SUB-BEACON] B5e: Zero DNA done
    int dbg_fd_b5e = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                  zen::matrix::system::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b5e, "[B5e] ZRO\n",
                        zen::matrix::debug::BEACON_LEN_B5E);
  }
  // [GIẢI PHẪU 28/04/2026] Scream phải ghi STDERR (fd=2), KHÔNG PHẢI STDOUT
  // (fd=1). Scream packets 4-byte xen kẽ heartbeat 32-byte trên STDOUT gây
  // lệch pha → Python reader đọc 32 bytes bị trộn scream+heartbeat → parse
  // sai → active_cells=0.
  zen::syscall::write(zen::matrix::system::SYS_STDERR, scream_buffer,
                      scream_idx);
  scream_idx = 0; // Xóa buffer sau khi flush cuối tick

  // [INV-CORE-114] Kênh quan sát: đếm cells còn sống (branchless)
  // KHÔNG ảnh hưởng vòng lặp hay hành vi đàn kiến
  int alive_acc = 0;
  for (int i = 0; i < zen::genome::active_cell_count;
       ++i) { // [BYPASS_POPULATION]
    int is_alive = (zen::genome::mandala_grid[i]
        .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] > 0);
    alive_acc += is_alive;
  }
  zen::genome::alive_count = alive_acc;

  // [GIẢI PHẪU 28/04/2026] Khối render dispatch đã bị cắt bỏ.
  // Lý do: render_dummy = no-op. kaya_kamma_render = no-op (cả stub lẫn
  // bardo). Render thật do Python HUD đọc /dev/shm/citta_pheromone.bin.
  // RENDER_INTERVAL=200 là Magic Number BYPASS_MAGIC — xóa = giảm Entropy.
  // Nếu cần render callback tương lai: tái triển khai tại thời điểm đó.

  // [DEBUG BEACON] B6: Qua apoptosis loop
  int dbg_fd_b6 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                               zen::matrix::system::SYS_STDERR, -1);
  zen::syscall::write(dbg_fd_b6, "[B6] APOP\n",
                      zen::matrix::debug::BEACON_LEN_B6);
}
} // namespace zen::samsara
