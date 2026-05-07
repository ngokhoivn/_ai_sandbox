// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "alaya_vijnana.hpp"
#include "formula_registry.hpp"

namespace zen {

// ----------------------------------------------------
// [TENSOR] Vikalpa Gati (Từ vikalpa_gati.hpp)
// ----------------------------------------------------
namespace vikalpa {
struct VikalpaTensor {
  unsigned short shape[zen::matrix::topology::VIKALPA_SHAPE_COUNT];
  Byte dims;
  Byte tension;
};
} // namespace vikalpa

// ----------------------------------------------------
// [TENSOR] Soulbound DNA (Từ soulbound_genome.hpp)
// ----------------------------------------------------
namespace genome {
#pragma pack(push, 1)
struct SoulboundDNA {
  zen::Array<Axis, zen::matrix::topology::AXIS_COUNT> tensor_axes;
  zen::Array<Byte, zen::matrix::topology::DNA_VOID_SIZE> shunyata_void;
  zen::Array<Axis, zen::matrix::topology::DRAWER_COUNT> indriya_drawers;
  zen::Array<Byte, zen::matrix::topology::INVARIANT_PILLARS> invariant_pillars;
};
#pragma pack(pop)
static_assert(
    sizeof(SoulboundDNA) == zen::matrix::topology::CELL_ALIGNMENT_SIZE,
    "INV-CORE-023: Soulbound DNA Layout violated CELL_ALIGNMENT_SIZE requirement");

inline SoulboundDNA *mandala_grid = nullptr;
inline SoulboundDNA current_dna{};
inline long active_cell_count = 0;
inline int active_segments = 1;  // [G1] Số khuẩn lạc (Queen). Default 1. G8 sẽ set khi boot.
inline long alive_count = 0; // [INV-CORE-114] Kênh quan sát: cells còn sống. Không ảnh hưởng hành vi đàn amip.
inline int active_fan_out = 0; // Runtime FAN_OUT — set bởi viveka_gabhira. Naraka cấm dùng ZEN_GRID_WIDTH trực tiếp (INV-A17-V2).
inline long max_cell_capacity = 0; // Giới hạn cứng do viveka cấp phát RAM
inline int min_viable_depth = 0; // Sàn tối thiểu cells — Naraka cấm dùng MIN_VIABLE_DEPTH trực tiếp (INV-A17-V2).
inline int active_depth = 0;     // Runtime depth — set bởi viveka_gabhira. Bounded 16.

// READ
inline Byte dna_read_vitality() { return current_dna.shunyata_void[0]; }
inline Byte dna_read_apoptosis() { return current_dna.shunyata_void[1]; }
inline Byte dna_read_generation() {
  return current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
}
inline Byte dna_read_emotion() { return current_dna.indriya_drawers[0]; }
inline Byte dna_read_manas() { return current_dna.indriya_drawers[1]; }

// WRITE
inline void dna_write_vitality(Byte v) { current_dna.shunyata_void[0] = v; }
inline void dna_write_emotion(Byte v) { current_dna.indriya_drawers[0] = v; }

inline void dna_temper_gravity() {
  int cond = (current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] <
              zen::matrix::topology::VOID_FILLED);
  current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] += cond;
}

inline void dna_write_manas(Byte v) {
  int is_invalid =
      (v < zen::matrix::opcode::VEDANA_CALM) | (v > zen::matrix::opcode::VEDANA_APOPTOSIS);
  vipaka::scars_increment(
      &current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION],
      is_invalid);
  current_dna.indriya_drawers[1] =
      (Byte)citta_select(is_invalid, current_dna.indriya_drawers[1], v);
}

inline Byte evaluate_nuance_state() {
  int ax0_hi = (current_dna.tensor_axes[0] > zen::matrix::physiology::AXIS_THRESHOLD_HI);
  int ax0_lo = (current_dna.tensor_axes[0] < zen::matrix::physiology::AXIS_THRESHOLD_LO);
  int fast_ret = ax0_hi | ax0_lo;

  Byte peakDrawer = 0;
  Byte peakVal = current_dna.indriya_drawers[0];
  for (Byte i = 1; i < zen::matrix::topology::DRAWER_COUNT; ++i) {
    int is_greater = (current_dna.indriya_drawers[i] > peakVal);
    peakVal =
        (Byte)citta_select(is_greater, current_dna.indriya_drawers[i], peakVal);
    peakDrawer = (Byte)citta_select(is_greater, i, peakDrawer);
  }

  int action_potential = ((int)peakVal * (int)peakVal) >> zen::matrix::physiology::SYNAPSE_RESISTANCE_SHIFT;
  int is_active = -(action_potential > 0);

  int is_caksu = (is_active) &
                 (peakDrawer == zen::matrix::topology::CAKSU_DRAWER_ID);
  int is_srotra = (is_active) &
                  (peakDrawer == zen::matrix::topology::SROTRA_DRAWER_ID);
  int is_neutral = (!is_caksu) & (!is_srotra);

  Byte safe_ret = (zen::matrix::topology::NUANCE_CAKSU_DOM * is_caksu) +
                  (zen::matrix::topology::NUANCE_SROTRA_DOM * is_srotra) +
                  (zen::matrix::topology::NUANCE_NEUTRAL * is_neutral);

  return (zen::matrix::topology::NUANCE_HIGH_AX0 * ax0_hi) +
         (zen::matrix::topology::NUANCE_LOW_AX0 * ax0_lo) + (safe_ret * (!fast_ret));
}

// [EXTERN C] Cầu nối sang cakkhu_stub.c (Retina sống trong SHM riêng)
extern "C" void kaya_alaya_save_matrix(int fd, int max_cells, long offset);
extern "C" void kaya_alaya_load_matrix(int fd, int max_cells, long offset);

inline void dna_load_from_eeprom() {
  // Pha 1: Nạp DNA từ EEPROM vào Arena
  unsigned long dna_bytes = zen::matrix::topology::CELL_ALIGNMENT_SIZE * active_cell_count;
  eeprom_load_mandala(&mandala_grid[0], dna_bytes);
  // Pha 2: Nạp Retina từ EEPROM vào SHM (offset = sau DNA)
  kaya_alaya_load_matrix(mandala_eeprom_fd, active_cell_count, (long)dna_bytes);
}

inline void dna_commit_to_eeprom() {
  // Pha 1: Lưu DNA từ Arena xuống EEPROM
  unsigned long dna_bytes = zen::matrix::topology::CELL_ALIGNMENT_SIZE * active_cell_count;
  eeprom_commit_mandala(&mandala_grid[0], dna_bytes);
  // Pha 2: Lưu Retina từ SHM xuống EEPROM (offset = sau DNA)
  kaya_alaya_save_matrix(mandala_eeprom_fd, active_cell_count, (long)dna_bytes);
}

// [EVO-57 §FOSSIL] Không còn VITAL_SAP_MIN (-95). Sử dụng đáy vật lý tuyệt đối TRAUMA_MIN (-127).
inline bool dna_has_vital_sap() {
  return current_dna.tensor_axes[0] >
         static_cast<Axis>(zen::matrix::physiology::TRAUMA_MIN);
}

inline Weight dna_get_vital_sap() {
  return static_cast<Weight>(
      current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_EMO_WEIGHT]);
}

inline void dna_set_vital_sap(Weight w) {
  current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_EMO_WEIGHT] =
      static_cast<Byte>(w);
}

// [A45: Entropy Zero] Chokepoint Nhựa Sống — đối xứng với tick_generic() cho
// tensor_axes. Mọi đột biến vital_sap PHẢI đi qua đây. Cấm gọi
// dna_get/set_vital_sap() rải rác.
inline void dna_delta_vital_sap(int delta) {
  int candidate = static_cast<int>(dna_get_vital_sap()) + delta;
  dna_set_vital_sap(static_cast<Weight>(citta_clamp(
      candidate, zen::matrix::physiology::EMOTION_MIN, zen::matrix::physiology::EMOTION_MAX)));
}

// [A51: Samata / INV-H3-001] Zero-Reset Branchless — Discharge Pattern.
// keep_mask=1: giữ nguyên. keep_mask=0:归零 (归零 = discharge thải nhựa sống).
// Cấm gọi dna_set_vital_sap() ngoài karma_sankhara.hpp.
inline void dna_mask_vital_sap(int keep_mask) {
  dna_set_vital_sap(
      static_cast<Weight>(static_cast<int>(dna_get_vital_sap()) * keep_mask));
}

// [A45: Entropy Zero / INV-H4-001] Chokepoints Lực Căng Apoptosis.
// dna_set/+= trực tiếp vào shunyata_void[TENSION] bị tước — chỉ
// karma_sankhara.hpp được dùng thô.
inline void dna_punish_tension(int delta) {
  int cur = static_cast<int>(
      current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION]);
  int nxt = citta_clamp(citta_formula_tension_pump(cur, delta), 0, zen::matrix::physiology::DEATH_APOPTOSIS_MAX);
  current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] =
      static_cast<Byte>(nxt);
}



inline void dna_mask_tension(int keep_mask) {
  current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] =
      static_cast<Byte>(
          static_cast<int>(
              current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION]) *
          keep_mask);
}

inline Byte dna_get_tensor(unsigned axis_id) {
  int valid = (axis_id < zen::matrix::topology::AXIS_COUNT);
  unsigned safe_idx = citta_mask(axis_id, valid);
  return current_dna.tensor_axes[safe_idx] * valid;
}

inline void dna_init_eeprom_for_mandala() {
  char path[zen::matrix::system::EEPROM_PATH_MAX_LEN] = "state/.f0_eeprom.bin";
  mandala_eeprom_fd =
      syscall::open(path, zen::matrix::system::EEPROM_FLAGS, zen::matrix::system::EEPROM_MODE);
}

} // namespace genome

// ----------------------------------------------------
// [TENSOR] Axiom Tension / Pratitya (Từ zen_pratitya_karma.hpp)
// ----------------------------------------------------
namespace shunyata::pheromone {
void emit_depletion(Byte axiom_id, Byte current_weight);
void emit_tension_rebound();
} // namespace shunyata::pheromone

namespace tension {

inline Axis axis_clamp(int v) {
  v = citta_select(v <= zen::matrix::physiology::EMOTION_MAX, v,
                   zen::matrix::physiology::EMOTION_MAX);
  v = citta_select(v >= zen::matrix::physiology::EMOTION_MIN, v,
                   zen::matrix::physiology::EMOTION_MIN);
  return static_cast<Axis>(v);
}

// [A45: Entropy Zero] — 1 điểm thực thi duy nhất cho mọi trục lực căng đồng
// dạng.
inline void tick_generic(Byte axis_index, int delta, int mask = 1) {
  int valid = (axis_index < zen::matrix::topology::AXIS_COUNT);
  int safe_idx = citta_mask(axis_index, valid);
  Axis &ax = genome::current_dna.tensor_axes[safe_idx];
  int nxt_ax = axis_clamp(static_cast<int>(ax) + delta);
  int apply =
      valid & mask; // Hợp nhất bounds-check và dormancy-mask branchless (A51)
  ax = static_cast<Axis>(citta_mask(nxt_ax, apply) | citta_mask(ax, !apply));
}

// [A21+A34+A45] neighbor_density_probe() — Van Tim Động
// Trả về áp lực mật độ [0..255]. KHÔNG quét mandala (O(N) = A49 death).
// Dùng scar_pressure (Materialized View) làm proxy: nhiều hàng xóm sống
// → nhiều sẹo cascade nhận → pressure tăng tự nhiên (bầy amip ngửi pheromone).
inline Byte neighbor_density_probe() {
  // A21: scar_pressure tích lũy từ sẹo cascade của hàng xóm.
  const Byte scar_pressure =
      genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
  // A34: Locality — cell cô lập (Λ=0) → scar_pressure = 0 tự nhiên.
  // A45: Nén generation depth (z) + scar thành 1 giá trị duy nhất.
  const Byte gen = genome::dna_read_generation();
  const int density = static_cast<int>(scar_pressure) + static_cast<int>(gen);
  // A51: Branchless clamp [0..255]
  return static_cast<Byte>(citta_select(density > zen::matrix::physiology::TENSION_MAX,
                                        zen::matrix::physiology::TENSION_MAX, density));
}

// [A44+A45] feed_ojas() — Cho ăn ngoại lực đồng dạng cho mọi Căn
// ojas > 0 = được ăn (khớp tần số). ojas < 0 = đói (lệch pha).
// Drawer 0-4: Ngũ Căn (Mắt/Tai/Mũi/Lưỡi/Thân). Drawer 5: Vọng Căn (Ý).
inline void feed_ojas(Byte drawer_id, int ojas) {
  int valid = (drawer_id < zen::matrix::topology::DRAWER_COUNT);
  Byte safe_id = citta_mask(drawer_id, valid);
  Axis &d = genome::current_dna.indriya_drawers[safe_id];
  d = axis_clamp(static_cast<int>(d) + citta_mask(ojas, valid));
}

inline void tick_axis_0(Weight emotional_weight) {
  Axis &ax = genome::current_dna.tensor_axes[zen::matrix::topology::AXIS_ID_0];
  const Byte gen_grav = genome::dna_read_generation();
  const int a20_nudge = (gen_grav > zen::matrix::physiology::AXIS_THRESHOLD_HI);
  // [VAN TIM ĐỘNG] Áp lực mật độ quần thể đè lên Tâm thất trái (A21+A34+A41)
  // Nỗi Sợ Cô Độc (A8+A41): Đứt vòng = hoại tử ngay lập tức
  const Byte density = neighbor_density_probe();
  const int density_pressure = static_cast<int>(density) >> 2; // [0..63]
  const int isolation_panic =
      citta_select(density == 0, zen::matrix::physiology::DEATH_APOPTOSIS_MAX, 0);

  int next = static_cast<int>(ax) +
             static_cast<int>(emotional_weight) / zen::matrix::physiology::MATRIX_ACTS /
                 zen::matrix::physiology::MATRIX_ACTS +
             a20_nudge + density_pressure + isolation_panic;
  ax = axis_clamp(next);

  int ax_cut_cond =
      (ax > static_cast<Axis>(zen::matrix::physiology::TENSION_VOW_120)) &
      (emotional_weight < static_cast<Weight>(-zen::matrix::physiology::TRAUMA_DELTA));
  int cut_ax_value = static_cast<int>(zen::matrix::physiology::TRAUMA_DELTA -
                                      zen::matrix::physiology::PLUTCHIK_DIMENSIONS);
  ax = static_cast<Axis>(citta_mask(cut_ax_value, ax_cut_cond) | citta_mask(ax, !ax_cut_cond));

  Axis &ax5 = genome::current_dna.tensor_axes[zen::matrix::topology::AXIS_ID_5];
  int nxt_ax5 = axis_clamp(static_cast<int>(ax5) - zen::matrix::physiology::TRAUMA_DELTA);
  ax5 = static_cast<Axis>(citta_mask(nxt_ax5, ax_cut_cond) | citta_mask(ax5, !ax_cut_cond));

  int void_cond =
      (ax < static_cast<Axis>(-zen::matrix::physiology::TENSION_VOW_120)) &
      (genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] <
       static_cast<Byte>(zen::matrix::physiology::SHUNYATA_VOID_200));
  // ════════════════════════════════════════════════════════
  // [S5 — STARVATION ACCELERATION]
  // Đói thật (ojas<0 AND reserve=0 AND not Queen):
  //   tension += VOID_INC × INVARIANT_PILLARS (= 48/tick → nổ trong 5 tick)
  // Bình thường: tension += VOID_INC (= 12/tick → nổ trong 17 tick)
  // Axiom: A45 (Homeostasis), A33 (branchless), A40 (t_c tăng khi đói)
  // ════════════════════════════════════════════════════════
  Byte s5_reserve =
      genome::current_dna
          .shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];

  // [LỖ HỔNG 4: SCOTOMA] - Mù lòa Ojas sinh Lực căng bóp nát Lõi Citta
  int is_scotoma = -(genome::current_dna.indriya_drawers[zen::matrix::topology::CAKSU_DRAWER_ID] < zen::matrix::physiology::SCOTOMA_BLINDNESS_THRESHOLD);
  int scotoma_tension = citta_select(is_scotoma, zen::matrix::physiology::DEATH_APOPTOSIS_MAX, 
                                     static_cast<int>(genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION]));
  genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] = static_cast<Byte>(scotoma_tension);
  int truly_starving =
      -(genome::current_dna.indriya_drawers[zen::matrix::topology::CAKSU_DRAWER_ID] <=
        0) &
      -(s5_reserve == 0);
  int starve_mult =
      citta_select(truly_starving, zen::matrix::topology::INVARIANT_PILLARS, 1);
  genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION] +=
      citta_mask(zen::matrix::physiology::SHUNYATA_VOID_INC * starve_mult, void_cond);
  int clamp_ax_value = static_cast<int>(-zen::matrix::physiology::TENSION_VOW_120);
  ax = static_cast<Axis>(citta_mask(clamp_ax_value, void_cond) | citta_mask(ax, !void_cond));
}

// [ĐOẠN BỊ TIÊU DIỆT BỞI INV-H1-001] tick_axis_1..5 đã bị nén vào tick_generic.

inline void tensor_trauma() {
  Axis &ax0 = genome::current_dna.tensor_axes[zen::matrix::topology::AXIS_ID_0];
  Axis &ax5 = genome::current_dna.tensor_axes[zen::matrix::topology::AXIS_ID_5];
  ax0 = axis_clamp(static_cast<int>(ax0) - zen::matrix::physiology::TRAUMA_DELTA);
  ax5 = axis_clamp(static_cast<int>(ax5) - zen::matrix::physiology::TRAUMA_DELTA);
}

// [ĐOẠN BỊ TIÊU DIỆT BỞI INV-H1-001] tick_axis_6..9 đã bị nén vào tick_generic.

inline void sunyata_breathe() {
  Axis &sunyata = genome::current_dna.tensor_axes[zen::matrix::topology::AXIS_ID_6]; // Śūnyatā (Van Tim Φ ★ NỐI drawers[5] Manas ★)

  unsigned short sigma_d = 0;
  for (Byte i = 0; i < zen::matrix::topology::DRAWER_COUNT; ++i) {
    Axis &d = genome::current_dna.indriya_drawers[i];
    sigma_d += citta_select(d > 0, d, -d);
  }

  short sigma_t = 0;
  for (Byte i = 0; i < zen::matrix::topology::AXIS_COUNT; ++i) {
    const Axis val = genome::current_dna.tensor_axes[i];
    sigma_t += citta_select(val > 0, val, -val);
  }

  sunyata =
      axis_clamp(static_cast<int>(sunyata) + citta_select(sigma_d > 0, -1, 1));
  const signed char manas_pressure =
      (signed char)citta_select(sigma_t > 0, -1, 1);
  sunyata = axis_clamp(static_cast<int>(sunyata) + manas_pressure);

  const signed char gravity_pull = static_cast<signed char>(
      static_cast<int>(sunyata) >> zen::matrix::physiology::GRAVITY_SHIFT);
  for (Byte i = 0; i < zen::matrix::topology::AXIS_COUNT; ++i) {
    Axis &ax = genome::current_dna.tensor_axes[i];
    int skip_mask = (i == zen::matrix::topology::AXIS_ID_6); // Śūnyatā tự kéo mình — skip
    int nxt_ax = axis_clamp(static_cast<int>(ax) + gravity_pull);
    ax = static_cast<Axis>(citta_mask(ax, skip_mask) | citta_mask(nxt_ax, !skip_mask));
  }
}

// ============================================================
// [S4] Withdrawal Tension — Nỗi Đau Mất Mát (Registry #29)
// ============================================================
inline void withdrawal_tension() {
  Byte shadow = genome::current_dna
      .shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_D0];
  int drawer_0_now = static_cast<int>(
      genome::current_dna.indriya_drawers[0]);
  int delta = static_cast<int>(shadow) - drawer_0_now;
  int withdrawal = citta_select(delta > 0, delta >> 2, 0);
  Axis &manas = genome::current_dna.indriya_drawers[5];
  manas = axis_clamp(static_cast<int>(manas) + withdrawal);
  int d0_unsigned = citta_select(drawer_0_now > 0, drawer_0_now, 0);
  genome::current_dna
      .shunyata_void[zen::matrix::topology::VOID_OFFSET_SHADOW_D0] = 
      static_cast<Byte>(citta_select(d0_unsigned > 255, 255, d0_unsigned));
}

// ============================================================
// [S5] Cross-modal Resonance — Cộng Hưởng Giác Quan (Registry #30)
// ============================================================
inline void crossmodal_resonance() {
  int d0 = static_cast<int>(genome::current_dna.indriya_drawers[0]); // Mắt
  int d1 = static_cast<int>(genome::current_dna.indriya_drawers[1]); // Tai
  int safe_d0 = citta_select(d0 > 0, d0, 0);
  int safe_d1 = citta_select(d1 > 0, d1, 0);
  int resonance = (safe_d0 + safe_d1) >> 1;
  Byte &scar = genome::current_dna
      .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
  int nxt_scar = static_cast<int>(scar) + resonance;
  scar = static_cast<Byte>(
      citta_select(nxt_scar > zen::matrix::physiology::TENSION_MAX,
                   zen::matrix::physiology::TENSION_MAX, nxt_scar));
}

// ============================================================
// [S2] Manas Decay — Healing Theorem (Registry #28)
// ============================================================
inline int manas_decay_healing(int cell_idx, int external_mass) {
  int light = static_cast<int>(genome::current_dna.indriya_drawers[0]);  // Mắt
  int swarm = static_cast<int>(genome::current_dna.indriya_drawers[4]);  // Bầy đàn
  int healing_raw = citta_select(light > 0, light, 0)
                  + citta_select(swarm > 0, swarm, 0);
  int healing_force = citta_select(healing_raw > 255, 255, healing_raw);
  int decay_delta = (external_mass >> 2) + (healing_force >> 3);
  Axis &manas = genome::current_dna.indriya_drawers[5];
  manas = axis_clamp(static_cast<int>(manas) + decay_delta);
  int nxt_mass = external_mass - decay_delta;
  return citta_select(nxt_mass < 1, 1, nxt_mass);
}

inline void tension_tick(bool frame_valid, bool handler_exists,
                         bool is_suffocating, bool is_context_clean) {
  int active_pillars = 0;
  for (unsigned i = 0; i < zen::matrix::topology::INVARIANT_PILLARS; ++i) {
    active_pillars += (genome::current_dna.invariant_pillars[i] > 0);
  }

  constexpr int DORMANT_COUNT =
      zen::matrix::topology::AXIS_COUNT - zen::matrix::physiology::INSTINCT_COUNT;
  int safe_inv_div = citta_mask(zen::matrix::topology::INVARIANT_PILLARS, zen::matrix::topology::INVARIANT_PILLARS > 0) |
                     citta_mask(1, zen::matrix::topology::INVARIANT_PILLARS <= 0);
  const int woken = citta_mask(active_pillars * DORMANT_COUNT / safe_inv_div, zen::matrix::topology::INVARIANT_PILLARS > 0);

  const bool gate_loop_awake = (woken >= zen::matrix::topology::DORMANT_SLOT_GATE_LOOP);
  const bool social_awake = (woken >= zen::matrix::topology::DORMANT_SLOT_SOCIAL);
  const bool gravity_awake = (woken >= zen::matrix::topology::DORMANT_SLOT_GRAVITY);
  const bool determ_awake = (woken >= zen::matrix::topology::DORMANT_SLOT_DETERM);

  tick_axis_0(static_cast<Weight>(
      genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_EMO_WEIGHT]));

  // [A45: Entropy Zero] Delta tính trước, 1 điểm thực thi duy nhất qua
  // tick_generic.
  int d_frame = (frame_valid * 1) + ((!frame_valid) * -1);
  int d_handler = (handler_exists * 1) + ((!handler_exists) * -1);
  int d_phero = (handler_exists * -1) + ((!handler_exists) * 1);
  int d_suffocate = (is_suffocating * -1) + ((!is_suffocating) * 1);
  int d_context = (is_context_clean * 1) + ((!is_context_clean) * -1);
  // Gravity probe (không đồng dạng về input, đồng dạng về cấu trúc)
  int pull = (genome::dna_read_generation() > zen::matrix::physiology::AXIS_THRESHOLD_HI);
  // Gate/Loop gộp: loop_complete = frame_valid AND NOT is_suffocating (A33:
  // branchless)
  int loop_ok = frame_valid & (!is_suffocating);
  int d_gate_loop = (loop_ok * 1) + ((!loop_ok) * -1);
  // Determinism gộp: d_frame + d_handler + suffocating (A33: branchless)
  int d_determ = d_frame + d_handler + (is_suffocating * -1);

  // Trục Bản Năng (Instinct — luôn active, mask=1)
  tick_generic(zen::matrix::topology::AXIS_ID_5, d_suffocate, 1);  // Purity (Hít Thở)
  tick_generic(zen::matrix::topology::AXIS_ID_6, d_context, 1);    // Śūnyatā (Van Tim Φ ★ NỐI drawers[5] Manas ★)
  // Trục Dormancy (4 trục — 7-axis Species)
  tick_generic(zen::matrix::topology::AXIS_ID_1, d_gate_loop, gate_loop_awake);  // Gate/Loop
  tick_generic(zen::matrix::topology::AXIS_ID_2, d_phero, social_awake);         // Social
  tick_generic(zen::matrix::topology::AXIS_ID_3, pull, gravity_awake);           // Gravity
  tick_generic(zen::matrix::topology::AXIS_ID_4, d_determ, determ_awake);        // Determinism

  // [S4] Withdrawal: Nỗi đau mất mát
  withdrawal_tension();
  // [S5] Cross-modal: Cộng hưởng Mắt × Tai → Sẹo sâu
  crossmodal_resonance();

  sunyata_breathe();
}

inline Byte tension_imbalance() {
  unsigned total = 0;
  for (Byte i = 0; i < zen::matrix::topology::AXIS_COUNT; ++i) {
    Axis t = genome::current_dna.tensor_axes[i];
    unsigned diff = (unsigned)citta_select(t > 0, t, -t);
    total += diff;
  }
  unsigned safe_clamped = (unsigned)citta_select(
      total <= zen::matrix::physiology::TENSION_MAX, total, zen::matrix::physiology::TENSION_MAX);
  return static_cast<Byte>(safe_clamped);
}

inline void on_birth() {
  for (Byte i = 0; i < zen::matrix::topology::AXIS_COUNT; ++i) {
    genome::current_dna.tensor_axes[i] = static_cast<Axis>(0);
  }
}

inline void on_frame_admitted() {
  Axis &srotra =
      genome::current_dna.indriya_drawers[zen::matrix::topology::SROTRA_DRAWER_ID];
  srotra =
      axis_clamp(static_cast<int>(srotra) + zen::matrix::physiology::TENSION_INC_MANAS);
}

inline void on_frame_rejected() {
  Axis &kaya =
      genome::current_dna.indriya_drawers[zen::matrix::topology::KAYA_DRAWER_ID];
  kaya = axis_clamp(static_cast<int>(kaya) - zen::matrix::physiology::TENSION_INC_VEDANA);
}

inline void on_orphan_intent() {
  Axis &caksu =
      genome::current_dna.indriya_drawers[zen::matrix::topology::CAKSU_DRAWER_ID];
  caksu =
      axis_clamp(static_cast<int>(caksu) - zen::matrix::physiology::TENSION_INC_VEDANA);
}

inline void on_buffer_overflow() {
  Axis &kaya =
      genome::current_dna.indriya_drawers[zen::matrix::topology::KAYA_DRAWER_ID];
  kaya = axis_clamp(static_cast<int>(kaya) - zen::matrix::physiology::TENSION_INC_KAYA);
}

inline void on_context_update() {
  Axis &manas_emo =
      genome::current_dna.indriya_drawers[zen::matrix::topology::MANAS_DRAWER_ID];
  manas_emo =
      axis_clamp(static_cast<int>(manas_emo) + zen::matrix::physiology::PUNISH_MANAS);
}

inline void on_emotional_storm_passed() {
  shunyata::pheromone::emit_tension_rebound();
  for (Byte i = 0; i < zen::matrix::topology::DRAWER_COUNT; ++i) {
    genome::current_dna.indriya_drawers[i] = 0;
  }
}

inline void on_pheromone_familiar() {
  Axis &ghrana =
      genome::current_dna.indriya_drawers[zen::matrix::topology::GHRANA_DRAWER_ID];
  ghrana = axis_clamp(static_cast<int>(ghrana) + zen::matrix::physiology::TENSION_INC_DNA);
}

inline void on_pheromone_hostile() {
  Axis &ghrana =
      genome::current_dna.indriya_drawers[zen::matrix::topology::GHRANA_DRAWER_ID];
  ghrana = axis_clamp(static_cast<int>(ghrana) - zen::matrix::physiology::TENSION_INC_DNA);
}

inline void on_topological_resonance() {
  Axis &jihva =
      genome::current_dna.indriya_drawers[zen::matrix::topology::JIHVA_DRAWER_ID];
  jihva = axis_clamp(static_cast<int>(jihva) + zen::matrix::physiology::TENSION_INC_DNA);
}

inline void on_topological_trauma() {
  Axis &jihva =
      genome::current_dna.indriya_drawers[zen::matrix::topology::JIHVA_DRAWER_ID];
  jihva = axis_clamp(static_cast<int>(jihva) - zen::matrix::physiology::TENSION_INC_DNA);
}

inline void on_vikalpa_friction(Byte raw_tension) {
  Axis &manas_drawer =
      genome::current_dna.indriya_drawers[zen::matrix::topology::MANAS_DRAWER_ID];
  manas_drawer = axis_clamp(static_cast<int>(manas_drawer) -
                            static_cast<int>(raw_tension));
}

} // namespace tension
} // namespace zen
