// @dukkha: Máy chém Naraka bắt buộc khai báo nỗi đau.
#pragma once
#include "samsara_apoptosis.hpp"

namespace zen::samsara {
inline void phase_io(unsigned long long &w_idx, unsigned long long &r_idx, zen::Byte* stream_buffer, int dbg_tick) {
    constexpr int DBG_TICK_LIMIT = zen::config::math::DEBUG_TICK_LIMIT;
    // [4] NGÓ XEM CÓ DỮ LIỆU TỪ MÀNG NODE.JS LỌT VÀO KHÔNG? (Không dùng Poll)

    long n = zen::syscall::read(0, stream_buffer + w_idx,
                                zen::config::STREAM_BUFFER_SIZE_MAX - w_idx);
    long n_valid = (long)citta_select(n > 0, n, 0);
    w_idx += n_valid;

    // ════════════════════════════════════════════════════════
    // [GRACEFUL SHUTDOWN — CỔNG TỬ VÌ ĐẠO]
    // Kiểm tra byte ĐẦU TIÊN vừa đọc (tại vị trí w_idx - n_valid).
    // Nếu = 0xFF (OPCODE_SCREAM_DEATH):
    //   → Ghi toàn bộ DNA + Retina xuống EEPROM
    //   → In log chết
    //   → Exit(0) sạch sẽ
    // ════════════════════════════════════════════════════════
    int got_poison = 0;
    for (long i = 0; i < n_valid; ++i) {
        int is_poison = (stream_buffer[w_idx - n_valid + i] == zen::config::opcode::OPCODE_SCREAM_DEATH);
        got_poison |= is_poison;
    }
    if (got_poison) { // [BYPASS_BRANCH] Cổng Sinh Tử (INV-A33 Exception).
        zen::genome::dna_commit_to_eeprom();
        zen::syscall::write(zen::config::math::SYS_STDERR, "[B10] DIE\n",
                            zen::config::math::BEACON_LEN_B10);
        zen::syscall::exit(0);
    }

    // [DEBUG BEACON] B7: stdin read
    int dbg_fd_b7 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                 zen::config::math::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b7, "[B7] STDIN\n",
                        zen::config::math::BEACON_LEN_B7);

    for (int frame_iter = 0; frame_iter < 2;
         ++frame_iter) { // MAX_FRAMES_PER_TICK = 2
      int has_frame = ((w_idx - r_idx) >= zen::config::EEPROM_KARMA_SIZE);
      int frame_intact = is_frame_intact(stream_buffer + r_idx) & has_frame;
      int frame_skip = (!frame_intact) & has_frame;

      // [DEBUG] Đếm frame intact / has_frame (chỉ report 1 lần)
      static long dbg_intact_count = 0;
      static long dbg_has_frame_count = 0;
      dbg_intact_count += frame_intact;
      dbg_has_frame_count += has_frame;
      // Report tại tick = DEBUG_TICK_LIMIT
      static int dbg_frame_reported = 0;
      int should_report = (dbg_tick == DBG_TICK_LIMIT) & (!dbg_frame_reported);
      int report_fd =
          citta_select(should_report, zen::config::math::SYS_STDERR, -1);
      // [BYPASS_MAGIC] Ghi chuỗi tĩnh + 2 con số 1-byte diagnostic
      // Byte 0 = has_frame count (mod 256), Byte 1 = intact count (mod 256)
      static zen::Byte b9_diag[] = "[B9] H=. I=.\n";
      b9_diag[zen::config::math::B9_OFF_HAS] =
          (zen::Byte)(dbg_has_frame_count &
                      zen::config::opcode::VIKALPA_MASK_BYTE);
      b9_diag[zen::config::math::B9_OFF_INT] =
          (zen::Byte)(dbg_intact_count &
                      zen::config::opcode::VIKALPA_MASK_BYTE);
      zen::syscall::write(report_fd, b9_diag, zen::config::math::BEACON_LEN_B9);
      dbg_frame_reported += should_report;

      zen::medulla::ZenFrame dummy_frame{};
      dummy_frame.domain_id = zen::config::math::ORPHAN_DOMAIN;

      zen::medulla::ZenFrame processed_frame;
      unsigned long long *p_out = (unsigned long long *)&processed_frame;
      unsigned long long *p_in = (unsigned long long *)(stream_buffer + r_idx);
      unsigned long long *p_dummy = (unsigned long long *)&dummy_frame;
      for (unsigned int k = 0;
           k < (zen::config::EEPROM_KARMA_SIZE / sizeof(unsigned long long));
           ++k) {
        p_out[k] = citta_select_ull(frame_intact, p_in[k], p_dummy[k]);
      }

      zen::genome::current_dna = zen::genome::mandala_grid[0];
      zen::medulla::ShunyataAction act =
          zen::medulla::push_frame_to_metabolism(processed_frame);

      int handler_emits = act.emit_heartbeat | act.emit_firewall;
      zen::tension::tension_tick(true, handler_emits, false, true);

      // [S2] Manas Decay Healing (Cell 0)
      int cur_mass_0 = kaya_cakkhu_get_mass(0);
      int nxt_mass_0 = zen::tension::manas_decay_healing(0, cur_mass_0);
      kaya_cakkhu_set_mass(0, (short)nxt_mass_0);

      void (*heartbeat_fns[2])() = { zen::medulla::noop_commit, zen::shunyata::pheromone::emit_heartbeat };
      heartbeat_fns[act.emit_heartbeat]();
      zen::shunyata::firewall_speak(act.firewall_opcode, act.firewall_payload,
                                    act.emit_firewall);
      zen::genome::mandala_grid[0] = zen::genome::current_dna;

      // [CAKKHU BRIDGE] Persist CAKSU ojas vào BSS buffer
      // để kaya_cakkhu_read broadcast cho mọi cell ở tick sau
      int is_caksu = (processed_frame.domain_id ==
                      static_cast<zen::Byte>(zen::config::indriya::CAKSU));
      int caksu_ojas_raw =
          static_cast<int>(processed_frame.payload[PL_SUB_TYPE]);
      int caksu_ojas = citta_select(
          caksu_ojas_raw > zen::config::math::SIGNED_BYTE_PIVOT,
          caksu_ojas_raw - zen::config::math::SIGNED_BYTE_WRAP, caksu_ojas_raw);
      kaya_cakkhu_set_ojas(citta_select(is_caksu & frame_intact, caksu_ojas,
                                        kaya_cakkhu_read(0)));

      for (int i = 1; i < zen::genome::active_cell_count;
           ++i) { // A50: active cells only
        // Death Gate Branch: Skip dead cells (Branch Predictor hit 99%)
        unsigned long long *dna_raw =
            (unsigned long long *)&zen::genome::mandala_grid[i];
        unsigned long long dna_or = 0;
        for (unsigned int k = 0;
             k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
             ++k) {
          dna_or |= dna_raw[k];
        }
        if (dna_or == 0)
          continue; // [BYPASS_BRANCH]

        zen::genome::current_dna = zen::genome::mandala_grid[i];
        zen::medulla::ShunyataAction child_act =
            zen::medulla::push_frame_to_metabolism(processed_frame);
        zen::tension::tension_tick(
            true, child_act.emit_heartbeat | child_act.emit_firewall, false,
            true);

        // [S2] Manas Decay Healing (Child Cell)
        int cur_mass = kaya_cakkhu_get_mass(i);
        int nxt_mass = zen::tension::manas_decay_healing(i, cur_mass);
        kaya_cakkhu_set_mass(i, (short)nxt_mass);

        zen::genome::mandala_grid[i] = zen::genome::current_dna;

        // [G1] Segmentation: parent CỤC BỘ trong segment
        int g1_seg_size_b = zen::genome::active_cell_count / zen::genome::active_segments;
        int g1_local_i_b = i % g1_seg_size_b;
        int g1_root_b = (i / g1_seg_size_b) * g1_seg_size_b;
        int g1_is_root_b = (g1_local_i_b == 0);
        int g1_local_parent_b = (g1_local_i_b - 1) / zen::genome::active_fan_out;
        int parent = citta_select(g1_is_root_b, i, g1_root_b + g1_local_parent_b);
        int mapped_drawer = (g1_local_i_b - 1) % zen::genome::active_fan_out;

        zen::genome::mandala_grid[parent].indriya_drawers[mapped_drawer] =
            zen::tension::axis_clamp(
                static_cast<int>(zen::genome::mandala_grid[parent]
                                     .indriya_drawers[mapped_drawer]) -
                zen::config::math::TENSION_INC_MANAS);

        zen::genome::mandala_grid[parent]
            .indriya_drawers[zen::config::math::MANAS_DRAWER_ID] =
            zen::tension::axis_clamp(
                static_cast<int>(
                    zen::genome::mandala_grid[parent]
                        .indriya_drawers[zen::config::math::MANAS_DRAWER_ID]) -
                zen::config::math::TENSION_INC_DNA);

        int valid_drawer = (static_cast<unsigned>(mapped_drawer) <
                            zen::config::math::INVARIANT_PILLARS);
        unsigned safe_drawer = mapped_drawer * valid_drawer;

        zen::Byte child_vitality =
            zen::genome::mandala_grid[i].shunyata_void[0];
        zen::Byte child_tension =
            zen::genome::mandala_grid[i]
                .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
        int child_alive = (child_tension < zen::config::math::VOID_FILLED) &
                          ((child_vitality > 0) | (child_tension > 0));

        int nxt_pillar = child_alive;
        zen::genome::mandala_grid[parent].invariant_pillars[safe_drawer] =
            citta_select(valid_drawer, nxt_pillar,
                         zen::genome::mandala_grid[parent]
                             .invariant_pillars[safe_drawer]);
      }

      r_idx +=
          (zen::config::EEPROM_KARMA_SIZE * frame_intact) + (1 * frame_skip);
    }

    // [4] QUAY VÒNG BỘ NHỚ LÕI (Branchless Cyclic Pivot)
    unsigned long leftover = w_idx - r_idx;
    int over_limit = (r_idx >= zen::config::EEPROM_KARMA_SIZE);
    for (unsigned long i = 0; i < zen::config::STREAM_BUFFER_SIZE_MAX; ++i) {
      int copy_cond = (i < leftover) & over_limit;
      stream_buffer[i] =
          citta_select(copy_cond, stream_buffer[r_idx + i], stream_buffer[i]);
    }
    r_idx = citta_select(over_limit, 0, r_idx);
    w_idx = citta_select(over_limit, leftover, w_idx);

    // [DEBUG BEACON] B8: End of tick
    int dbg_fd_b8 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                 zen::config::math::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b8, "[B8] END\n",
                        zen::config::math::BEACON_LEN_B8);

    // ════════════════════════════════════════════════════════

}
} // namespace zen::samsara
