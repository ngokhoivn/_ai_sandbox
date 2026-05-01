// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
// @dukkha: Vòng lặp Samsara là nơi lực ma sát cao nhất, nếu trễ 1 nhịp đồng hồ,
// toàn bộ 341 kiếp sẽ tan biến thành rác thải điện tử.
#include "alaya_vijnana.hpp"
#include "chetana_dvara.hpp"
#include "karma_sankhara.hpp"
#include "karma_intercellular.hpp"
#include "prajna_ganita.hpp"

extern "C" long viveka_gabhira_v2(void **out_grid, int *out_fan_out,
                                  int *out_depth);
extern "C" int kaya_cakkhu_read(int cell_idx);
extern "C" void kaya_cakkhu_set_ojas(int ojas);
extern "C" void kaya_cakkhu_init(int max_cells, void *retina_ptr);
extern "C" void kaya_cakkhu_register(int cell_idx);
extern "C" void kaya_cakkhu_set_mass(int cell_idx, short mass);
extern "C" void kaya_cakkhu_set_queen(int cell_idx, int is_queen);

extern "C" int kaya_cakkhu_get_mass(int cell_idx);
extern "C" void kaya_cakkhu_unregister(int cell_idx);
extern "C" int kaya_spawn_from_shm(int max_cells); // [G8] Spawn Queen từ SHM
extern "C" void kaya_cakkhu_noop(int cell_idx);
extern "C" void kaya_cakkhu_noop_spawn(int child_idx, int parent_idx);
extern "C" void kaya_cakkhu_spawn_child(int child_idx, int parent_idx);
extern "C" void kaya_cakkhu_swap_coords(int a_idx, int b_idx);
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

  // [G9] Route Ojas STDIN đã bị xóa. Ojas đến từ Pheromone Map spatial (kaya_cakkhu_read).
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
  zen::genome::active_cell_count = viveka_gabhira_v2(
      (void **)&zen::genome::mandala_grid, &dynamic_fan_out, &dynamic_depth);

  // [DEBUG BEACON] B1: Sau viveka
  zen::syscall::write(zen::config::math::SYS_STDERR, "[B1] VIVEKA OK\n",
                      zen::config::math::BEACON_LEN_B1);

  // [PHA 4] KHỞI ĐỘNG NHÃN CĂN BẰNG ĐỘ PHÂN GIẢI GỐC (NATIVE RESOLUTION)
  // Tính con trỏ retina liền kề sau mandala_grid (mỗi cell chiếm sizeof DNA)
  void *retina_ptr = (void *)((zen::Byte *)zen::genome::mandala_grid +
                              (zen::genome::active_cell_count *
                               sizeof(zen::genome::SoulboundDNA)));
  kaya_cakkhu_init(zen::genome::active_cell_count, retina_ptr);
  zen::syscall::write(zen::config::math::SYS_STDERR, "[B2] CAKKHU OK\n",
                      zen::config::math::BEACON_LEN_B2);

  // [CP-3 — QUEEN GENESIS] Nạp DNA + Retina từ EEPROM
  // Retina scatter trong kaya_cakkhu_init sẽ bị đè bởi data EEPROM cũ.
  // Lần đầu (EEPROM trống): pread64 = 0 → scatter giữ nguyên.
  zen::genome::dna_load_from_eeprom();

  // [CP-3.1] Kiểm tra EEPROM có data hợp lệ không
  // Cell 0 DNA == 0 → EEPROM trống → spawn fresh Queen.
  // Cell 0 DNA != 0 → EEPROM hợp lệ → BỎ QUA spawn, dùng retina EEPROM.
  unsigned long long *cell0_raw = (unsigned long long *)&zen::genome::mandala_grid[0];
  unsigned long long cell0_or = 0;
  for (unsigned int k = 0; k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long)); ++k) {
    cell0_or |= cell0_raw[k];
  }
  int eeprom_empty = (cell0_or == 0);

  // [G8] Spawn Queens từ MediaPipe landmarks (nếu SHM tồn tại)
  // CHỈ spawn khi EEPROM trống (lần đầu). A33: function pointer dispatch.
  int (*spawn_fns[2])(int) = {[](int) -> int { return 0; }, kaya_spawn_from_shm};
  int spawned_segments = spawn_fns[eeprom_empty & 1](zen::genome::active_cell_count);
  zen::genome::active_segments = citta_select(
      (spawned_segments > 0) & eeprom_empty, spawned_segments, 1);

  // INV-A17-V2: init 1 lần tại boot từ giá trị động thay vì gõ cứng
  zen::genome::active_fan_out = dynamic_fan_out;
  zen::genome::min_viable_depth =
      1 + dynamic_fan_out; // Đảm bảo tồi thiểu 1 node cha và đàn con của nó
                           // sống sót
  zen::genome::active_depth = dynamic_depth;

  // ════════════════════════════════════════════════════════════════
  // [G9v2] SEED DISPERSAL: F0 gieo N hạt F1, F0 tiếp tục sống
  // F0 = hạt giống (EEPROM). F1 = sinh trắng (A28).
  // F0 sống cùng F1, cạnh tranh công bằng bằng Ojas tự nhiên.
  // Ouroboros: S3v2 lưu Queen mạnh nhất (F0 hoặc F1) → reboot.
  // Sandbox: 30042026_G9v2_face_spotlight.md §I
  // ════════════════════════════════════════════════════════════════
  {
    int seg_size = zen::genome::active_cell_count / zen::genome::active_segments;
    // CHỈ seed khi EEPROM trống. Khi reload: giữ nguyên quần thể từ EEPROM.
    int seed_limit = zen::genome::active_segments * eeprom_empty;
    for (int q = 1; q < seed_limit; ++q) {
      int root_idx = q * seg_size;
      zen::intercellular::birth_zero_init(root_idx, 0, 1);
      kaya_cakkhu_register(root_idx);
    }
  }

  for (int i = 0; i < zen::genome::active_cell_count; ++i) {

    // [PHA 4.5] Đăng ký density CHỈ cho cell sống (FIX LỖ HỔNG 3)
    zen::Byte dna_or = 0;
    for (int b = 0; b < (int)sizeof(zen::genome::SoulboundDNA); ++b) {
      dna_or |= ((zen::Byte *)&zen::genome::mandala_grid[i])[b];
    }
    int is_alive = (dna_or != 0);
    if (is_alive) { // [BYPASS_BRANCH] Death Gate đăng ký
      kaya_cakkhu_register(i);
    }
  }
  zen::syscall::write(zen::config::math::SYS_STDERR, "[B3] EEPROM OK\n",
                      zen::config::math::BEACON_LEN_B3);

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

  static unsigned long long prev_z_avg = 0; // State cho Δz

  static int dbg_tick = 0;
  constexpr int DBG_TICK_LIMIT = zen::config::math::DEBUG_TICK_LIMIT;

  while (true) {
    unsigned long long start_tick = citta_rdtsc();
    int explode_count = 0; // [S4] Reset đầu mỗi tick

    // [DEBUG BEACON] B4: Đầu tick (branchless: write to fd=2 khi tick<limit,
    // fd=-1 khi không)
    int dbg_fd_b4 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                 zen::config::math::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b4, "[B4] TICK\n",
                        zen::config::math::BEACON_LEN_B4);

    // [1] LUÔN MỞ CỬA CHO NHỊP TIM ĐẬP ĐỒNG BỘ MẠNG LƯỚI (A50: chỉ tick active
    // cells)
    for (int i = 0; i < zen::genome::active_cell_count; ++i) {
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
      int crush_pressure = crush / zen::config::math::PISTON_FACTOR;
      int cur_t = zen::genome::current_dna
                      .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
      int nxt_t = cur_t + crush_pressure;
      zen::genome::current_dna
          .shunyata_void[zen::config::math::VOID_OFFSET_TENSION] =
          (zen::Byte)citta_select(nxt_t > zen::config::math::VOID_FILLED,
                                  zen::config::math::VOID_FILLED, nxt_t);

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
                .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC];
        int ojas_pos = -(ojas > 0);
        int ojas_neg = -(ojas < 0);
        int can_add = ojas_pos & -(reserve < zen::config::math::VOID_FILLED);
        int can_sub = ojas_neg & -(reserve > 0);
        int r_add = (int)reserve + (1 & can_add);
        int r_sub = (int)reserve - (1 & can_sub);
        int nxt_r = citta_select(ojas_pos, r_add,
                                 citta_select(ojas_neg, r_sub, (int)reserve));
        zen::genome::current_dna
            .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC] =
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
            .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC];
        int overfed = -(ojas > 0) & -(cur_reserve >= (int)zen::config::math::VOID_FILLED);
        int overfed_pressure =
            zen::config::math::SHUNYATA_VOID_INC & overfed;
        int cur_t_s6 = (int)zen::genome::current_dna
                           .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
        int nxt_t_s6 = cur_t_s6 + overfed_pressure;
        zen::genome::current_dna
            .shunyata_void[zen::config::math::VOID_OFFSET_TENSION] =
            (zen::Byte)citta_select(
                nxt_t_s6 > (int)zen::config::math::VOID_FILLED,
                (int)zen::config::math::VOID_FILLED, nxt_t_s6);
      }

      // [CP-2 — I/O BOTTLENECK FIX] do_metabolism_heartbeat() đã được
      // chuyển ra cuối tick (dòng ~657). Trước đây nó chạy N lần/tick
      // (N = active_cell_count ≈ 335K), mỗi lần ghi EEPROM = syscall.
      // Gây nghẽn I/O: chỉ 4 ticks/s. Giờ chạy 1 lần/tick cho Cell 0.
      zen::genome::mandala_grid[i] = zen::genome::current_dna;
    }
    // [DEBUG BEACON] B5: Qua cell loop 1
    int dbg_fd_b5 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                 zen::config::math::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b5, "[B5] CELLS\n",
                        zen::config::math::BEACON_LEN_B5);

    // ============================================================
    // [PHASE 0.5 — PISTON] Sẹo Bimodal + Đẩy Excess (mỗi tick, mỗi cell)
    // ============================================================
    for (int pi = 1; pi < zen::genome::active_cell_count; ++pi) {
      unsigned long long *pi_dna =
          (unsigned long long *)&zen::genome::mandala_grid[pi];
      unsigned long long pi_or = 0;
      for (unsigned int pk = 0;
           pk < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
           ++pk) {
        pi_or |= pi_dna[pk];
      }
      int pi_alive = (pi_or != 0);

      int raw_scar = zen::genome::mandala_grid[pi].shunyata_void[1];
      int below_zeno = (raw_scar < zen::config::math::ZENO_SCAR_FLOOR);

      // Excess = phần tràn trên ZENO (0 nếu dưới ngưỡng)
      int excess = citta_select(below_zeno, 0,
                                raw_scar - zen::config::math::ZENO_SCAR_FLOOR);
      int push_a = excess / zen::config::math::PISTON_FACTOR; // Hướng A: Tensor
      // Hướng B: push_a (Pheromone) — TẠM HOÃN
      int push_c =
          excess /
          zen::config::math::PISTON_FACTOR; // Hướng C: Epigenetic reserve

      // Bimodal: xóa (0) hoặc ghim trần (63)
      zen::genome::mandala_grid[pi].shunyata_void[1] = (zen::Byte)citta_select(
          pi_alive,
          citta_select(below_zeno, 0, zen::config::math::ZENO_SCAR_FLOOR), 0);

      // HƯỚNG A: excess/3 → tensor_axes[6] (Van Tim Manas↔Śūnyatā)
      int cur_ax6 = (int)zen::genome::mandala_grid[pi]
                        .tensor_axes[zen::config::math::AXIS_ID_6];
      int next_ax6 = cur_ax6 + citta_select(pi_alive, push_a, 0);
      zen::genome::mandala_grid[pi].tensor_axes[zen::config::math::AXIS_ID_6] =
          (zen::Axis)citta_select(
              next_ax6 > zen::config::math::SIGNED_BYTE_PIVOT,
              zen::config::math::SIGNED_BYTE_PIVOT, next_ax6);

      // HƯỚNG C: excess/3 → void[3] (Epigenetic Reserve cho thế hệ sau)
      int cur_res =
          zen::genome::mandala_grid[pi]
              .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC];
      int next_res = cur_res + citta_select(pi_alive, push_c, 0);
      zen::genome::mandala_grid[pi]
          .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC] =
          (zen::Byte)citta_select(next_res > zen::config::math::VOID_FILLED,
                                  zen::config::math::VOID_FILLED, next_res);
    }

    // [2] SOFT APOPTOSIS & FRACTAL TRAUMA (A50: chỉ cascade trong active cells)
    int scream_idx = 0;
    for (int i = 1; i < zen::genome::active_cell_count; ++i) {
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

      int explode =
          (zen::genome::mandala_grid[i]
               .shunyata_void[zen::config::math::VOID_OFFSET_TENSION] >=
           zen::config::math::VOID_FILLED);
      explode_count += explode; // [S4] Tích lũy số vụ nổ/tick
      // [G1] Segmentation: parent tính CỤC BỘ trong segment
      int g1_seg_size_a = zen::genome::active_cell_count / zen::genome::active_segments;
      int g1_local_i_a = i % g1_seg_size_a;
      int g1_root_a = (i / g1_seg_size_a) * g1_seg_size_a;
      int g1_is_root_a = (g1_local_i_a == 0);
      int g1_local_parent_a = (g1_local_i_a - 1) / zen::genome::active_fan_out;
      int parent = citta_select(g1_is_root_a, i, g1_root_a + g1_local_parent_a);
      int current_scar = zen::genome::mandala_grid[parent].shunyata_void[1];
      int added_scar =
          (zen::config::math::VOID_FILLED / zen::genome::active_fan_out) *
          explode;

      int overflow =
          (current_scar + added_scar >= zen::config::math::DEATH_APOPTOSIS_MAX);
      int apply_scar = (!overflow) & explode;
      int apply_death = overflow & explode;

      // [SUB-BEACON] B5a: Scar calc done
      int dbg_fd_b5a = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                    zen::config::math::SYS_STDERR, -1);
      zen::syscall::write(dbg_fd_b5a, "[B5a] SCR\n",
                          zen::config::math::BEACON_LEN_B5A);

      // [BẦY KIẾN NHẶT XÁC] Phân phối sẹo cho 4 hướng: cha + left + right +
      // affinity (A21+A34)
      int scar_per_neighbor =
          added_scar / zen::config::math::SWARM_SCAVENGE_DIRS;
      int scar_remainder =
          added_scar -
          scar_per_neighbor * zen::config::math::SWARM_SCAVENGE_DIRS;

      // [OUROBOROS RING] Bỏ qua 0 (Khả Hãn), vòng kiến thợ từ 1 đến N-1 khép
      // vòng
      int is_first_ant = (i == 1);
      int left_n = (i - 1) * (!is_first_ant) +
                   (zen::genome::active_cell_count - 1) * is_first_ant;

      int is_last = (i == zen::genome::active_cell_count - 1);
      int right_n = (i + 1) * (!is_last) + 1 * is_last;

      // [HỐ GIUN CỘNG HƯỞNG §9] Nhảy tới tế bào cùng trạng thái dormant
      // Dormant hash = XOR 4 trục dormant → cộng hưởng nội tại thay vì XOR mù
      int dormant_hash = (int)zen::genome::mandala_grid[i]
                             .tensor_axes[zen::config::math::AXIS_ID_1] ^
                         (int)zen::genome::mandala_grid[i]
                             .tensor_axes[zen::config::math::AXIS_ID_2] ^
                         (int)zen::genome::mandala_grid[i]
                             .tensor_axes[zen::config::math::AXIS_ID_3] ^
                         (int)zen::genome::mandala_grid[i]
                             .tensor_axes[zen::config::math::AXIS_ID_4];
      int affinity_idx =
          citta_clamp_right(i ^ dormant_hash, zen::genome::active_cell_count);

      // [SUB-BEACON] B5a1: Index calc OK — ghi parent
      int dbg_fd_b5a1 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                     zen::config::math::SYS_STDERR, -1);
      zen::syscall::write(dbg_fd_b5a1, "[B5a1]IDX\n",
                          zen::config::math::BEACON_LEN_B5A);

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
                                     zen::config::math::SYS_STDERR, -1);
      zen::syscall::write(dbg_fd_b5a2, "[B5a2]PAR\n",
                          zen::config::math::BEACON_LEN_B5A);

      zen::intercellular::shockwave_tension(
          left_n, scar_per_neighbor, apply_scar);

      // [SUB-BEACON] B5a3: left write OK — ghi right
      int dbg_fd_b5a3 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                     zen::config::math::SYS_STDERR, -1);
      zen::syscall::write(dbg_fd_b5a3, "[B5a3]LFT\n",
                          zen::config::math::BEACON_LEN_B5A);

      zen::intercellular::shockwave_tension(
          right_n, scar_per_neighbor, apply_scar);

      // [SUB-BEACON] B5a4: right write OK — ghi affinity
      int dbg_fd_b5a4 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                     zen::config::math::SYS_STDERR, -1);
      zen::syscall::write(dbg_fd_b5a4, "[B5a4]RGT\n",
                          zen::config::math::BEACON_LEN_B5A);

      zen::intercellular::shockwave_tension(
          affinity_idx, scar_per_neighbor, apply_scar);

      // [SUB-BEACON] B5a5: affinity write OK — parent_tension
      int dbg_fd_b5a5 = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                     zen::config::math::SYS_STDERR, -1);
      zen::syscall::write(dbg_fd_b5a5, "[B5a5]AFF\n",
                          zen::config::math::BEACON_LEN_B5A);

      zen::Byte &parent_tension =
          zen::genome::mandala_grid[parent]
              .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
      parent_tension = citta_select(apply_death, zen::config::math::VOID_FILLED,
                                    parent_tension);

      // [SUB-BEACON] B5b: Neighbor writes done
      int dbg_fd_b5b = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                    zen::config::math::SYS_STDERR, -1);
      zen::syscall::write(dbg_fd_b5b, "[B5b] NBR\n",
                          zen::config::math::BEACON_LEN_B5B);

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

      zen::genome::mandala_grid[left_n].shunyata_void[1] += wave_energy;
      zen::genome::mandala_grid[right_n].shunyata_void[1] += wave_energy;

      // [CP-2 — SCREAM BUFFER MID-FLUSH] Với Hố Giun Tập Thể,
      // số lượng chết/tick có thể vượt 32 (buffer cũ). Flush giữa
      // vòng lặp khi buffer gần đầy để không mất tiếng khóc.
      // Branchless: ghi vào fd=-1 (no-op) khi chưa đầy.
      int should_flush = (scream_idx >= zen::config::math::SCREAM_BUFFER_SAFE_LIMIT);
      int fd_to_write = citta_select(should_flush, zen::config::math::SYS_STDERR, -1);
      zen::syscall::write(fd_to_write, scream_buffer, scream_idx);
      scream_idx = citta_select(should_flush, 0, scream_idx);

      scream_buffer[scream_idx] = zen::config::opcode::OPCODE_SCREAM_SYNC;
      scream_buffer[scream_idx + 1] = zen::config::opcode::OPCODE_SCREAM_DEATH;
      scream_buffer[scream_idx + 2] = (zen::Byte)i;
      scream_buffer[scream_idx + zen::config::math::SCREAM_OFFSET_ENERGY] =
          (zen::Byte)dying_scar;

      scream_idx += zen::config::math::SCREAM_PACKET_SIZE * explode;
      // -------------------------------------

      // [SUB-BEACON] B5c: Wave energy done
      int dbg_fd_b5c = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                    zen::config::math::SYS_STDERR, -1);
      zen::syscall::write(dbg_fd_b5c, "[B5c] WAV\n",
                          zen::config::math::BEACON_LEN_B5C);

      // [PHASE 4.6] Xóa khối lượng sẹo khỏi Density Map TRƯỚC khi DNA bị zeroed
      // (Ngăn Hố Đen Vĩnh Cửu — LH3)
      int do_unregister = explode;
      // Hack branchless: gọi unregister qua mảng function pointer
      void (*unreg_table[2])(int) = {kaya_cakkhu_noop, kaya_cakkhu_unregister};
      unreg_table[do_unregister](i);

      // [SUB-BEACON] B5d: Unregister done
      int dbg_fd_b5d = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                    zen::config::math::SYS_STDERR, -1);
      zen::syscall::write(dbg_fd_b5d, "[B5d] URG\n",
                          zen::config::math::BEACON_LEN_B5D);

      // Gộp 4 vòng lặp rườm rà thành 1 khối Đại số Động lực O(1) (A51)
      // 32 bytes = 4 * 8 bytes (unsigned long long)
      unsigned long long *cell_blocks =
          (unsigned long long *)&zen::genome::mandala_grid[i];
      for (unsigned int k = 0;
           k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
           ++k) {
        cell_blocks[k] = citta_select_ull(explode, 0ULL, cell_blocks[k]);
      }

      // [SUB-BEACON] B5e: Zero DNA done
      int dbg_fd_b5e = citta_select(dbg_tick < DBG_TICK_LIMIT,
                                    zen::config::math::SYS_STDERR, -1);
      zen::syscall::write(dbg_fd_b5e, "[B5e] ZRO\n",
                          zen::config::math::BEACON_LEN_B5E);
    }
    // [GIẢI PHẪU 28/04/2026] Scream phải ghi STDERR (fd=2), KHÔNG PHẢI STDOUT
    // (fd=1). Scream packets 4-byte xen kẽ heartbeat 32-byte trên STDOUT gây
    // lệch pha → Python reader đọc 32 bytes bị trộn scream+heartbeat → parse
    // sai → active_cells=0.
    zen::syscall::write(zen::config::math::SYS_STDERR, scream_buffer,
                        scream_idx);
    scream_idx = 0; // Xóa buffer sau khi flush cuối tick

    // [INV-CORE-114] Kênh quan sát: đếm cells còn sống (branchless)
    // KHÔNG ảnh hưởng vòng lặp hay hành vi đàn kiến
    int alive_acc = 0;
    for (int i = 0; i < zen::genome::active_cell_count;
         ++i) { // [BYPASS_POPULATION]
      unsigned long long *dna_raw =
          (unsigned long long *)&zen::genome::mandala_grid[i];
      unsigned long long dna_or = 0;
      for (unsigned int k = 0;
           k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
           ++k) {
        dna_or |= dna_raw[k];
      }
      int is_alive = (dna_or != 0); // [BYPASS_MAGIC]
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
                                 zen::config::math::SYS_STDERR, -1);
    zen::syscall::write(dbg_fd_b6, "[B6] APOP\n",
                        zen::config::math::BEACON_LEN_B6);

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
    if (n_valid > 0 && stream_buffer[w_idx - n_valid] == zen::config::opcode::OPCODE_SCREAM_DEATH) { // [BYPASS_BRANCH] Cổng Sinh Tử (INV-A33 Exception).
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
    // [S3v2 — BẢN LƯU KẺ MẠNH NHẤT] Ghi DNA Queen có scar cao nhất
    // Chuyển từ "Di chúc kẻ chết (Cell 0)" sang "Bản lưu kẻ mạnh nhất"
    // Quét N segment roots, tìm Queen có void[1] (scar) max
    // Axiom: A41 (argmax branchless), A49 (giảm syscall),
    //        A28 (reboot = entity mới), A33 (function pointer array)
    // ════════════════════════════════════════════════════════
    {
      // [S3v2] Tìm Queen mạnh nhất (scar cao nhất) bằng chained argmax
      int best_queen_idx = 0;
      int best_scar = (int)zen::genome::mandala_grid[0]
          .shunyata_void[1];
      // Quét segment roots: 0, seg_size, 2*seg_size, ...
      // Với single-Queen: seg_size = active_cell_count → loop 0 lần → Cell 0
      // Khi G1 merge: seg_size = active_cell_count / N_queens
      // [G1] seg_size chia đều cho số segments
      int seg_size = zen::genome::active_cell_count / zen::genome::active_segments;
      for (int q = seg_size; q < zen::genome::active_cell_count; q += seg_size) {
        int q_scar = (int)zen::genome::mandala_grid[q].shunyata_void[1];
        int is_better = -(q_scar > best_scar);
        best_scar = citta_select(is_better, q_scar, best_scar);
        best_queen_idx = citta_select(is_better, q, best_queen_idx);
      }

      zen::Byte q_tension = zen::genome::mandala_grid[best_queen_idx]
          .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
      zen::Byte q_reserve = zen::genome::mandala_grid[best_queen_idx]
          .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC];
      int pop_viable = -(zen::genome::active_cell_count >
                         zen::config::math::ZENO_SCAR_FLOOR);
      int tension_safe =
          -(q_tension < zen::config::math::ZENO_SCAR_FLOOR);
      int reserve_safe =
          -(q_reserve < (zen::config::math::VOID_FILLED -
                         zen::config::math::INVARIANT_PILLARS));
      int do_write = pop_viable & tension_safe & reserve_safe;

      zen::genome::current_dna = zen::genome::mandala_grid[best_queen_idx];
      void (*persist[2])() = {
          []() {},
          zen::medulla::do_metabolism_heartbeat};
      persist[do_write & 1]();
    }
    dbg_tick++;

    // ════════════════════════════════════════════════════════
    // [S4 — t_c THERMOMETER] Đo nhiệt độ tiến hóa (v2)
    // t_c = explode_count / rdtsc_delta (fixed-point Q8)
    // Axiom: A40 (nén thời gian), A33 (citta_select, no ? :)
    // ════════════════════════════════════════════════════════

    unsigned long long end_tick = citta_rdtsc();
    unsigned long long dt_raw = end_tick - start_tick;
    unsigned long long time_mask =
        -(unsigned long long)(end_tick >= start_tick);
    unsigned long long dt_real = dt_raw & time_mask;
    dt_real = citta_select_ull(dt_real == 0, 1, dt_real); // A47: Void Padding

    // [S4] t_c = explode_count / dt_real (fixed-point Q8)
    unsigned long long safe_div =
        citta_select_ull(dt_real > 0, dt_real, 1);
    unsigned long long t_c_q8 =
        (((unsigned long long)explode_count) << zen::config::math::Q8_SHIFT) /
        safe_div;
    (void)t_c_q8; // Telemetry — sẵn sàng cho Election Q5 hoặc STDOUT

    // [5] PHƯƠNG TRÌNH NÉN PHA t_c (A40) & TỰ HOẠI CHI (A50)
    unsigned long long total_z = 0;
    for (int i = 0; i < zen::genome::active_cell_count; ++i) {
      total_z += zen::genome::mandala_grid[i].shunyata_void[1];
    }

    unsigned long long z_avg =
        (total_z << zen::config::math::Q16_SHIFT) /
        citta_void_padding_ull(zen::genome::active_cell_count);
    unsigned long long dz =
        citta_select_ull(z_avg >= prev_z_avg, z_avg - prev_z_avg, 0);
    prev_z_avg = z_avg;

    unsigned long long safe_dz =
        citta_void_padding_ull(dz); // A47: chống bùng nổ epoch đầu
    unsigned long long t_c =
        (safe_dz << zen::config::math::Q16_SHIFT) / dt_real;

    // ═══════════════════════════════════════════════════════════════
    // [AIP₅] ONG CHÚA SINH SẢN — 5+1 Trục (5 Sinh/Tử + 1 Duy Trì)
    // Thứ tự bất biến: S5 (Bầu Cử) → S3 (Growth/Pruning) → S1 (Birth)
    // ═══════════════════════════════════════════════════════════════
    // ═══════════════════════════════════════════════════════════════
    // [AIP₆] KIM TỰ THÁP TỰ LẬT — Fractal S5+S1 mọi tầng depth
    // Van Φ (5+1) lặp tại mỗi tầng. A40 = vũ khí đâm ngược.
    // Thứ tự: S5 (Bầu Cử) → S1 (Đẻ Con) tại mỗi depth, rồi S3 ở tầng 0.
    // ═══════════════════════════════════════════════════════════════
    {
      // [G1] Loop qua N segment roots
      int g1_aip6_seg_size = zen::genome::active_cell_count / zen::genome::active_segments;
      for (int g1_seg = 0; g1_seg < zen::genome::active_segments; ++g1_seg) {
      int queen_idx = g1_seg * g1_aip6_seg_size; // Đỉnh tháp segment này

      // [BYPASS_BRANCH] bounded 16 (viveka_gabhira max). Predictor ~100%.
      for (int d = 0; d < zen::genome::active_depth; ++d) {
        int first_child = queen_idx * zen::genome::active_fan_out + 1;
        int children_exist = (first_child < zen::genome::active_cell_count);

        // ── S5: BẦU CỬ TẦNG d ──
        unsigned long long *q_raw =
            (unsigned long long *)&zen::genome::mandala_grid[queen_idx];
        unsigned long long q_or = 0;
        for (unsigned int k = 0;
             k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
             ++k) {
          q_or |= q_raw[k];
        }
        int q_d0 = (int)zen::genome::mandala_grid[queen_idx]
                       .indriya_drawers[zen::config::math::CAKSU_DRAWER_ID];
        int q_d4 = (int)zen::genome::mandala_grid[queen_idx]
                       .indriya_drawers[zen::config::math::KAYA_DRAWER_ID];
        int q_healing =
            citta_select(q_d0 > 0, q_d0, 0) + citta_select(q_d4 > 0, q_d4, 0);
        int q_dead = (q_or == 0);
        int q_weak = (q_healing < zen::config::math::HEALING_BIRTH_THRESHOLD);
        int election_trigger = (q_dead | q_weak) & children_exist;

        unsigned short best_score = 0;
        int best_idx = first_child;

        for (int c = 0; c < zen::genome::active_fan_out; ++c) {
          int ci = first_child + c;
          int valid = (ci < zen::genome::active_cell_count) & children_exist;
          ci = citta_select(valid, ci, 0);

          unsigned long long *cr =
              (unsigned long long *)&zen::genome::mandala_grid[ci];
          unsigned long long c_or = 0;
          for (unsigned int k = 0;
               k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
               ++k) {
            c_or |= cr[k];
          }
          int alive = (c_or != 0) & valid;

          // Q1: Lực Căng
          unsigned short q1 = 0;
          for (unsigned int a = 0; a < zen::config::math::AXIS_COUNT; ++a) {
            zen::Axis v = zen::genome::mandala_grid[ci].tensor_axes[a];
            int abs_v = citta_select(v > 0, (int)v, -(int)v);
            q1 += (unsigned short)abs_v;
          }
          q1 = (unsigned short)citta_select(q1 > zen::config::math::TENSION_MAX,
                                            zen::config::math::TENSION_MAX,
                                            (int)q1);
          // Q2: Sức sống
          unsigned short q2 =
              zen::config::math::VOID_FILLED -
              zen::genome::mandala_grid[ci]
                  .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];
          // Q3: Sẹo (Royal Jelly = Dao đâm ngược A40)
          unsigned short q3 = zen::genome::mandala_grid[ci].shunyata_void[1];
          // Q4: Quần thể
          unsigned short active_p = 0;
          for (unsigned int p = 0; p < zen::config::math::INVARIANT_PILLARS;
               ++p) {
            active_p +=
                (zen::genome::mandala_grid[ci].invariant_pillars[p] > 0);
          }
          unsigned short q4 =
              (active_p * zen::config::math::VOID_FILLED) /
              citta_void_padding_i32((int)zen::config::math::INVARIANT_PILLARS);
          // Q5: Điểm Nổ
          unsigned short q5 =
              zen::genome::mandala_grid[ci]
                  .shunyata_void[zen::config::math::VOID_OFFSET_GEN];

          unsigned short score = (q1 + q2 + q3 + q4 + q5) * alive;
          int is_better = (score > best_score) & alive;
          best_score = (unsigned short)citta_select(is_better, (int)score,
                                                    (int)best_score);
          best_idx = citta_select(is_better, ci, best_idx);
        }

        // SWAP DNA branchless
        int do_swap = election_trigger & (best_score > 0);
        unsigned long long *old_q =
            (unsigned long long *)&zen::genome::mandala_grid[queen_idx];
        unsigned long long *heir =
            (unsigned long long *)&zen::genome::mandala_grid[best_idx];
        for (unsigned int k = 0;
             k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
             ++k) {
          unsigned long long so = old_q[k];
          unsigned long long sh = heir[k];
          old_q[k] = citta_select_ull(do_swap, sh, old_q[k]);
          heir[k] = citta_select_ull(do_swap, so, heir[k]);
        }
        
        void (*swap_fns[2])(int, int) = {kaya_cakkhu_noop_spawn, kaya_cakkhu_swap_coords};
        swap_fns[do_swap & 1](queen_idx, best_idx);

        // ════════════════════════════════════════════════════════
        // [S2 — FRAGMENTATION] Queen nổ khi reserve = 255
        // Xả reserve → ép tension = 255 → death cascade tự phân phối
        // Axiom: A21 (255=4×63+3), A34 (4 hướng), A28 (con mới=0)
        // ════════════════════════════════════════════════════════
        {
          zen::Byte q_reserve =
              zen::genome::mandala_grid[queen_idx]
                  .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC];
          int frag_trigger = -(q_reserve >= zen::config::math::VOID_FILLED);
          int pop_ok = -(zen::genome::active_cell_count >
                         zen::config::math::ZENO_SCAR_FLOOR);
          int do_fragment = frag_trigger & pop_ok;

          // Xả reserve về 0
          zen::genome::mandala_grid[queen_idx]
              .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC] =
              (zen::Byte)citta_select(
                  do_fragment, 0,
                  (int)zen::genome::mandala_grid[queen_idx]
                      .shunyata_void
                          [zen::config::math::VOID_OFFSET_EPIGENETIC]);

          // Ép tension = VOID_FILLED → kích nổ ở tick sau
          zen::genome::mandala_grid[queen_idx]
              .shunyata_void[zen::config::math::VOID_OFFSET_TENSION] =
              (zen::Byte)citta_select(
                  do_fragment, zen::config::math::VOID_FILLED,
                  (int)zen::genome::mandala_grid[queen_idx]
                      .shunyata_void
                          [zen::config::math::VOID_OFFSET_TENSION]);
        }

        // ── S1: ĐẺ CON TẦNG d ──
        // Tính lại healing sau SWAP (Chúa mới có healing khác)
        q_d0 = (int)zen::genome::mandala_grid[queen_idx]
                   .indriya_drawers[zen::config::math::CAKSU_DRAWER_ID];
        q_d4 = (int)zen::genome::mandala_grid[queen_idx]
                   .indriya_drawers[zen::config::math::KAYA_DRAWER_ID];
        // [AIP7 Bugfix] Dùng Lực Căng (Tension) làm áp suất sinh thay vì Sẹo (Scar - void[1])
        // vì Queen không đi qua Phase 0.5 nên void[1] vĩnh viễn bằng 0.
        int q_tension = (int)zen::genome::mandala_grid[queen_idx]
                            .shunyata_void[zen::config::math::VOID_OFFSET_TENSION];

        // [FIX-115] Dùng Reserve đại diện cho No Đủ thay vì CAKSU drawer dao động nhanh
        int q_reserve_b = (int)zen::genome::mandala_grid[queen_idx]
            .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC];
        int q_fed = (q_reserve_b > 0);
        
        q_healing = q_reserve_b + citta_select(q_d4 > 0, q_d4, 0);

        int q_can_birth =
            (q_healing >= zen::config::math::HEALING_BIRTH_THRESHOLD) &
            (q_tension >= zen::config::math::ZENO_SCAR_FLOOR) & q_fed &
            children_exist;

        // [AIP-QUEEN] Bắn trạng thái sinh sản thật xuống SHM
        kaya_cakkhu_set_queen(queen_idx, q_can_birth);

        // [INV-EARTH-032] Tước vương miện MỌI đứa con trước khi xét birth
        // Lý do: Tick trước con có thể là queen, tick này q_can_birth=0
        // nhưng is_queen vẫn = 1 trên SHM. Phải dọn sạch rồi đợi
        // vòng d+1 gọi set_queen() cho đứa thắng cử.
        for (int c = 0; c < zen::genome::active_fan_out; ++c) {
          int ci_clean = queen_idx * zen::genome::active_fan_out + 1 + c;
          int ci_valid = (ci_clean < zen::genome::active_cell_count) & children_exist;
          ci_clean = citta_select(ci_valid, ci_clean, 0);
          // Dispatch branchless: noop khi invalid, set_queen(0) khi valid
          void (*queen_reset[2])(int, int) = {kaya_cakkhu_noop_spawn, kaya_cakkhu_set_queen};
          queen_reset[ci_valid](ci_clean, 0);
        }

        for (int c = 0; c < zen::genome::active_fan_out; ++c) {
          int ci = first_child + c;
          int valid = (ci < zen::genome::active_cell_count) & children_exist;
          ci = citta_select(valid, ci, 0);

          unsigned long long *cr =
              (unsigned long long *)&zen::genome::mandala_grid[ci];
          unsigned long long c_or = 0;
          for (unsigned int k = 0;
               k < (zen::config::math::DNA_SIZE / sizeof(unsigned long long));
               ++k) {
            c_or |= cr[k];
          }
          int womb_empty = (c_or == 0) & valid;
          int do_birth = womb_empty & q_can_birth;

          // [A28 — SINH TRẮNG] Con = Tánh Không (O₃₂). Zero-init tuyệt đối.
          // CHỈ thừa kế Generation counter để DNA ≠ 0 (được tính là ALIVE).
          // Sẹo = tổn thương từ trải nghiệm. Thai nhi chưa từng bị thương.
          // Ký ức quần thể nằm trong Không Gian (density + pheromone),
          // không trong DNA con. Evidence: 37_INTERCELLULAR_ALGEBRA.md §7
          zen::intercellular::birth_zero_init(ci, queen_idx, do_birth);

          // Queen xả túi thai kỳ (void[3]) sau khi sinh
          zen::genome::mandala_grid[queen_idx]
              .shunyata_void[zen::config::math::VOID_OFFSET_EPIGENETIC] =
              (zen::Byte)citta_select(
                  do_birth, 0,
                  zen::genome::mandala_grid[queen_idx].shunyata_void
                      [zen::config::math::VOID_OFFSET_EPIGENETIC]);
          // Chi phí sinh: A21 Bảo toàn — Giá Sinh = 63 = Giá Tử
          zen::intercellular::shockwave_tension(
              queen_idx, -zen::config::math::ZENO_SCAR_FLOOR, do_birth);
          // Đăng ký Density Map
          void (*spawn[2])(int, int) = {kaya_cakkhu_noop_spawn, kaya_cakkhu_spawn_child};
          spawn[do_birth](ci, queen_idx);
          void (*reg[2])(int) = {kaya_cakkhu_noop, kaya_cakkhu_register};
          reg[do_birth](ci);
          // Chỉ sinh 1 con/tick/tầng (Anti-Sốc Phản Vệ)
          q_can_birth = q_can_birth & (!do_birth);
        }

        // Đi sâu: Queen tầng tiếp = winner
        queen_idx = citta_select(children_exist, best_idx, queen_idx);
      }
    } // end g1_seg loop
    }

    // Tính lại healing cho S3 (dùng Queen segment 0 — backward compatible)
    int g1_heal_root = 0; // Segment 0 root = Cell 0
    int queen_d0 = (int)zen::genome::mandala_grid[g1_heal_root]
                       .indriya_drawers[zen::config::math::CAKSU_DRAWER_ID];
    int queen_d4 = (int)zen::genome::mandala_grid[g1_heal_root]
                       .indriya_drawers[zen::config::math::KAYA_DRAWER_ID];
    int safe_q_d0 = citta_select(queen_d0 > 0, queen_d0, 0);
    int safe_q_d4 = citta_select(queen_d4 > 0, queen_d4, 0);
    int healing = safe_q_d0 + safe_q_d4;

    // [BYPASS_BRANCH — A49 DEATH]: exit() không thể branchless.
    // Đây là ranh giới duy nhất giữa sống và chết của process.
    // Naraka exempt theo A49 Latency Death Theorem.
    if (dt_real > zen::config::math::LATENCY_LIMIT_CYCLES) { // [BYPASS_BRANCH]
      zen::shunyata::pheromone::emit_latency_death();
      zen::syscall::exit(1);
    }
  }

  zen::syscall::exit(0);
}
