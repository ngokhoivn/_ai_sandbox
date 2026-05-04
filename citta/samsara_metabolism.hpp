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
      if (dna_or == 0) continue; // [BYPASS_LIFE_DEATH]

      zen::genome::current_dna = zen::genome::mandala_grid[i];

      // Khối lượng sẹo đã bị tước bỏ vì nó phá vỡ định luật bảo toàn khối lượng
      // trên g_density_map và vô hiệu hóa hoàn toàn cơ chế Sin Speed di chuyển.

      // Pha 1: Cakkhu Quang Hợp (Đọc từ Nhục Thể)
      int ojas = kaya_cakkhu_read(i);
      // [T6 — Cặp 3×8] Cannibalism: Đói + Đông → ojas cực âm → tension↑ → nổ
      // Xác chết → pheromone → ánh sáng yếu cho survivor (Cặp 8→3→7)
      unsigned short t6_sx = 0, t6_sy = 0;
      kaya_alaya_get_coords(i, &t6_sx, &t6_sy);
      int t6_density = kaya_alaya_get_density((int)t6_sx, (int)t6_sy);
      ojas = citta_formula_t6_cannibalism(
          ojas, t6_density,
          zen::matrix::physiology::ZENO_SCAR_FLOOR,
          zen::matrix::physiology::T6_PENALTY);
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
        // [EVO-41 §4] Kênh Thức Ăn thuần túy (CHỈ Face Mesh, không trộn scent)
        // Lấy thẳng tín hiệu quang học Ojas từ điểm (t6_sx, t6_sy). Ojas này là Tuyến tính.
        int food_only = kaya_cakkhu_get_ojas(t6_sx, t6_sy);
        // [EVO-43 §8] Hệ Quy Chiếu Mặt Trời / Mặt Trăng
        // ☀️ Trực xạ: Ojas > SOLAR_THRESHOLD → nạp tối đa, thuế tối đa
        // 🌙 Ánh Trăng: 0 < Ojas <= SOLAR_THRESHOLD → nạp chậm (LUNAR_FEED_PENALTY)
        // 🌑 Đêm Tối: Ojas <= 0 → không nạp, chỉ tiêu dự trữ
        // [EVO-55 §5.2] Quang Hợp Liên Tục — Không còn 3 pha
        int is_feeding = -(food_only > 0);
        int is_starving = ~is_feeding;
        
        // [EVO-40 §4] ① Lõi Tuổi Thọ (Aging Momentum)
        // [EVO-50 §1.4] Thay citta_momentum -> citta_half_sin (Dampened)
        int gen = (int)zen::genome::current_dna
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
        int aging_momentum = citta_half_sin(gen, (int)zen::matrix::topology::VOID_FILLED, 0);
        // Biên độ bị dìm 256 lần (>> 8). Ta bù trừ bằng cách trừ 8 vào shift.
        enum { DAMPENING_COMP_SHIFT = 8 }; // [BYPASS_MAGIC]
        int vitality = aging_momentum >> citta_max(0, zen::matrix::physiology::AGING_PARABOLA_SHIFT - DAMPENING_COMP_SHIFT);
        int aging_tax = zen::matrix::physiology::AGING_TAX_MAX - citta_select(vitality > zen::matrix::physiology::AGING_TAX_MAX, zen::matrix::physiology::AGING_TAX_MAX, vitality);

        // [EVO-39] ② Stress (Density / 16)
        // [M-12: Gen×Den] Ngưỡng Chịu Đựng Mật Độ (Population Ceiling)
        // Thế hệ càng cao, càng nhạy cảm với sự chật chội.
        int gen_density_penalty = gen >> zen::matrix::physiology::GEN_DENSITY_SHIFT;
        int effective_density_shift = citta_max(1, (int)zen::matrix::physiology::DENSITY_STRESS_SHIFT - gen_density_penalty);
        int stress_tax = t6_density >> effective_density_shift;

        // [EVO-39] ③ Scent (Bipolar & AIP₆ Depth Amplification)
        int raw_scent = kaya_cakkhu_get_scent(t6_sx, t6_sy);
        int net_scent = citta_formula_bipolar_scent(raw_scent,
            zen::matrix::physiology::SCENT_DEATH_MASK,
            zen::matrix::physiology::SCENT_INTEN_MASK);
            
        // [EVO-39 BUG-001] A47 Void Padding cho active_segments
        int safe_segments = zen::genome::active_segments + (zen::genome::active_segments == 0);
        int seg_size_m = zen::genome::active_cell_count / safe_segments;
        int depth = i / citta_select(seg_size_m > 0, seg_size_m, 1);
        int necro_shift = zen::matrix::physiology::NECRO_SHIFT_BASE - citta_select(depth > zen::matrix::physiology::NECRO_SHIFT_MAX, zen::matrix::physiology::NECRO_SHIFT_MAX, depth);
        int scent_tax = -(net_scent >> necro_shift);

        // [EVO-40 §4] ④ Lõi Năng Lượng (Reserve Momentum)
        // [EVO-50 §1.4] Thay citta_momentum -> citta_half_sin để thuế dự trữ chuyển tiếp mượt hơn
        int reserve_momentum = citta_half_sin((int)reserve, (int)zen::matrix::topology::VOID_FILLED, 0);
        // Biên độ bị dìm 256 lần (>> 8). Ta bù trừ bằng cách trừ 8 vào shift.
        int reserve_vitality = reserve_momentum >> citta_max(0, zen::matrix::physiology::RESERVE_PARABOLA_SHIFT - DAMPENING_COMP_SHIFT);
        int reserve_tax = zen::matrix::physiology::RESERVE_TAX_MAX - citta_select(reserve_vitality > zen::matrix::physiology::RESERVE_TAX_MAX, zen::matrix::physiology::RESERVE_TAX_MAX, reserve_vitality);

        // [EVO-41 §4.2b] ⑤b Cơn Thèm Khát (Frustration Parabola)
        // Đói + ngửi mùi trail = điên cuồng chen lấn → gia tốc cái chết
        // frustration = scent_nav × hunger >> (COST_DERIV_SHIFT + EXCRETION_SHIFT)
        int phero_val = kaya_cakkhu_get_phero(t6_sx, t6_sy);
        int positive_scent = citta_select(net_scent > 0, net_scent, 0);
        int scent_nav = positive_scent + phero_val;

        // [M-6: Phe×Ten] Mùi hóa học gây hoảng loạn (Cộng hưởng ngột ngạt)
        // scent_nav max ~510 → >>7 → max 3 Tension/tick
        int phero_panic_tax = citta_formula_phero_panic_resonance(
            scent_nav, 510, // [BYPASS_MAGIC] max(positive_scent) + max(phero_val) = 255 + 255
            zen::matrix::physiology::PHERO_RESONANCE_SHIFT);
        zen::genome::dna_punish_tension(phero_panic_tax);

        int hunger = (int)zen::matrix::topology::VOID_FILLED - (int)reserve;
        int frustration_tax = (scent_nav * hunger) >> (zen::matrix::physiology::COST_DERIV_SHIFT + zen::matrix::physiology::EXCRETION_SHIFT);

        // =====================================================================
        // [EVO-40 §4 / EVO-41] TỔNG LUẬN THUẾ VÀ NẠP DẠ DÀY (Metabolism)
        // Đây là trái tim của hệ trao đổi chất. Ojas thuần túy quyết định sống
        // chết, trong khi Parabol quyết định Tốc độ/Thuế dự trữ/Cơn điên loạn.
        // =====================================================================

        // [EVO-40 §4] BƯỚC 1: TỔNG THUẾ (Effective Starve)
        // Gom 6 yếu tố (Cơ bản + Tuổi già + Chật chội + Khí độc + Gầy/Béo + Điên loạn)
        // Tất cả hội tụ tại 1 điểm duy nhất (Axiom A45).
        // [EVO-52] ⑦ Thuế Khối Lượng Cơ Thể (Size Metabolic Tax)
        int cur_radius = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
        cur_radius = citta_select(cur_radius < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_radius);
        int size_tax = cur_radius >> zen::matrix::physiology::SIZE_METABOLIC_SHIFT;
        // [M-4: Ten×Siz] Thuế béo phì: Tế bào lớn chịu Tension nội tại
        int claustro_tax = citta_formula_claustrophobia_tax(
            cur_radius, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT,
            zen::matrix::physiology::CLAUSTROPHOBIA_WEIGHT);
        zen::genome::dna_punish_tension(claustro_tax);
        int effective_starve = zen::matrix::physiology::METABOLISM_STARVE_RATE
                             + aging_tax + stress_tax + scent_tax + reserve_tax
                             + frustration_tax + size_tax;
        effective_starve = citta_select(effective_starve > 0, effective_starve, 1);

        // [EVO-41 §4] BƯỚC 2: CỬA THU NHẬP (Ojas Feed)
        // Chỉ thức ăn Face Mesh mới làm no bụng. Mùi Pheromone (scent) chỉ dắt đường, KHÔNG THỂ ĂN.
        // [EVO-55] Nguồn Dương Độc Tôn qua Hridaya Static
        int ojas_feed = citta_formula_continuous_feed(
            food_only,
            (int)zen::matrix::topology::VOID_FILLED,
            zen::matrix::physiology::FEED_COMPRESS_SHIFT);
        
        // [M-11: Gen×Oja] Aging Metabolism (Chứng Chán Ăn Tuổi Già)
        // [EVO-55 P1] Hridaya Aging: Già → hấp thụ giảm theo đường cong lõm.
        // Tỷ lệ hấp thụ = (max - hridaya(gen)) / max. 
        // Gen trẻ: hridaya ≈ 0 → hấp thụ ≈ 100%.
        // Gen già: hridaya → peak → hấp thụ giảm mạnh nhưng CÓ FLOOR > 0.
        int aging_absorption_loss = citta_formula_hridaya_static(
            gen, (int)zen::matrix::topology::VOID_FILLED,
            zen::matrix::physiology::GEN_FEED_PENALTY_SHIFT);
        ojas_feed = (ojas_feed * ((int)zen::matrix::topology::VOID_FILLED - aging_absorption_loss))
                    >> zen::matrix::system::Q8_SHIFT;
        
        // [M-13: Oja×Ten] Quang Hợp An Thần (Photosynthesis Calming)
        // Đứng trong ánh sáng và ăn no → căng thẳng xoa dịu.
        int calm_amount = (ojas_feed >> zen::matrix::physiology::OJAS_CALM_SHIFT) & is_feeding;
        zen::genome::dna_punish_tension(-calm_amount);
        
        // [EVO-41 §4] BƯỚC 3: GHI SỔ NỢ/CÓ VÀO DẠ DÀY (Reserve Record)
        // [EVO-55] Ghi Sổ Nợ/Có
        int feed_net_gain = ojas_feed + zen::matrix::physiology::METABOLISM_FEED_RATE - effective_starve;
        int r_add = citta_clamp((int)reserve + feed_net_gain, 0, (int)zen::matrix::topology::VOID_FILLED);
        int r_sub = citta_clamp((int)reserve - effective_starve, 0, (int)zen::matrix::topology::VOID_FILLED);
        int nxt_r = citta_select(is_feeding, r_add, r_sub);
        
        // [EVO-55 §3.5] Bẫy Hư Vô — Đóng băng mọi hành vi khi Reserve = 0
        int alive_mask = citta_null_mask(nxt_r);
        // `alive_mask` phải được AND vào mọi delta phía dưới (Tension, Vel, Scent...)
        
        zen::genome::current_dna
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] = (zen::Byte)nxt_r;

        // [M-15: Oja×Sca] Quang Hợp Chữa Lành (Photosynthesis Healing)
        // Đứng trong ánh sáng và no bụng → vết thương từ từ lành.
        // do_heal = -1 khi cả 2 điều kiện thỏa → scar - 1. Ngược lại → 0.
        int cur_scar = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR];
        int is_well_fed = -(nxt_r >= (int)zen::matrix::physiology::HALF_RESERVE);
        int do_heal = is_feeding & is_well_fed;
        int healed_scar = citta_clamp(cur_scar + do_heal, 0, (int)zen::matrix::topology::VOID_FILLED);
        zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR] = (zen::Byte)healed_scar;

        // [EVO-55 P1 NEW: Sca×Ten] Sẹo Hóa Thạch gây Stress Nền
        // Sẹo càng nhiều → Tension nền càng cao, nhưng NÉN theo Hridaya.
        // Floor > 0: dù 1 vết sẹo cũng tạo ra micro-stress.
        // Ceiling bị nén: 255 sẹo KHÔNG gây 255 tension (diminishing returns).
        int scar_stress = citta_formula_hridaya_static(
            healed_scar, (int)zen::matrix::topology::VOID_FILLED,
            zen::matrix::physiology::OJAS_CALM_SHIFT) & alive_mask;
        zen::genome::dna_punish_tension(scar_stress);

        // [EVO-39] ⑦ T7 — Obesity Gate (Béo phì = Nổ tức thì)
        int is_obese = -(nxt_r >= (int)zen::matrix::physiology::OBESITY_THRESHOLD);
        zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] =
            (zen::Byte)citta_select(is_obese, (int)zen::matrix::topology::VOID_FILLED,
                (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION]);

        // [S1.b] TENSION INCREASE ON STARVATION
        // Bụng rỗng (nxt_r == 0), chịu sát thương TENSION (bơm 4 điểm = PILLARS)
        // [FIX] Bỏ is_starving (dựa trên ojas). Dù đứng trong sáng (ojas > 0)
        // nhưng thuế quá cao làm rỗng bụng thì vẫn phải chết đói!
        int is_empty_stomach = -(nxt_r == 0);
        int starvation_dmg = is_empty_stomach & zen::matrix::topology::INVARIANT_PILLARS;
        
        int cur_t = zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
        int nxt_t = cur_t + starvation_dmg;
        zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] =
            (zen::Byte)citta_clamp(nxt_t, 0, (int)zen::matrix::topology::VOID_FILLED);
      }

      // ════════════════════════════════════════════════════════════
      // [PB-7 — EXCRETION PHEROMONE] Cell no thải chất thải hấp dẫn
      // Cường độ ∝ reserve (no nhiều → thải nhiều → hút cell đói)
      // Chi phí: tốn reserve để bài tiết (excretion >> cost_shift)
      // bit7=0 (trail) | bit6..0 = cường độ bài tiết
      // Axiom: A21 (bảo toàn — bài tiết tốn năng lượng), A33 (branchless)
      // ════════════════════════════════════════════════════════════
      {
        int cur_res = (int)zen::genome::current_dna
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
        int excretion = citta_formula_excretion_pheromone(
            cur_res, zen::matrix::physiology::EXCRETION_SHIFT,
            zen::matrix::physiology::SCENT_INTEN_MASK);

        // [M-9: Ten×Phe] Stress Excretion (Rỉ máu hoảng loạn)
        int cur_tension = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
        int stress_scent = citta_formula_stress_excretion(
            cur_tension, zen::matrix::physiology::STRESS_EXCRETION_THRESHOLD,
            zen::matrix::physiology::STRESS_EXCRETION_SHIFT,
            zen::matrix::physiology::SCENT_DEATH_MASK,
            zen::matrix::physiology::SCENT_INTEN_MASK);

        // Mix: Mùi máu (stress_scent) ghi đè mùi thức ăn (excretion)
        int mixed_scent = citta_select(stress_scent > 0, stress_scent, excretion);

        // [M-2: Siz×Phe] Kích thước khuếch đại mùi bài tiết
        int cur_radius = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
        int intensity = mixed_scent & zen::matrix::physiology::SCENT_INTEN_MASK;
        int polarity = mixed_scent & zen::matrix::physiology::SCENT_DEATH_MASK;
        int amplified = citta_formula_giant_phero(intensity, cur_radius, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT);
        int final_scent = polarity | (amplified & zen::matrix::physiology::SCENT_INTEN_MASK);

        // Chi phí bài tiết: tốn reserve (nhưng rỉ máu do stress thì không tốn reserve)
        int is_trail = -(stress_scent == 0);
        int exc_cost = (excretion >> zen::matrix::physiology::EXCRETION_COST_SHIFT) & is_trail;
        int res_after = citta_clamp(cur_res - exc_cost, 0,
            (int)zen::matrix::topology::VOID_FILLED);
        zen::genome::current_dna
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
            (zen::Byte)res_after;
        // Xịt mùi (máu hoặc trail) lên scent_map
        kaya_kamma_set_scent(i, (unsigned char)final_scent);
      }

      // ════════════════════════════════════════════════════════
      // [S6 — PB-7: OVERFED → MIGRATION hoặc ÉP ĐẺ]
      // Quá no + đông → chạy ra vùng trống (migration boost)
      // Quá no + vắng + timer=0 → bơm tension ép đẻ
      // Quá no + vắng + timer>0 → chờ hồi phục (không bơm)
      // Axiom: A21 (năng lượng phải đi đâu đó), A33 (branchless)
      // ════════════════════════════════════════════════════════
      {
        int cur_reserve = (int)zen::genome::current_dna
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
        int bt = (int)zen::genome::current_dna
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER];
        unsigned short sx = 0, sy = 0;
        kaya_alaya_get_coords(i, &sx, &sy);
        int local_d = kaya_alaya_get_density((int)sx, (int)sy);
        // [02/05 — FIX] Bỏ điều kiện ojas > 0.
        // Cần đẻ khi di cư ra vùng trống (vắng vẻ, ojas=0 nhưng bụng no)
        int overfed = -(cur_reserve >= (int)zen::matrix::topology::VOID_FILLED);
        int crowded = -(local_d >= zen::matrix::physiology::BIRTH_DENSITY_MAX);
        // Vắng + no + timer=0 → bơm tension ép đẻ (giữ S6 gốc)
        int can_birth_now = -(bt == 0);
        int force_birth = overfed & (~crowded) & can_birth_now;
        int overfed_pressure =
            zen::matrix::physiology::SHUNYATA_VOID_INC & force_birth;
        int cur_t_s6 = (int)zen::genome::current_dna
                           .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
        int nxt_t_s6 = cur_t_s6 + overfed_pressure;
        zen::genome::current_dna
            .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] =
            (zen::Byte)citta_select(
                nxt_t_s6 > (int)zen::matrix::topology::VOID_FILLED,
                (int)zen::matrix::topology::VOID_FILLED, nxt_t_s6);

        // [EVO-51] Wing Amplitude (Biên độ cánh suy giảm theo Tension và Scar)
        int cur_tension = zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
        int cur_scar = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR];
        int wing_amp = citta_formula_wing_amplitude(
            cur_reserve, cur_tension, cur_scar,
            zen::matrix::physiology::TENSION_MAX,
            8, 22); // [BYPASS_MAGIC] base_amplitude = 8px, shift_factor = 22
        int sin_speed = wing_amp >> 2; // [BYPASS_MAGIC] Khôi phục hệ số nội lực cũ [0..2]
        int mig_boost = citta_formula_migration_pressure(
            cur_reserve, local_d,
            (int)zen::matrix::topology::VOID_FILLED,
            zen::matrix::physiology::BIRTH_DENSITY_MAX,
            zen::matrix::physiology::MIGRATION_BOOST);
        // [EVO-43] Tính Nội Lực (Internal Force) và truyền ra Màng
        // sin_speed ∈ [0,2] → << 1 → [0,4]
        // mig_boost ∈ {0,3} → << 1 → {0,6}
        // Tổng max = 10 → Terminal Velocity = 10 pixels/tick (~0.5s ramp-up)
        // [M-5: Ten×Vel] Panic Flight (Chạy trốn tử thần)
        int flight_boost = citta_formula_panic_flight(1,
            (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION],
            (int)zen::matrix::topology::VOID_FILLED,
            zen::matrix::physiology::PANIC_FLIGHT_SHIFT);
        int internal_force = flight_boost + (sin_speed << 1) + (mig_boost << 1);

        // [M-8: Vel×Ten] Kinetic Friction (Ma sát động năng)
        int kinetic_friction = citta_formula_kinetic_friction(internal_force, zen::matrix::physiology::KINETIC_FRICTION_SHIFT);
        zen::genome::dna_punish_tension(kinetic_friction);

        kaya_alaya_set_mass(i, (short)internal_force);
        kaya_alaya_set_reserve(i, zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]);
        kaya_alaya_set_tension(i, zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION]);
        kaya_alaya_set_scar(i, zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR]);
        kaya_alaya_set_gen(i, zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN]);

        // [M-1: Sca×Siz] Hình dáng vật lý co rụt theo Sẹo (CHỈ cho display)
        int cur_radius = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
        cur_radius = citta_select(cur_radius < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_radius);
        int display_size = citta_formula_scar_retraction(
            cur_radius,
            (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR]);
        kaya_alaya_set_radius(i, (unsigned char)display_size);

        // [EVO-52] SIZE DYNAMICS (Phình to / Co rút theo Reserve)
        {
          int cur_sz = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
          cur_sz = citta_select(cur_sz < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_sz);
          
          // [M-10: Gen×Siz] Generational Dwarfism (Lùn hóa Đa Hệ)
          // Thế hệ càng cao, trần kích thước càng giảm.
          int my_gen = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
          // [EVO-57] Phá Chiếc Lồng: Trần kích thước không còn là hằng số cứng.
          // Giới hạn tự nhiên = VOID_FILLED (255). Gen già hạn chế trần tự nhiên thông qua Hridaya nén.
          int gen_dwarfism = citta_formula_hridaya_static(my_gen, (int)zen::matrix::topology::VOID_FILLED, zen::matrix::physiology::GEN_DWARFISM_SHIFT);
          int effective_max_sz = citta_max((int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, 
                                           (int)zen::matrix::topology::VOID_FILLED - gen_dwarfism);
                                           
          int is_obese_grow = -(cur_reserve >= (int)zen::matrix::physiology::OBESITY_THRESHOLD);
          int is_starving_shrink = -(cur_reserve < (int)zen::matrix::physiology::HALF_RESERVE);
          int grown = citta_clamp(cur_sz + 1, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, effective_max_sz);
          int shrunk = citta_clamp(cur_sz - 1, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, effective_max_sz);
          int nxt_sz = citta_select(is_obese_grow, grown, citta_select(is_starving_shrink, shrunk, cur_sz));
          // nxt_sz cũng phải clamp lại một lần cuối phòng trường hợp cur_sz đang > effective_max_sz (khi cha mẹ to đẻ con lùn)
          nxt_sz = citta_clamp(nxt_sz, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, effective_max_sz);
          zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE] = (zen::Byte)nxt_sz;
          kaya_alaya_set_radius(i, (unsigned char)nxt_sz);
        }
      }

      // ════════════════════════════════════════════════════════
      // [PB-7 — CELL CYCLE COUNTDOWN] Đếm ngược thai kỳ mỗi tick
      // birth_timer = max(0, birth_timer - 1)
      // Axiom: A33 (branchless), A21 (thời gian là chi phí)
      // ════════════════════════════════════════════════════════
      {
        int bt = (int)zen::genome::current_dna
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
        int my_gen = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
        int my_sex = my_gen & 1; // 1 = Female, 0 = Male
        int my_reserve = (int)zen::genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
        
        int is_ready = -(my_reserve >= zen::matrix::physiology::HALF_RESERVE);
        
        int courtship_val = citta_formula_courtship_emit(
            my_sex, zen::matrix::physiology::SCENT_INTEN_MASK, 
            zen::matrix::physiology::SCENT_DEATH_MASK, 
            zen::matrix::physiology::SCENT_INTEN_MASK);
            
        int final_val = courtship_val & is_ready;
        kaya_kamma_set_courtship(i, (unsigned char)final_val);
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
