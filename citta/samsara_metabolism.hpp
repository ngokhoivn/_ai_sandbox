// @dukkha: Máy chém Naraka bắt buộc khai báo nỗi đau.
#pragma once
#include "samsara_boot.hpp"

namespace zen::samsara {
inline void phase_metabolism(int &explode_count, int boot_grace_ticks,
                             int dbg_tick) {
  constexpr int DBG_TICK_LIMIT = zen::matrix::debug::DEBUG_TICK_LIMIT;
  // [DEBUG BEACON] B4: Đầu tick (branchless: write to fd=2 khi tick<limit,
  // fd=-1 khi không)
  int dbg_fd_b4 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                               zen::matrix::system::SYS_STDERR, -1);
  zen::syscall::write(dbg_fd_b4, "[B4] TICK\n",
                      zen::matrix::debug::BEACON_LEN_B4);

  // ════════════════════════════════════════════════════════
  // [EVO-66 §Trụ4] QUORUM 2-PASS: Chia mồi công bằng (INV-CORE-131)
  // Pass 1: Đếm số kiến trên mỗi ô lưới
  // ════════════════════════════════════════════════════════
  thread_local unsigned char quorum_grid[zen::matrix::bardo::CAKKHU_H *
                                   zen::matrix::bardo::CAKKHU_W]; // 16KB TLS
  __builtin_memset(quorum_grid, 0, sizeof(quorum_grid));
  for (long qi = 0; qi < zen::genome::active_cell_count; ++qi) {
    zen::genome::current_dna = zen::genome::mandala_grid[qi];
    int qi_gen = (int)zen::genome::current_dna
                     .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
    int qi_alive = -(qi_gen > 0);
    unsigned short qx = 0, qy = 0;
    kaya_alaya_get_coords(qi, &qx, &qy);
    int safe_qx = citta_formula_coord_clamp(qx, zen::matrix::bardo::CAKKHU_W);
    int safe_qy = citta_formula_coord_clamp(qy, zen::matrix::bardo::CAKKHU_H);
    int q_idx = safe_qy * zen::matrix::bardo::CAKKHU_W + safe_qx;
    int q_val = quorum_grid[q_idx];
    q_val = citta_select((q_val < (int)zen::matrix::topology::VOID_FILLED) &
                             qi_alive,
                         q_val + 1, q_val);
    quorum_grid[q_idx] = (unsigned char)q_val;
  }

  // [1] LUÔN MỞ CỬA CHO NHỊP TIM ĐẬP ĐỒNG BỘ MẠNG LƯỚI (A50: chỉ tick active
  // cells)
  for (int i = 0; i < zen::genome::active_cell_count; ++i) {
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

    zen::genome::current_dna = zen::genome::mandala_grid[i];
    int pending_scent_emission = 0;

    int initial_reserve = (int)zen::genome::current_dna
                .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
    int is_spore = -(initial_reserve < (1 << zen::matrix::physiology::SPORE_SHIFT));
    int not_spore = ~is_spore;

    // Khối lượng sẹo đã bị tước bỏ vì nó phá vỡ định luật bảo toàn khối lượng
    // trên g_density_map và vô hiệu hóa hoàn toàn cơ chế Sin Speed di chuyển.

    // Pha 1: Cakkhu Quang Hợp (Chỉ Đọc, KHÔNG di chuyển)
    int ojas = kaya_cakkhu_read_ojas(i);
    // [T6 — Cặp 3×8] Cannibalism: Đói + Đông → ojas cực âm → tension↑ → nổ
    // Xác chết → pheromone → ánh sáng yếu cho survivor (Cặp 8→3→7)
    unsigned short t6_sx = 0, t6_sy = 0;
    kaya_alaya_get_coords(i, &t6_sx, &t6_sy);
    int t6_density = kaya_alaya_get_density((int)t6_sx, (int)t6_sy);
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
    int crush_pressure = crush / zen::matrix::topology::PISTON_FACTOR;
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
      // [EVO-13 §FOSSIL] Kênh Thức Ăn thuần túy (CHỈ Face Mesh, không trộn
      // scent) Lấy thẳng tín hiệu quang học Ojas từ điểm (t6_sx, t6_sy). Ojas
      // này là Tuyến tính.
      int raw_food = kaya_cakkhu_get_ojas(t6_sx, t6_sy);
      // [EVO-66 §Trụ4] Quorum Fair Share: Chia đều cho đồng loại cùng ô
      int q_idx =
          citta_formula_coord_clamp(t6_sy, zen::matrix::bardo::CAKKHU_H) *
              zen::matrix::bardo::CAKKHU_W +
          citta_formula_coord_clamp(t6_sx, zen::matrix::bardo::CAKKHU_W);
      // [EVO-49 #73] Pha loãng vật lý (Thermodynamic Dilution)
      int food_only =
          citta_formula_thermodynamic_dilution(raw_food, quorum_grid[q_idx]);

      // 1. Tính toán lượng Ojas sẽ hút (aortic_feed)
      int raw_ojas_feed = citta_formula_aortic_feed(
          food_only, (int)zen::matrix::topology::VOID_FILLED,
          zen::matrix::physiology::FEED_COMPRESS_SHIFT);

      // 2. Kẹp lượng ăn bằng giới hạn Ngộ Độc (không ăn quá khả năng tiêu hóa)
      int ojas_feed =
          citta_min(raw_ojas_feed, (int)zen::matrix::grazing::TOXIC_THRESHOLD);

      // 3. Trừ đi lượng ĐÃ ĂN từ mặt đất để bảo toàn năng lượng
      kaya_kamma_set_grazing(i, (unsigned char)ojas_feed);

      // ════════════════════════════════════════════════════════
      // [EVO-64] NGỘ ĐỘC CỎ (Toxic Overfeeding)
      // Ojas > TOXIC_THRESHOLD → Phần dư qua Half-Sin → XOR Tension
      // Half-Sin tạo đỉnh Bình Nguyên (plateau), XOR tạo rối loạn nhịp.
      // Ăn ít = sống. Ăn nhiều = rối loạn nhịp tim → chết.
      // ════════════════════════════════════════════════════════
      int toxic_excess = food_only - (int)zen::matrix::grazing::TOXIC_THRESHOLD;
      int toxic_dose =
          citta_half_sin(citta_select(toxic_excess > 0, toxic_excess, 0),
                         (int)zen::matrix::grazing::TOXIC_MAX_DOMAIN,
                         (int)zen::matrix::grazing::TOXIC_SHIFT);
      zen::genome::dna_punish_tension(toxic_dose);

      // > [!WARNING] [EVO-66 AUDIT]
      // `food_only` bị clamp sau khi `ojas_feed` đã được tính ở trên.
      // Tuy nhiên nó chỉ được dùng để quyết định cờ `is_feeding` phía dưới.
      // (food_only > 0 tương đương với TOXIC_THRESHOLD > 0 nên is_feeding vẫn
      // đúng). Kẹp dinh dưỡng: chỉ hấp thụ tối đa TOXIC_THRESHOLD
      food_only =
          citta_min(food_only, (int)zen::matrix::grazing::TOXIC_THRESHOLD);
      // [EVO-55 §5.2] Quang Hợp Liên Tục — Không còn 3 pha (Solar/Lunar)
      int is_feeding = -(food_only > 0);
      int is_starving = ~is_feeding;

      // [EVO-11 §FOSSIL] ① Lõi Tuổi Thọ (Aging Momentum)
      // [EVO-50 §1.4] Thay citta_momentum -> citta_half_sin (Dampened)
      int gen = (int)zen::genome::current_dna
                    .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
      // [EVO-59] Chirality cho Scent Modulation
      int chirality = gen & 1; // 0 = Forward Time (Nam), 1 = Reverse Time (Nữ)
      // [EVO-57 Wave 1] Phá lồng AGING_TAX_MAX. Dùng Hridaya nén trực tiếp trên
      // trục gen.
      enum {
        DAMPENING_COMP_SHIFT = zen::matrix::physiology::TENSION_DAMPENING_FACTOR
      };
      int effective_aging_shift =
          citta_max(0, zen::matrix::physiology::AGING_PARABOLA_SHIFT -
                           DAMPENING_COMP_SHIFT);
      int aging_tax = citta_formula_hridaya_static(
          gen, (int)zen::matrix::topology::VOID_FILLED, effective_aging_shift);

      // [EVO-14 §FOSSIL] ② Stress (Density / 16)
      // [M-12: Gen×Den] Ngưỡng Chịu Đựng Mật Độ (Population Ceiling)
      // Thế hệ càng cao, càng nhạy cảm với sự chật chội.
      int gen_density_penalty =
          gen >> zen::matrix::physiology::GEN_DENSITY_SHIFT;
      int effective_density_shift =
          citta_max(1, (int)zen::matrix::physiology::DENSITY_STRESS_SHIFT -
                           gen_density_penalty);
      int stress_tax = t6_density >> effective_density_shift;

      // [EVO-14 §FOSSIL] ③ Scent (Bipolar & AIP₆ Depth Amplification)
      int raw_scent = kaya_cakkhu_get_scent(t6_sx, t6_sy);
      int net_scent = citta_formula_bipolar_scent(
          raw_scent, zen::matrix::physiology::SCENT_PHASE_MASK,
          zen::matrix::physiology::SCENT_INTEN_MASK,
          zen::matrix::physiology::SCENT_PHASE_SHIFT,
          zen::matrix::physiology::SCENT_BIPOLAR_GRADIENT_BASE);

      // [EVO-14 §FOSSIL] A47 Void Padding cho active_segments
      int safe_segments =
          zen::genome::active_segments + (zen::genome::active_segments == 0);
      int seg_size_m = zen::genome::active_cell_count / safe_segments;
      int depth = i / citta_select(seg_size_m > 0, seg_size_m, 1);

      // [EVO-57 Wave 1] Phá lồng NECRO_SHIFT_MAX
      int depth_penalty =
          citta_half_sin(depth, (int)zen::matrix::topology::VOID_FILLED, 0);
      int safe_necro_shift = citta_max(
          0, zen::matrix::physiology::NECRO_SHIFT_BASE - depth_penalty);
      // [EVO-59] Chirality Necro Modulation
      int raw_scent_tax = net_scent >> safe_necro_shift; // Giữ dấu gốc
      int necro_chirality_shift =
          citta_relaxation_wave_shift((int)reserve, chirality);
      // PEAK_ZONE = 4. Nhạy cảm cực đại (shift=4) → dịch 0. Trơ lì (shift=0) →
      // dịch 4.
      constexpr int32_t CHIRALITY_PEAK =
          zen::matrix::physiology::CHIRALITY_PEAK;
      int chirality_attenuation = CHIRALITY_PEAK - necro_chirality_shift;
      // Tách dấu → dịch abs → ghép dấu (tránh implementation-defined shift trên
      // số âm)
      int abs_scent = citta_abs(raw_scent_tax);
      int attenuated_abs = abs_scent >> chirality_attenuation;
      int scent_sign = citta_sign(raw_scent_tax);
      int scent_tax = -(citta_mask(attenuated_abs, scent_sign > 0) -
                        citta_mask(attenuated_abs, scent_sign < 0));

      // [EVO-11 §FOSSIL] ④ Lõi Năng Lượng (Reserve Momentum)
      // [EVO-57 Wave 1] Phá lồng RESERVE_TAX_MAX.
      int effective_reserve_shift =
          citta_max(0, zen::matrix::physiology::RESERVE_PARABOLA_SHIFT -
                           DAMPENING_COMP_SHIFT);
      int reserve_tax = citta_formula_hridaya_static(
          (int)reserve, (int)zen::matrix::topology::VOID_FILLED,
          effective_reserve_shift);

      // [EVO-13 §FOSSIL] ⑤b Cơn Thèm Khát (Frustration Parabola)
      // Đói + ngửi mùi trail = điên cuồng chen lấn → gia tốc cái chết
      // frustration = scent_nav × hunger >> (COST_DERIV_SHIFT +
      // EXCRETION_SHIFT)
      int phero_val = kaya_cakkhu_get_phero(t6_sx, t6_sy);
      int positive_scent = citta_select(net_scent > 0, net_scent, 0);
      int scent_nav = positive_scent + phero_val;

      // [M-6: Phe×Ten] Mùi hóa học gây hoảng loạn (Cộng hưởng ngột ngạt)
      // scent_nav max ~510 → >>7 → max 3 Tension/tick
      int phero_panic_tax = citta_formula_phero_panic_resonance(
          scent_nav, (int)zen::matrix::topology::VOID_FILLED * 2,
          // = 255 + 255
          zen::matrix::physiology::PHERO_RESONANCE_SHIFT);
      // [EVO-63] Khứu giác Đám đông XOR: Quá hoảng loạn gây ra hiệu ứng Đóng
      // Băng (Freeze) - ĐÃ BÃI BỎ, chuyển sang ADD
      zen::genome::dna_punish_tension(phero_panic_tax);

      int hunger = (int)zen::matrix::topology::VOID_FILLED - (int)reserve;
      // [EVO-59] Chirality Trail Modulation (Đảo Chirality!)
      int trail_chirality_shift =
          citta_relaxation_wave_shift((int)reserve, chirality ^ 1);
      int raw_frustration =
          scent_nav + (hunger >> (zen::matrix::physiology::COST_DERIV_SHIFT +
                                  zen::matrix::physiology::VENOUS_TRAIL_SHIFT));
      int frustration_tax =
          raw_frustration >> (CHIRALITY_PEAK - trail_chirality_shift);

      // =====================================================================
      // [EVO-11/13 §FOSSIL] TỔNG LUẬN THUẾ VÀ NẠP DẠ DÀY (Metabolism)
      // Đây là trái tim của hệ trao đổi chất. Ojas thuần túy quyết định sống
      // chết, trong khi Parabol quyết định Tốc độ/Thuế dự trữ/Cơn điên loạn.
      // =====================================================================

      // [EVO-11 §FOSSIL] BƯỚC 1: TỔNG THUẾ (Effective Starve)
      // Gom 6 yếu tố (Cơ bản + Tuổi già + Chật chội + Khí độc + Gầy/Béo + Điên
      // loạn) Tất cả hội tụ tại 1 điểm duy nhất (Axiom A45). [EVO-52] ⑦ Thuế
      // Khối Lượng Cơ Thể (Size Metabolic Tax)
      int cur_radius =
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
      cur_radius = citta_select(
          cur_radius < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
          (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_radius);
      int size_tax =
          cur_radius >> zen::matrix::physiology::SIZE_METABOLIC_SHIFT;
      // [M-4: Ten×Siz] Thuế béo phì: Tế bào lớn chịu Tension nội tại
      int claustro_tax = citta_formula_claustrophobia_tax(
          cur_radius, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
          zen::matrix::physiology::CLAUSTROPHOBIA_SHIFT);
      zen::genome::dna_punish_tension(claustro_tax);

      // [EVO-55 P2: 1.Ten×2.Res & 3.Sca×2.Res]
      // Đọc Tension và Scar hiện tại để tính thuế Tâm lý học
      int cur_t =
          zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
      int cur_scar =
          zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR];
      int tension_tax =
          cur_t >> zen::matrix::physiology::TENSION_METABOLIC_SHIFT;
      int trauma_tax =
          cur_scar >> zen::matrix::physiology::TRAUMA_METABOLIC_SHIFT;

      // [EVO-62] Thuyết Tương Đối Sinh Học (Relativistic Metabolism /
      // Polymorphic Distributed Computing)
      int life_wave = citta_relaxation_wave_shift(gen, chirality);

      // [2.Res × 3.Sca] Tự chữa lành: Sóng thấp -> Chữa lành siêu tốc
      int natural_healing = citta_formula_natural_healing(
          (int)reserve, life_wave,
          zen::matrix::physiology::NATURAL_HEALING_BASE_SHIFT,
          zen::matrix::physiology::PEAK_LIFE_WAVE);

      // [1.Ten × 3.Sca] Tự hoại: Sóng cao -> Xé rách màng siêu tốc
      int self_mutilation = citta_formula_self_mutilation(
          cur_t, life_wave,
          zen::matrix::physiology::SELF_MUTILATION_BASE_SHIFT);

      // [EVO-55 P3: 4.Den×1.Ten & 4.Den×3.Sca] Áp Lực Không Gian
      // Mật độ láng giềng (0..8) tạo ra Lực Hoảng Loạn (Tension) và Sát thương
      // Vật lý (Scar).
      // 1. Ngột Ngạt (Crowding Panic)
      int crowding_panic = t6_density
                           << zen::matrix::physiology::DENSITY_PANIC_SHIFT;
      zen::genome::dna_punish_tension(crowding_panic);

      // [EVO-55] [8.Phe × 3.Sca] Bỏng Axit (Ăn mòn lớp vỏ)
      int acid_burn = citta_formula_acid_burn(
          abs_scent, zen::matrix::physiology::ACID_BURN_SHIFT);

      // 2. Cân bằng động lực học Sẹo: +Crush +Mutilation +Acid -Healing
      int crush_damage =
          t6_density >> zen::matrix::physiology::DENSITY_CRUSH_SHIFT;
      int net_scar_delta =
          crush_damage + acid_burn + self_mutilation - natural_healing;
      cur_scar = citta_clamp(cur_scar + net_scar_delta, 0,
                             (int)zen::matrix::topology::VOID_FILLED);
      zen::genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR] =
          (zen::Byte)cur_scar;

      // ════════════════════════════════════════════════════════════
      // [EVO-66 §Trụ3] ĐỘNG LỰC HỌC MÀNG (Membrane Dynamics)
      // Ma trận 14×14: Water→Mem(Repair), Phe_B→Mem(Ăn mòn), Heat→Mem(Khô)
      // ════════════════════════════════════════════════════════════
      int water_val = kaya_cakkhu_get_water(t6_sx, t6_sy);

      // [EVO-66] Sửa lỗi Heat: Mặt trời (Heat) là Nghịch đảo của Bóng râm
      // (Ojas)
      int heat_val =
          255 /* [ALGEBRA_CONST] 8-bit sensor max */ -
          raw_food;

      int cur_membrane =
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE];

      // Sát thương Màng: Độc + Nhiệt
      int toxic_dmg =
          phero_val >> zen::matrix::physiology::TOXIC_MEMBRANE_SHIFT;
      int heat_dmg = heat_val >> zen::matrix::physiology::HEAT_MEMBRANE_SHIFT;
      // Phục hồi Màng: Nước
      int m_repair = water_val >> zen::matrix::physiology::WATER_REPAIR_SHIFT;

      int nxt_membrane =
          citta_clamp(cur_membrane + m_repair - toxic_dmg - heat_dmg, 0,
                      (int)zen::matrix::topology::VOID_FILLED);
      zen::genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE] =
          (zen::Byte)nxt_membrane;

      int effective_starve = zen::matrix::physiology::METABOLISM_STARVE_RATE +
                             aging_tax + stress_tax + scent_tax + reserve_tax +
                             frustration_tax + size_tax + tension_tax +
                             trauma_tax;
      effective_starve =
          citta_select(effective_starve > 0, effective_starve, 1);

      // [EVO-66 §Nhóm 2] Ngủ Đông (Emergent Sporulation) — Đóng kén KHI reserve cạn
      effective_starve = citta_select(is_spore, 0, effective_starve);

      // [EVO-66 §Nhóm 2] Q10 Temperature — Nắng gắt đốt năng lượng nhanh hơn
      effective_starve = citta_formula_q10_metabolism(
          effective_starve, heat_val, zen::matrix::physiology::Q10_SHIFT);

      // [EVO-13 §FOSSIL / EVO-57 §6] BƯỚC 2: MẠCH MÁU NGẦM (Aortic Feed)
      // (ojas_feed đã được tính ở BƯỚC 1 để trừ cỏ trên mặt đất)

      // [M-11: Gen×Oja] Aging Metabolism (Chứng Chán Ăn Tuổi Già)
      // [EVO-55 P1] Hridaya Aging: Già → hấp thụ giảm theo đường cong lõm.
      // Tỷ lệ hấp thụ = (max - hridaya(gen)) / max.
      // Gen trẻ: hridaya ≈ 0 → hấp thụ ≈ 100%.
      // Gen già: hridaya → peak → hấp thụ giảm mạnh nhưng CÓ FLOOR > 0.
      int aging_absorption_loss = citta_formula_hridaya_static(
          gen, (int)zen::matrix::topology::VOID_FILLED,
          zen::matrix::physiology::GEN_FEED_PENALTY_SHIFT);
      int effective_ojas_absorbed =
          (ojas_feed *
           ((int)zen::matrix::topology::VOID_FILLED - aging_absorption_loss)) >>
          zen::matrix::system::Q8_SHIFT;

      // [M-13: Oja×Ten] Quang Hợp An Thần (Photosynthesis Calming)
      // > [!WARNING] [EVO-66 AUDIT]
      // `calm_amount` nằm trên `alive_mask`. Kiến chết đói (nxt_r = 0)
      // vẫn có thể gọi hàm giảm Tension. Rất may `is_feeding = 0` khi cạn
      // Reserve nên logic tự triệt tiêu an toàn. Đứng trong ánh sáng và ăn no →
      // căng thẳng xoa dịu.
      int calm_amount =
          (ojas_feed >> zen::matrix::physiology::OJAS_CALM_SHIFT) & is_feeding;
      // [EVO-63] Ojas XOR: Sốc năng lượng hoặc Xoa dịu - ĐÃ BÃI BỎ, chuyển sang
      // SUB
      zen::genome::dna_punish_tension(-calm_amount);

      // [EVO-13 §FOSSIL] BƯỚC 3: GHI SỔ NỢ/CÓ VÀO DẠ DÀY (Reserve Record)
      // [EVO-66 §Pillar1] Tuyệt đối không cộng METABOLISM_FEED_RATE.
      // Năng lượng nhận = năng lượng hút từ đất (INV-CORE-127).
      int feed_net_gain = effective_ojas_absorbed - effective_starve;
      int r_add = citta_clamp((int)reserve + feed_net_gain, 0,
                              (int)zen::matrix::topology::VOID_FILLED);
      int r_sub = citta_clamp((int)reserve - effective_starve, 0,
                              (int)zen::matrix::topology::VOID_FILLED);
      int nxt_r = citta_select(is_feeding, r_add, r_sub);

      // ════════════════════════════════════════════════════════════
      // [EVO-66 §Nhóm1] ĐỘNG LỰC HỌC KÍCH THƯỚC (Size Dynamics)
      // INV: Growth ∝ f(Reserve) × (1 - Size/K) — AIP₆ Logistic 2 biến
      // INV: Growth tiêu hao Reserve — Bảo toàn năng lượng (INV-CORE-127)
      // INV: Atrophy ∝ Scar + Size — Dissipation ∝ Size (Lyapunov)
      // ════════════════════════════════════════════════════════════

      // [1. Res ⬆️ Siz] AIP₆ Logistic 2 biến: growth = hridaya(reserve) * (K -
      // size) >> 8
      int growth_raw = citta_formula_hridaya_static(
          nxt_r, (int)zen::matrix::topology::VOID_FILLED,
          zen::matrix::physiology::SIZE_GROWTH_SHIFT);
      int headroom =
          (int)zen::matrix::topology::VOID_FILLED -
          cur_radius; // cur_radius đã được đọc ở trên (VOID_OFFSET_SIZE)
      int growth = (growth_raw * (int)citta_max(headroom, 0)) >>
                   8; // [ALGEBRA_CONST] Q8 normalize

      // [2. Sca ⬇️ Siz] AIP₇ Chirality + Size Maintenance
      int atrophy_shift =
          citta_max(0, zen::matrix::physiology::SIZE_ATROPHY_SHIFT - life_wave);
      int scar_atrophy = cur_scar >> atrophy_shift;
      int size_maintenance =
          cur_radius >> zen::matrix::physiology::SIZE_MAINTENANCE_SHIFT;
      int atrophy = scar_atrophy + size_maintenance;

      // Tính kích thước mới
      int next_size = cur_radius + growth - atrophy;
      next_size = citta_clamp(next_size,
                              (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
                              (int)zen::matrix::topology::VOID_FILLED);
      zen::genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE] =
          (zen::Byte)next_size;

      // [Bảo toàn năng lượng] Growth tiêu hao Reserve
      int growth_cost = growth
                        << zen::matrix::physiology::SIZE_GROWTH_COST_SHIFT;
      nxt_r = citta_clamp(nxt_r - growth_cost, 0,
                          (int)zen::matrix::topology::VOID_FILLED);

      // [3. Siz ⬆️ Den] Đồng bộ xuống Density Map
      kaya_alaya_set_mass(i, (short)next_size);

      // [EVO-55 §3.5] Bẫy Hư Vô — Đóng băng mọi hành vi khi Reserve = 0
      // [EVO-66 §Trụ3] alive_mask = Reserve > 0 AND Membrane > 0
      int alive_mask = citta_null_mask(nxt_r) & citta_null_mask(nxt_membrane);
      // `alive_mask` phải được AND vào mọi delta phía dưới (Tension, Vel,
      // Scent...)

      zen::genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
          (zen::Byte)nxt_r;

      // [M-15: Oja×Sca] Quang Hợp Chữa Lành (Photosynthesis Healing)
      // Đứng trong ánh sáng và no bụng → vết thương từ từ lành.
      // do_heal = -1 khi cả 2 điều kiện thỏa → scar - 1. Ngược lại → 0.
      int is_well_fed = -(nxt_r >= (int)zen::matrix::physiology::HALF_RESERVE);
      int do_heal = is_feeding & is_well_fed;
      int healed_scar = citta_clamp(cur_scar + do_heal, 0,
                                    (int)zen::matrix::topology::VOID_FILLED);
      zen::genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR] =
          (zen::Byte)healed_scar;

      // [EVO-55 P1 NEW: Sca×Ten] Sẹo Hóa Thạch gây Stress Nền
      // Sẹo càng nhiều → Tension nền càng cao, nhưng NÉN theo Hridaya.
      // Floor > 0: dù 1 vết sẹo cũng tạo ra micro-stress.
      // Ceiling bị nén: 255 sẹo KHÔNG gây 255 tension (diminishing returns).
      int scar_stress = citta_formula_hridaya_static(
                            cur_scar, (int)zen::matrix::topology::VOID_FILLED,
                            zen::matrix::physiology::OJAS_CALM_SHIFT) &
                        alive_mask;
      zen::genome::dna_punish_tension(scar_stress);

      // [EVO-57 §6] ⑦ T7 — Obesity Hypertension (Huyết Áp Béo Phì)
      // Bụng càng no (Reserve tiến về 255), Lực ép càng mạnh. Định luật
      // Laplace. Thay vì 1 cái van (if obese), chúng ta dùng mạch máu ngầm.
      int hypertension_stress =
          citta_formula_hridaya_static(
              nxt_r, (int)zen::matrix::topology::VOID_FILLED,
              zen::matrix::physiology::HYPERTENSION_SHIFT) &
          alive_mask;
      zen::genome::dna_punish_tension(hypertension_stress);

      // [EVO-55 P2: 2.Res×1.Ten] STARVATION AGONY (Cơn Đau Chết Đói)
      // Càng đói (nxt_r thấp), lực ép căng thẳng (Tension) càng vọt lên.
      // Thay thế hàm nxt_r == 0 cứng nhắc cũ bằng một hàm tuyến tính dịch bit.
      int nxt_hunger = (int)zen::matrix::topology::VOID_FILLED - nxt_r;
      int agony_stress =
          (nxt_hunger >> zen::matrix::physiology::STARVATION_AGONY_SHIFT) & not_spore;
      zen::genome::dna_punish_tension(agony_stress);
    }

    // ════════════════════════════════════════════════════════════
    // [PB-7 — EXCRETION PHEROMONE] Cell no thải chất thải hấp dẫn
    // Cường độ ∝ reserve (no nhiều → thải nhiều → hút cell đói)
    // Chi phí: tốn reserve để bài tiết (excretion >> cost_shift)
    // bit7=0 (trail) | bit6..0 = cường độ bài tiết
    // Axiom: A21 (bảo toàn — bài tiết tốn năng lượng), A33 (branchless)
    // ════════════════════════════════════════════════════════════
    {
      // [EVO-57 §6] TĨNH MẠCH (Venous Trail) - Thải Reserve thừa
      int cur_res =
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
      int venous_trail = citta_formula_venous_trail(
          cur_res, zen::matrix::physiology::VENOUS_TRAIL_SHIFT,
          zen::matrix::physiology::SCENT_PHASE_TRAIL_MASK,
          zen::matrix::physiology::SCENT_INTEN_MASK) & not_spore;

      // [EVO-57 §6] MAO MẠCH (Capillary Leak) - Rỉ máu hoảng loạn
      int cur_tension =
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
      int capillary_leak = citta_formula_capillary_leak(
          cur_tension, zen::matrix::physiology::CAPILLARY_PERMEABILITY_SHIFT,
          zen::matrix::physiology::SCENT_PHASE_PANIC_MASK,
          zen::matrix::physiology::SCENT_INTEN_MASK,
          (int)zen::matrix::topology::VOID_FILLED * 2) & not_spore;

      // [EVO-55] [5.Gen × 8.Phe] Mùi Tuổi Tác
      int cur_gen = (int)zen::genome::current_dna
                        .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
      int old_age_scent = citta_formula_old_age_scent(
          cur_gen, zen::matrix::physiology::OLD_AGE_SCENT_SHIFT);
      capillary_leak = capillary_leak + old_age_scent;

      // Mix: [EVO-58 Advaita Tensor] Lực đẩy của Màng Tensegrity tự nhiên loại
      // bỏ giá trị yếu.
      int mixed_scent = citta_max(capillary_leak, venous_trail);

      // [M-2: Siz×Phe] Kích thước khuếch đại mùi bài tiết
      int cur_radius =
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
      int intensity = mixed_scent & zen::matrix::physiology::SCENT_INTEN_MASK;
      int phase = mixed_scent & zen::matrix::physiology::SCENT_PHASE_MASK;
      int amplified = citta_formula_giant_phero(
          intensity, cur_radius,
          (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT);
      int final_scent =
          phase | (amplified & zen::matrix::physiology::SCENT_INTEN_MASK);

      // Chi phí bài tiết tĩnh mạch: tốn reserve (nhưng rỉ máu mao mạch thì
      // không tốn reserve)
      int is_trail = -(capillary_leak == 0);
      int exc_cost =
          (venous_trail >> zen::matrix::physiology::VENOUS_TRAIL_COST_SHIFT) &
          is_trail;
      int res_after = citta_clamp(cur_res - exc_cost, 0,
                                  (int)zen::matrix::topology::VOID_FILLED);
      zen::genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
          (zen::Byte)res_after;

      // Lưu lại để xịt sau khi tính Gió Động Năng
      pending_scent_emission = final_scent;
    }

    // ════════════════════════════════════════════════════════
    // [S6 — EVO-63 Round 23: OVERFED → MIGRATION]
    // > [!WARNING] [BỊ BÃI BỎ TỪ EVO-63 Round 23]
    // > Force Birth (bơm +SHUNYATA_VOID_INC Tension vào kiến không đẻ)
    // > vi phạm A55 Hemodynamic + INV-CORE-UNCAGED. Đã xóa sổ.
    // > Năng lượng thừa xả qua Venous Trail + Migration Boost.
    // > Áp suất mật độ (crowding_panic + density_crush) tự giải quyết.
    // Axiom: A21 (năng lượng đi qua Di cư), A33 (branchless)
    // ════════════════════════════════════════════════════════
    {
      int cur_reserve =
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
      int bt =
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER];
      unsigned short sx = 0, sy = 0;
      kaya_alaya_get_coords(i, &sx, &sy);
      int local_d = kaya_alaya_get_density((int)sx, (int)sy);
      // Wave 5: Diffusion Pressure replaces crowded threshold
      int diffusion_resistance =
          local_d >> zen::matrix::physiology::DENSITY_RESISTANCE_SHIFT;

      // [EVO-51] Wing Amplitude (Biên độ cánh suy giảm theo Tension và Scar)
      int cur_tension =
          zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
      int cur_scar =
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR];
      // [EVO-66 §Trụ3] Đọc kích thước cơ thể cho Gradient Amplitude
      int cur_size =
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
      cur_size = citta_select(
          cur_size < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
          (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_size);
      // [EVO-66 §Trụ3] Gradient Amplitude: base_amp trồi sinh từ kích thước cơ
      // thể half_sin(size, MAX, 0) → Đỉnh Bình Nguyên tại size=128, teo về 0 ở
      // 2 cực size=3 → ~2px, size=10 → ~8px (≡ giá trị cũ), size=128 → ~63px
      int base_amp = citta_half_sin(
          cur_size, (int)zen::matrix::physiology::CELL_RADIUS_MAX,
          0);
      int wing_amp = citta_formula_wing_amplitude(
          cur_reserve, cur_tension, cur_scar,
          zen::matrix::physiology::TENSION_MAX, base_amp,
          zen::matrix::physiology::WING_KINEMATIC_FACTOR);
      // [EVO-66 §Trụ3] Min amplitude = kích thước cơ thể (mù tới mức chỉ thấy
      // chính mình)
      wing_amp = citta_formula_cascade_select(
          -(wing_amp < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT),
          (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, wing_amp) & not_spore;
      int sin_speed = wing_amp >> zen::matrix::physiology::WING_SPEED_SHIFT;
      int mig_boost = citta_formula_migration_pressure(
          cur_reserve, local_d,
          zen::matrix::physiology::DENSITY_RESISTANCE_SHIFT,
          zen::matrix::physiology::MIGRATION_BOOST);
      // [EVO-12 §FOSSIL] Tính Nội Lực (Internal Force) và truyền ra Màng
      // sin_speed ∈ [0,2] → << 1 → [0,4]
      // mig_boost ∈ {0,3} → << 1 → {0,6}
      // Tổng max = 10 → Terminal Velocity = 10 pixels/tick (~0.5s ramp-up)
      // [M-5: Ten×Vel] Panic Flight (Chạy trốn tử thần)
      int flight_boost = citta_formula_panic_flight(
          1,
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION],
          (int)zen::matrix::topology::VOID_FILLED,
          zen::matrix::physiology::PANIC_FLIGHT_SHIFT);
      int internal_force = flight_boost + (sin_speed << 1) + (mig_boost << 1);

      // [EVO-55] [5.Gen × 6.Vel] Lão Suy (Senility Drag)
      int gen_val = (int)zen::genome::current_dna
                        .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
      internal_force = citta_formula_senility_drag(
          gen_val, internal_force,
          zen::matrix::physiology::SENILITY_DRAG_SHIFT);

      // [EVO-55] [3.Sca × 6.Vel] Què Quặt (Cripple)
      internal_force = citta_formula_scar_cripple(
          cur_scar, internal_force,
          zen::matrix::physiology::SCAR_CRIPPLE_SHIFT);

      // [9.Siz × 6.Vel] Viscous Size Drag (Đại lượng vô hướng lượng tử)
      // cur_size đã được đọc ở [EVO-66 §Trụ3] phía trên
      internal_force = citta_formula_viscous_size_drag(
          cur_size, internal_force, zen::matrix::topology::DRAWER_COUNT, 1);

      // > [!WARNING] [EVO-65 AUDIT]
      // ========================================================
      // 🚀 CHUYỂN GIAO Ý ĐỊNH VẬT LÝ XUỐNG CƠ BẮP (INV-EARTH-001)
      // Cơ bắp chỉ nhận lệnh, không tự tính toán.
      // ========================================================
      kaya_kamma_execute_movement(i, wing_amp, internal_force);

      // [EVO-55] [6.Vel × 8.Phe] Gió Động Năng (Wind Dilution)
      int p_intensity =
          pending_scent_emission & zen::matrix::physiology::SCENT_INTEN_MASK;
      int p_phase =
          pending_scent_emission & zen::matrix::physiology::SCENT_PHASE_MASK;
      int wind_diluted_intensity = citta_formula_velocity_wind(
          internal_force, p_intensity,
          zen::matrix::physiology::VELOCITY_WIND_SHIFT);
      int final_wind_scent =
          p_phase |
          (wind_diluted_intensity & zen::matrix::physiology::SCENT_INTEN_MASK);
      kaya_kamma_set_scent(i, (unsigned char)final_wind_scent);

      // [6.Vel × 2.Res] Kinetic Metabolic Tax (Thuế Động Năng)
      int kinetic_tax = citta_formula_kinetic_metabolism(
          internal_force, zen::matrix::physiology::KINETIC_METABOLIC_SHIFT);
      cur_reserve = citta_clamp(cur_reserve - kinetic_tax, 0,
                                (int)zen::matrix::topology::VOID_FILLED);
      zen::genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
          (zen::Byte)cur_reserve;

      // [6.Vel × 3.Sca] Crash Damage (Va Đập Vật Lý)
      int crash_damage = citta_formula_crash_damage(
          internal_force, zen::matrix::physiology::CRASH_DAMAGE_SHIFT);
      cur_scar = citta_clamp(cur_scar + crash_damage, 0,
                             (int)zen::matrix::topology::VOID_FILLED);
      zen::genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR] =
          (zen::Byte)cur_scar;

      // [M-8: Vel×Ten] Kinetic Friction (Ma sát động năng)
      int kinetic_friction = citta_formula_kinetic_friction(
          internal_force, zen::matrix::physiology::KINETIC_FRICTION_SHIFT);
      zen::genome::dna_punish_tension(kinetic_friction);

      // [BẢO TOÀN KHÔNG GIAN] Trả lại vật lý: Kích thước mới là thứ chiếm chỗ
      // Mật Độ
      cur_size = citta_select(
          cur_size < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
          (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_size);
      kaya_alaya_set_mass(i, (short)cur_size);
      kaya_alaya_set_reserve(
          i, zen::genome::current_dna
                 .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]);
      kaya_alaya_set_tension(
          i, zen::genome::current_dna
                 .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION]);
      kaya_alaya_set_scar(
          i, zen::genome::current_dna
                 .shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR]);
      kaya_alaya_set_gen(
          i, zen::genome::current_dna
                 .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN]);

      // [M-1: Sca×Siz] Hình dáng vật lý co rụt theo Sẹo (CHỈ cho display)
      int cur_radius =
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
      cur_radius = citta_select(
          cur_radius < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
          (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_radius);
      int display_size = citta_formula_scar_retraction(
          cur_radius,
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR]);
      kaya_alaya_set_radius(i, (unsigned char)display_size);

      // [EVO-52] SIZE DYNAMICS (Phình to / Co rút theo Reserve)
      {
        int cur_sz =
            (int)zen::genome::current_dna
                .shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
        cur_sz = citta_select(
            cur_sz < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
            (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_sz);

        // [M-10: Gen×Siz] Generational Dwarfism (Lùn hóa Đa Hệ)
        // Thế hệ càng cao, trần kích thước càng giảm.
        int my_gen = (int)zen::genome::current_dna
                         .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
        // [EVO-57] Phá Chiếc Lồng: Trần kích thước không còn là hằng số cứng.
        // Giới hạn tự nhiên = VOID_FILLED (255). Gen già hạn chế trần tự nhiên
        // thông qua Hridaya nén.
        int gen_dwarfism = citta_formula_hridaya_static(
            my_gen, (int)zen::matrix::topology::VOID_FILLED,
            zen::matrix::physiology::GEN_DWARFISM_SHIFT);
        int effective_max_sz =
            citta_max((int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
                      (int)zen::matrix::topology::VOID_FILLED - gen_dwarfism);

        // [EVO-57 §6] Thay thế Threshold Béo Phì bằng phân số nguyên thủy (3/4
        // VOID_FILLED = 191)
        int is_obese_grow =
            -(cur_reserve >= ((int)zen::matrix::topology::VOID_FILLED -
                              ((int)zen::matrix::topology::VOID_FILLED >> 2)));

        // [EVO-55] [2.Res × 9.Siz] Teo Tóp Sinh Tồn
        int starved_size = citta_formula_somatic_atrophy(
            cur_reserve, cur_sz, zen::matrix::physiology::RESERVE_ATROPHY_SHIFT,
            (int)zen::matrix::topology::VOID_FILLED);

        int grown = citta_clamp(
            cur_sz + 1, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
            effective_max_sz);
        int shrunk = citta_clamp(
            starved_size, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
            effective_max_sz);
        int is_starving_shrink =
            -(cur_reserve < (int)zen::matrix::physiology::HALF_RESERVE);

        int nxt_sz =
            citta_select(is_obese_grow, grown,
                         citta_select(is_starving_shrink, shrunk, cur_sz));
        // nxt_sz cũng phải clamp lại một lần cuối phòng trường hợp cur_sz đang
        // > effective_max_sz (khi cha mẹ to đẻ con lùn)
        nxt_sz = citta_clamp(nxt_sz,
                             (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
                             effective_max_sz);
        zen::genome::current_dna
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE] =
            (zen::Byte)nxt_sz;
        kaya_alaya_set_radius(i, (unsigned char)nxt_sz);
      }

      // [EVO-64] Lão Hóa Ngoại Di Truyền (Epigenetic Aging)
      // Chỉ có Tension làm lão suy (cộng thêm tuổi). Mũi tên thời gian là một
      // chiều.
      int final_tension =
          zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
      int age_acceleration =
          final_tension >> zen::matrix::physiology::TENSION_AGING_SHIFT;
      int current_gen =
          zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
      int nxt_gen = current_gen + age_acceleration;
      nxt_gen =
          citta_clamp(nxt_gen, 0, (int)zen::matrix::topology::VOID_FILLED);
      zen::genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] =
          (zen::Byte)nxt_gen;
    }

    // ════════════════════════════════════════════════════════
    // [PB-7 — CELL CYCLE COUNTDOWN] Đếm ngược thai kỳ mỗi tick
    // birth_timer = max(0, birth_timer - 1)
    // Axiom: A33 (branchless), A21 (thời gian là chi phí)
    // ════════════════════════════════════════════════════════
    {
      int bt =
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER];
      int nxt_bt = citta_select(bt > 0, bt - 1, 0);
      zen::genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER] =
          (zen::Byte)nxt_bt;
    }

    // ════════════════════════════════════════════════════════
    // [SEXUAL] COURTSHIP PHEROMONE EMISSION
    // Mọi cell đủ no (reserve >= 128) sẽ phát mùi giới tính
    // ════════════════════════════════════════════════════════
    {
      int my_reserve =
          (int)zen::genome::current_dna
              .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];

      int is_ready = -(my_reserve >= zen::matrix::physiology::HALF_RESERVE);

      int courtship_val = citta_formula_courtship_emit(
          zen::matrix::physiology::SCENT_INTEN_MASK,
          zen::matrix::physiology::SCENT_PHASE_GENESIS_MASK,
          zen::matrix::physiology::SCENT_INTEN_MASK);

      int final_val = courtship_val & is_ready;
      kaya_kamma_set_courtship(i, (unsigned char)final_val);
    }

    // [CP-2 — I/O BOTTLENECK FIX] do_metabolism_heartbeat() đã được
    // chuyển ra cuối tick (dòng ~657). Trước đây nó chạy N lần/tick
    // (N = active_cell_count ≈ 335K), mỗi lần ghi EEPROM = syscall.
    // Gây nghẽn I/O: chỉ 4 ticks/s. Giờ chạy 1 lần/tick cho Cell 0.
    // [EVO-63 Round 14] ĐỒNG BỘ NHỤC THỂ (SHM SYNC)
    // f0 tính toán xong phải ghi ngược lại SHM để HUD và Kamma thấy được sự
    // sống Sử dụng current_dna để tránh lỗi scope biến
    kaya_alaya_set_reserve(
        i, zen::genome::current_dna
               .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]);
    kaya_alaya_set_tension(
        i, zen::genome::current_dna
               .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION]);
    kaya_alaya_set_scar(
        i, zen::genome::current_dna
               .shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR]);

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
