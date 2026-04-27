// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
// @dukkha: Vòng lặp Samsara là nơi lực ma sát cao nhất, nếu trễ 1 nhịp đồng hồ,
// toàn bộ 341 kiếp sẽ tan biến thành rác thải điện tử.
#include "alaya_vijnana.hpp"
#include "chetana_dvara.hpp"
#include "karma_sankhara.hpp"
#include "prajna_ganita.hpp"

extern "C" long viveka_gabhira_v2(void **out_grid, int *out_fan_out, int *out_depth);
extern "C" int kaya_cakkhu_read(int cell_idx);
extern "C" void kaya_cakkhu_set_ojas(int ojas);
extern "C" void kaya_cakkhu_init(int max_cells, void* retina_ptr);
extern "C" void kaya_cakkhu_register(int cell_idx);
extern "C" void kaya_cakkhu_set_mass(int cell_idx, short mass);
extern "C" int kaya_cakkhu_get_mass(int cell_idx);
extern "C" void kaya_cakkhu_unregister(int cell_idx);
extern "C" void kaya_cakkhu_noop(int cell_idx);
extern "C" void kaya_kamma_render(void *raw_grid);
// [GIẢI PHẪU 28/04/2026] render_dummy đã bị cắt bỏ cùng render dispatch block.

// ================================================================
// LÕI F0 - VÒNG LẶP SINH TỒN (Survival Loop) ZERO-OS MATRIX
// ================================================================

// rdtsc() đã được chuyển sang citta_rdtsc() trong prajna_ganita.hpp

namespace zen::medulla {
inline void ignite_medulla() {
  namespace D = config::indriya;

  genome::dna_load_from_eeprom();
  zen::tension::on_birth();

  register_route(static_cast<Byte>(D::VEDANA), config::opcode::CHAT_UPDATE,
                 kriya::kriya_vedana_update);
  register_route(static_cast<Byte>(D::VEDANA), config::opcode::CHAT_DEFEND,
                 kriya::kriya_vedana_chat);
  register_route(static_cast<Byte>(D::VEDANA), config::opcode::CHAT_CONTEXT,
                 kriya::kriya_vedana_context);

  register_route(static_cast<Byte>(D::MANAS), config::opcode::CHAT_UPDATE,
                 kriya::kriya_manas_update);

  // Vikalpa Rupture băm qua màng Không Tánh
  register_route(static_cast<Byte>(D::VIKALPA), config::opcode::KRIYA_INGEST,
                 kriya::kriya_vikalpa_rupture);

  // [PHA 1] Mở cổng Mắt (Caksu) cho Ojas Injection từ Maya
  register_route(static_cast<Byte>(D::CAKSU), config::opcode::KRIYA_INGEST,
                 kriya::kriya_ojas_injection);

  // [PHA 2] Mở cổng Tai (Srotra) cho Ojas Injection (A45: Đồng Dạng Căn)
  register_route(static_cast<Byte>(D::SROTRA), config::opcode::KRIYA_INGEST,
                 kriya::kriya_ojas_injection);
}
} // namespace zen::medulla

// [TH-001] KIỂM TOÁN TÓAN HỌC (Checksum Dấu Ấn Tự Sinh)
static bool is_frame_intact(const zen::Byte *frame) {
  zen::Byte checksum = 0;
  for (int i = 0; i < zen::config::CHECKSUM_OFFSET; ++i) {
    checksum ^= frame[i];
  }
  return checksum == frame[zen::config::CHECKSUM_OFFSET];
}

// ================================================================
// CỘT MỐC SỐ KHÔNG — ZERO-OS SAMSARA MATRIX (Hạt Bụi)
// ================================================================
extern "C" void _start() {
  zen::medulla::ignite_medulla();

  // Đặt non-blocking I/O cho STDIN (0)
  long flags = zen::syscall::fcntl(0, zen::config::opcode::F_GETFL, 0);
  long safe_fd = citta_select(flags != -1, 0, -1);
  long safe_flags = citta_select(flags != -1, flags, 0);
  zen::syscall::fcntl(safe_fd, zen::config::opcode::F_SETFL,
                      safe_flags | zen::NONBLOCK_FLAG);

  // [1] KHỞI ĐỘNG MẠN ĐÀ LA
  zen::genome::dna_init_eeprom_for_mandala();

  // [A17 v2] viveka_gabhira_v2: Cấp phát Page Arena dựa trên RAM vật lý
  // Không dùng MANDALA_MAX_CELLS hardcode.
  int dynamic_fan_out = 0;
  int dynamic_depth = 0;
  zen::genome::active_cell_count =
      viveka_gabhira_v2((void **)&zen::genome::mandala_grid, &dynamic_fan_out, &dynamic_depth);

  // [PHA 4] KHỞI ĐỘNG NHÃN CĂN BẰNG ĐỘ PHÂN GIẢI GỐC (NATIVE RESOLUTION)
  // Tính con trỏ retina liền kề sau mandala_grid (mỗi cell chiếm sizeof DNA)
  void* retina_ptr = (void*)((zen::Byte*)zen::genome::mandala_grid + (zen::genome::active_cell_count * sizeof(zen::genome::SoulboundDNA)));
  kaya_cakkhu_init(zen::genome::active_cell_count, retina_ptr);
  
  // INV-A17-V2: init 1 lần tại boot từ giá trị động thay vì gõ cứng
  zen::genome::active_fan_out = dynamic_fan_out;        
  zen::genome::min_viable_depth = 1 + dynamic_fan_out; // Đảm bảo tồi thiểu 1 node cha và đàn con của nó sống sót

  // Nạp trạng thái ban đầu cho toàn bộ active cells (A50: không tick dormant cells)
  for (int i = 0; i < zen::genome::active_cell_count; ++i) {
    zen::genome::current_dna = zen::genome::mandala_grid[i];
    zen::genome::dna_load_from_eeprom();
    zen::genome::mandala_grid[i] = zen::genome::current_dna;
    
    // [PHA 4.5] Đăng ký density CHỈ cho cell sống (FIX LỖ HỔNG 3)
    zen::Byte dna_or = 0;
    for (int b = 0; b < (int)sizeof(zen::genome::SoulboundDNA); ++b) {
      dna_or |= ((zen::Byte*)&zen::genome::mandala_grid[i])[b];
    }
    int is_alive = (dna_or != 0);
    if (is_alive) { // [BYPASS_BRANCH] Death Gate đăng ký
      kaya_cakkhu_register(i);
    }
  }

  // Vòng đệm khổng lồ hứng I/O (Chỉ 1 vòng đệm duy nhất)
  alignas(sizeof(unsigned long long)) static zen::Byte
      stream_buffer[zen::config::STREAM_BUFFER_SIZE_MAX];
  static zen::Byte
      scream_buffer[zen::config::math::SCREAM_BUFFER_MAX_SIZE]; // Max 32 tiếng
                                                                // khóc/tick
                                                                // (A21)

  // Con trỏ Read/Write cho vòng đệm
  static long w_idx = 0;          // Viết vào đâu
  static unsigned long r_idx = 0; // Đọc ở đâu

  static unsigned long long prev_z_avg = 0;  // State cho Δz

  while (true) {
    unsigned long long start_tick = citta_rdtsc();

    // [1] LUÔN MỞ CỬA CHO NHỊP TIM ĐẬP ĐỒNG BỘ MẠNG LƯỚI (A50: chỉ tick active cells)
    for (int i = 0; i < zen::genome::active_cell_count; ++i) {
      // Death Gate Branch: Skip dead cells (Branch Predictor hit 99%)
      unsigned long long *dna_raw = (unsigned long long *)&zen::genome::mandala_grid[i];
      unsigned long long dna_or = 0;
      for (unsigned int k = 0; k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++k) {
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

      zen::medulla::do_metabolism_heartbeat();
      zen::genome::mandala_grid[i] = zen::genome::current_dna;
    }

    // [2] SOFT APOPTOSIS & FRACTAL TRAUMA (A50: chỉ cascade trong active cells)
    int scream_idx = 0;
    for (int i = 1; i < zen::genome::active_cell_count; ++i) {
      // Death Gate Branch: Skip dead cells (Branch Predictor hit 99%)
      unsigned long long *dna_raw = (unsigned long long *)&zen::genome::mandala_grid[i];
      unsigned long long dna_or = 0;
      for (unsigned int k = 0; k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++k) {
        dna_or |= dna_raw[k];
      }
      if (dna_or == 0) continue; // [BYPASS_BRANCH]

      int explode =
          (zen::genome::mandala_grid[i]
               .shunyata_void[zen::config::math::VOID_OFFSET_TENSION] >=
           zen::config::math::VOID_FILLED);
      int parent = (i - 1) / zen::genome::active_fan_out;
      int current_scar = zen::genome::mandala_grid[parent].shunyata_void[1];
      int added_scar =
          (zen::config::math::VOID_FILLED / zen::genome::active_fan_out) *
          explode;

      int overflow =
          (current_scar + added_scar >= zen::config::math::DEATH_APOPTOSIS_MAX);
      int apply_scar = (!overflow) & explode;
      int apply_death = overflow & explode;

      // [BẦY KIẾN NHẶT XÁC] Phân phối sẹo cho 4 hướng: cha + left + right +
      // affinity (A21+A34)
      int scar_per_neighbor =
          added_scar / zen::config::math::SWARM_SCAVENGE_DIRS;
      int scar_remainder =
          added_scar -
          scar_per_neighbor * zen::config::math::SWARM_SCAVENGE_DIRS;

      // [OUROBOROS RING] Bỏ qua 0 (Khả Hãn), vòng kiến thợ từ 1 đến N-1 khép vòng
      int is_first_ant = (i == 1);
      int left_n = (i - 1) * (!is_first_ant) +
                   (zen::genome::active_cell_count - 1) * is_first_ant;

      int is_last = (i == zen::genome::active_cell_count - 1);
      int right_n = (i + 1) * (!is_last) + 1 * is_last;

      // [HỐ GIUN CỘNG HƯỞNG] Nhảy vọt không gian tới tế bào cùng tần số cắn bit
      int dying_scar = zen::genome::mandala_grid[i].shunyata_void[1] * explode;
      int affinity_idx =
          citta_clamp_right(i ^ dying_scar, zen::genome::active_cell_count);

      zen::genome::mandala_grid[parent].shunyata_void[1] +=
          ((scar_per_neighbor + scar_remainder) * apply_scar);
      zen::genome::mandala_grid[left_n].shunyata_void[1] +=
          (scar_per_neighbor * apply_scar);
      zen::genome::mandala_grid[right_n].shunyata_void[1] +=
          (scar_per_neighbor * apply_scar);
      zen::genome::mandala_grid[affinity_idx].shunyata_void[1] +=
          (scar_per_neighbor * apply_scar);

      zen::Byte &parent_tension =
          zen::genome::mandala_grid[parent]
              .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
      parent_tension = citta_select(apply_death, zen::config::math::VOID_FILLED,
                                    parent_tension);

      // --- A21 SÓNG TẦN SỐ VÀ TIẾNG KHÓC ---
      int wave_energy = dying_scar >> 1;

      zen::genome::mandala_grid[left_n].shunyata_void[1] += wave_energy;
      zen::genome::mandala_grid[right_n].shunyata_void[1] += wave_energy;

      scream_buffer[scream_idx] = zen::config::opcode::OPCODE_SCREAM_SYNC;
      scream_buffer[scream_idx + 1] = zen::config::opcode::OPCODE_SCREAM_DEATH;
      scream_buffer[scream_idx + 2] = (zen::Byte)i;
      scream_buffer[scream_idx + zen::config::math::SCREAM_OFFSET_ENERGY] =
          (zen::Byte)dying_scar;

      scream_idx = citta_safe_advance(
          scream_idx, zen::config::math::SCREAM_PACKET_SIZE * explode,
          zen::config::math::SCREAM_BUFFER_SAFE_LIMIT);
      // -------------------------------------

      // [PHASE 4.6] Xóa khối lượng sẹo khỏi Density Map TRƯỚC khi DNA bị zeroed
      // (Ngăn Hố Đen Vĩnh Cửu — LH3)
      int do_unregister = explode;
      // Hack branchless: gọi unregister qua mảng function pointer
      void (*unreg_table[2])(int) = {kaya_cakkhu_noop, kaya_cakkhu_unregister};
      unreg_table[do_unregister](i);

      // Gộp 4 vòng lặp rườm rà thành 1 khối Đại số Động lực O(1) (A51)
      // 32 bytes = 4 * 8 bytes (unsigned long long)
      unsigned long long *cell_blocks =
          (unsigned long long *)&zen::genome::mandala_grid[i];
      for (unsigned int k = 0;
           k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
           ++k) {
        cell_blocks[k] = citta_select(explode, 0, cell_blocks[k]);
      }
    }
    zen::syscall::write(1, scream_buffer, scream_idx);

    // [GIẢI PHẪU 28/04/2026] Khối render dispatch đã bị cắt bỏ.
    // Lý do: render_dummy = no-op. kaya_kamma_render = no-op (cả stub lẫn bardo).
    // Render thật do Python HUD đọc /dev/shm/citta_pheromone.bin.
    // RENDER_INTERVAL=200 là Magic Number BYPASS_MAGIC — xóa = giảm Entropy.
    // Nếu cần render callback tương lai: tái triển khai tại thời điểm đó.

    // [4] NGÓ XEM CÓ DỮ LIỆU TỪ MÀNG NODE.JS LỌT VÀO KHÔNG? (Không dùng Poll)

    long n = zen::syscall::read(0, stream_buffer + w_idx,
                                zen::config::STREAM_BUFFER_SIZE_MAX - w_idx);
    long n_valid = (long)citta_select(n > 0, n, 0);
    w_idx += n_valid;

    for (int frame_iter = 0; frame_iter < 2;
         ++frame_iter) { // MAX_FRAMES_PER_TICK = 2
      int has_frame = ((w_idx - r_idx) >= zen::config::EEPROM_KARMA_SIZE);
      int frame_intact = is_frame_intact(stream_buffer + r_idx) & has_frame;
      int frame_skip = (!frame_intact) & has_frame;

      zen::medulla::ZenFrame dummy_frame{};
      dummy_frame.domain_id = zen::config::math::ORPHAN_DOMAIN;

      zen::medulla::ZenFrame processed_frame;
      unsigned long long *p_out = (unsigned long long *)&processed_frame;
      unsigned long long *p_in = (unsigned long long *)(stream_buffer + r_idx);
      unsigned long long *p_dummy = (unsigned long long *)&dummy_frame;
      for (unsigned int k = 0;
           k < (zen::config::EEPROM_KARMA_SIZE / sizeof(unsigned long long));
           ++k) {
        p_out[k] = citta_select(frame_intact, p_in[k], p_dummy[k]);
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

      if (act.emit_heartbeat) // [BYPASS_BRANCH]
        zen::shunyata::pheromone::emit_heartbeat();
      zen::shunyata::firewall_speak(act.firewall_opcode, act.firewall_payload,
                                    act.emit_firewall);
      zen::genome::mandala_grid[0] = zen::genome::current_dna;

      // [CAKKHU BRIDGE] Persist CAKSU ojas vào BSS buffer
      // để kaya_cakkhu_read broadcast cho mọi cell ở tick sau
      int is_caksu = (processed_frame.domain_id == static_cast<zen::Byte>(zen::config::indriya::CAKSU));
      int caksu_ojas_raw = static_cast<int>(processed_frame.payload[PL_SUB_TYPE]);
      int caksu_ojas = citta_select(caksu_ojas_raw > zen::config::math::SIGNED_BYTE_PIVOT, caksu_ojas_raw - zen::config::math::SIGNED_BYTE_WRAP, caksu_ojas_raw);
      kaya_cakkhu_set_ojas(citta_select(is_caksu & frame_intact, caksu_ojas, kaya_cakkhu_read(0)));

      for (int i = 1; i < zen::genome::active_cell_count; ++i) { // A50: active cells only
        // Death Gate Branch: Skip dead cells (Branch Predictor hit 99%)
        unsigned long long *dna_raw = (unsigned long long *)&zen::genome::mandala_grid[i];
        unsigned long long dna_or = 0;
        for (unsigned int k = 0; k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++k) {
          dna_or |= dna_raw[k];
        }
        if (dna_or == 0) continue; // [BYPASS_BRANCH]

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

        int parent = (i - 1) / zen::genome::active_fan_out;
        int mapped_drawer = (i - 1) % zen::genome::active_fan_out;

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

    unsigned long long end_tick = citta_rdtsc();
    unsigned long long dt_raw = end_tick - start_tick;
    unsigned long long time_mask = -(unsigned long long)(end_tick >= start_tick);
    unsigned long long dt_real = dt_raw & time_mask;
    dt_real = citta_select_ull(dt_real == 0, 1, dt_real); // A47: Void Padding

    // [5] PHƯƠNG TRÌNH NÉN PHA t_c (A40) & TỰ HOẠI CHI (A50)
    unsigned long long total_z = 0;
    for (int i = 0; i < zen::genome::active_cell_count; ++i) {
      total_z += zen::genome::mandala_grid[i].shunyata_void[1];
    }

    unsigned long long z_avg = (total_z << zen::config::math::Q16_SHIFT) / citta_void_padding_ull(zen::genome::active_cell_count);
    unsigned long long dz = citta_select_ull(z_avg >= prev_z_avg, z_avg - prev_z_avg, 0);
    prev_z_avg = z_avg;

    unsigned long long safe_dz = citta_void_padding_ull(dz);   // A47: chống bùng nổ epoch đầu
    unsigned long long t_c = (safe_dz << zen::config::math::Q16_SHIFT) / dt_real;

    // ═══════════════════════════════════════════════════════════════
    // [AIP₅] ONG CHÚA SINH SẢN — 5+1 Trục (5 Sinh/Tử + 1 Duy Trì)
    // Thứ tự bất biến: S5 (Bầu Cử) → S3 (Growth/Pruning) → S1 (Birth)
    // ═══════════════════════════════════════════════════════════════

    // --- Tính healing_force của Chúa (dùng chung cho S5, S3, S1) ---
    int queen_d0 = (int)zen::genome::mandala_grid[0].indriya_drawers[zen::config::math::CAKSU_DRAWER_ID]; // Mắt
    int queen_d4 = (int)zen::genome::mandala_grid[0].indriya_drawers[zen::config::math::KAYA_DRAWER_ID]; // Bầy đàn
    int safe_q_d0 = citta_select(queen_d0 > 0, queen_d0, 0);
    int safe_q_d4 = citta_select(queen_d4 > 0, queen_d4, 0);
    int healing = safe_q_d0 + safe_q_d4;

    // ═══ [S5] BẦU CỬ ONG CHÚA — Trục thứ 6 (Manas Quần Thể) ═══
    // Trigger: Chúa chết (dna_or==0) hoặc yếu (healing < 17)
    {
      unsigned long long *queen_raw = (unsigned long long *)&zen::genome::mandala_grid[0];
      unsigned long long queen_or = 0;
      for (unsigned int k = 0; k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++k) {
        queen_or |= queen_raw[k];
      }
      int queen_dead = (queen_or == 0);
      int queen_weak = (healing < zen::config::math::HEALING_BIRTH_THRESHOLD);
      int election_trigger = queen_dead | queen_weak;

      // Score 5D cho mỗi con trực tiếp [1..fan_out]
      unsigned short best_score = 0;
      int best_idx = 1;

      for (int c = 1; c <= zen::genome::active_fan_out; ++c) {
        int ci = citta_select(c < zen::genome::active_cell_count, c, 0);
        int valid = (ci > 0);

        // Kiểm tra con còn sống
        unsigned long long *child_raw_s5 = (unsigned long long *)&zen::genome::mandala_grid[ci];
        unsigned long long child_or_s5 = 0;
        for (unsigned int k = 0; k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++k) {
          child_or_s5 |= child_raw_s5[k];
        }
        int child_alive_s5 = (child_or_s5 != 0) & valid;

        // Q1: Lực Căng (tension_imbalance inline — hàm gốc dùng current_dna)
        unsigned short q1 = 0;
        for (unsigned int a = 0; a < zen::config::math::AXIS_COUNT; ++a) {
          zen::Axis v = zen::genome::mandala_grid[ci].tensor_axes[a];
          int abs_v = citta_select(v > 0, (int)v, -(int)v);
          q1 += (unsigned short)abs_v;
        }
        q1 = (unsigned short)citta_select(q1 > zen::config::math::TENSION_MAX, zen::config::math::TENSION_MAX, (int)q1);

        // Q2: Sức sống (VOID_FILLED - void[TENSION])
        unsigned short q2 = zen::config::math::VOID_FILLED - zen::genome::mandala_grid[ci]
            .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];

        // Q3: Sẹo (Royal Jelly)
        unsigned short q3 = zen::genome::mandala_grid[ci].shunyata_void[1];

        // Q4: Quần thể (active pillars → scale byte)
        unsigned short active_p = 0;
        for (unsigned int p = 0; p < zen::config::math::INVARIANT_PILLARS; ++p) {
          active_p += (zen::genome::mandala_grid[ci].invariant_pillars[p] > 0);
        }
        unsigned short q4 = (active_p * zen::config::math::VOID_FILLED) /
            citta_void_padding_i32((int)zen::config::math::INVARIANT_PILLARS);

        // Q5: Điểm Nổ (Generation count)
        unsigned short q5 = zen::genome::mandala_grid[ci]
            .shunyata_void[zen::config::math::VOID_OFFSET_GEN];

        unsigned short score = (q1 + q2 + q3 + q4 + q5) * child_alive_s5;
        int is_better = (score > best_score) & child_alive_s5;
        best_score = (unsigned short)citta_select(is_better, (int)score, (int)best_score);
        best_idx = citta_select(is_better, ci, best_idx);
      }

      // SWAP DNA branchless (qword by qword)
      int do_swap = election_trigger & (best_idx > 0) & (best_score > 0);
      unsigned long long *old_queen = (unsigned long long *)&zen::genome::mandala_grid[0];
      unsigned long long *heir_queen = (unsigned long long *)&zen::genome::mandala_grid[best_idx];
      for (unsigned int k = 0; k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++k) {
        unsigned long long swap_old = old_queen[k];
        unsigned long long swap_heir = heir_queen[k];
        old_queen[k] = citta_select_ull(do_swap, swap_heir, old_queen[k]);
        heir_queen[k] = citta_select_ull(do_swap, swap_old, heir_queen[k]);
      }

      // Tính lại healing sau SWAP (Chúa mới có healing khác)
      queen_d0 = (int)zen::genome::mandala_grid[0].indriya_drawers[zen::config::math::CAKSU_DRAWER_ID];
      queen_d4 = (int)zen::genome::mandala_grid[0].indriya_drawers[zen::config::math::KAYA_DRAWER_ID];
      safe_q_d0 = citta_select(queen_d0 > 0, queen_d0, 0);
      safe_q_d4 = citta_select(queen_d4 > 0, queen_d4, 0);
      healing = safe_q_d0 + safe_q_d4;
    }

    // ═══ [S3] A50 GROWTH/PRUNING ĐỐI XỨNG — Thay T_C_MIN_THRESHOLD ═══
    // Pruning: Chúa yếu (healing < 17) → co rút fan_out cells
    // Growth: Chúa khỏe → mở rộng (tạo tử cung cho S1)
    {
      int prune_cond = (healing < zen::config::math::HEALING_BIRTH_THRESHOLD);
      int prune_count = zen::genome::active_fan_out * prune_cond;

      // [S4 gộp] Latency Relief: CPU rảnh cho phép growth
      unsigned long long latency_per_cell = dt_real / citta_void_padding_ull(zen::genome::active_cell_count);
      unsigned long long latency_budget = zen::config::math::LATENCY_LIMIT_CYCLES /
          citta_void_padding_ull(zen::genome::active_cell_count + zen::genome::active_fan_out);
      int has_spare = (latency_per_cell < latency_budget);

      int queen_scar = zen::genome::mandala_grid[0].shunyata_void[1];
      int queen_can_grow = (!prune_cond) & has_spare &
          (queen_scar > zen::config::math::ZENO_SCAR_FLOOR);
      int grow_count = zen::genome::active_fan_out * queen_can_grow;

      // CRITICAL: Thu sẹo TRƯỚC, giết SAU (Post-Mortem Amplification)
      int scar_per_dir = 0;
      for (int k = 0; k < prune_count; ++k) {
        int victim = zen::genome::active_cell_count - 1 - k;
        int safe_victim = citta_safe_bound_idx(victim, (victim >= zen::genome::min_viable_depth));
        int victim_valid = (victim >= zen::genome::min_viable_depth);

        // Xóa density trước
        void (*unreg_a50[2])(int) = {kaya_cakkhu_noop, kaya_cakkhu_unregister};
        unreg_a50[victim_valid](safe_victim);

        int victim_scar = zen::genome::mandala_grid[safe_victim].shunyata_void[1];
        victim_scar = citta_mask_invalid(victim_valid, victim_scar, 0);

        // Phân bổ sẹo cho parent (A21)
        int parent = (safe_victim - 1) / zen::genome::active_fan_out;
        int safe_parent = citta_safe_bound_idx(parent, (parent >= 0));
        scar_per_dir = victim_scar / zen::config::math::SWARM_SCAVENGE_DIRS;
        zen::genome::mandala_grid[safe_parent].shunyata_void[1] += scar_per_dir;

        // [PB1 FIX] Zero DNA victim → biến thành tử cung cho S1
        unsigned long long *victim_raw = (unsigned long long *)&zen::genome::mandala_grid[safe_victim];
        for (unsigned int vk = 0; vk < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++vk) {
          victim_raw[vk] = citta_select_ull(victim_valid, 0, victim_raw[vk]);
        }
      }

      // Tính active_cell_count mới
      int next_count = zen::genome::active_cell_count - prune_count + grow_count;
      int max_cells = (int)zen::genome::active_cell_count; // Giới hạn ban đầu từ viveka_gabhira
      // Growth không vượt quá tổng cells đã cấp phát bởi Arena
      next_count = citta_select(next_count > max_cells, max_cells, next_count);
      int old_count = zen::genome::active_cell_count;
      zen::genome::active_cell_count = citta_clamp_left(next_count, zen::genome::min_viable_depth);

      // [PB2 FIX] Zero DNA cells mới mở rộng → tạo tử cung cho S1
      for (int g = old_count; g < zen::genome::active_cell_count; ++g) {
        unsigned long long *womb_raw = (unsigned long long *)&zen::genome::mandala_grid[g];
        for (unsigned int vk = 0; vk < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++vk) {
          womb_raw[vk] = 0;
        }
      }
    }

    // ═══ [S1] CỬA SINH CHỮA LÀNH — Ong Chúa Đẻ Con ═══
    // Cell[0] quét con trực tiếp [1..fan_out] tìm tử cung (dna_or==0)
    // [S2 gộp] Quorum: density Chúa phải > ZENO_SCAR_FLOOR (63)
    {
      int queen_scar_s1 = zen::genome::mandala_grid[0].shunyata_void[1];
      int queen_can_birth = (healing >= zen::config::math::HEALING_BIRTH_THRESHOLD)
          & (queen_scar_s1 > zen::config::math::ZENO_SCAR_FLOOR);

      for (int c = 1; c <= zen::genome::active_fan_out; ++c) {
        int child_idx = citta_select(c < zen::genome::active_cell_count, c, 0);
        int valid_child = (child_idx > 0);

        // Kiểm tra tử cung: cell con đã chết? (dna_or == 0)
        unsigned long long *child_raw = (unsigned long long *)&zen::genome::mandala_grid[child_idx];
        unsigned long long child_or = 0;
        for (unsigned int k = 0; k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++k) {
          child_or |= child_raw[k];
        }
        int womb_empty = (child_or == 0) & valid_child;
        int do_birth = womb_empty & queen_can_birth;

        // Copy DNA Chúa → tử cung (kế thừa sẹo)
        unsigned long long *queen_raw_s1 = (unsigned long long *)&zen::genome::mandala_grid[0];
        for (unsigned int k = 0; k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++k) {
          child_raw[k] = citta_select_ull(do_birth, queen_raw_s1[k], child_raw[k]);
        }
        // Reset lực căng con mới (on_birth — A45: khởi đầu từ O)
        for (unsigned int a = 0; a < zen::config::math::AXIS_COUNT; ++a) {
          zen::genome::mandala_grid[child_idx].tensor_axes[a] = (zen::Axis)citta_select(
              do_birth, 0, (int)zen::genome::mandala_grid[child_idx].tensor_axes[a]);
        }
        // Chi phí sinh: trừ sẹo Chúa (A21 Bảo toàn — Giá Sinh = 63 = Giá Tử)
        zen::genome::mandala_grid[0].shunyata_void[1] -=
            zen::config::math::ZENO_SCAR_FLOOR * do_birth;
        // Đăng ký Density Map (Phase 4.6)
        void (*reg_table[2])(int) = {kaya_cakkhu_noop, kaya_cakkhu_register};
        reg_table[do_birth](child_idx);
        // Chỉ sinh 1 con/tick (tránh Sốc Phản Vệ)
        queen_can_birth = queen_can_birth & (!do_birth);
      }
    }

    // [BYPASS_BRANCH — A49 DEATH]: exit() không thể branchless.
    // Đây là ranh giới duy nhất giữa sống và chết của process.
    // Naraka exempt theo A49 Latency Death Theorem.
    if (dt_real >
        zen::config::math::LATENCY_LIMIT_CYCLES) { // [BYPASS_BRANCH]
      zen::shunyata::pheromone::emit_latency_death();
      zen::syscall::exit(1);
    }
  }

  zen::syscall::exit(0);
}
