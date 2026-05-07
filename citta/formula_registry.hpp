// @dukkha: Máy chém Naraka bắt buộc khai báo nỗi đau.
#ifndef CITTA_FORMULA_REGISTRY_HPP
#define CITTA_FORMULA_REGISTRY_HPP

#include "prajna_ganita.hpp"

#ifdef __cplusplus
extern "C" {
#endif

// =========================================================================
// THE ALGEBRA OF SURVIVAL (Bộ Gen Toán Học Của Citta)
// Mọi định luật vật lý (Kéo, Đẩy, Tiêu Hao) phải được quy tụ về đây.
// =========================================================================

// 1. Ojas Attraction (Chỉ nhận Ojas, Cấm trộn Phero)
#define CITTA_FORMULA_DENSITY_WEIGHT 4
#define CITTA_FORMULA_EMA_ALPHA 128
#define CITTA_FORMULA_EMA_SHIFT 8
#define CITTA_FORMULA_ELECTION_DENSITY_WEIGHT 10
#define CITTA_FORMULA_MOVEMENT_TAX_SHIFT 1

// Bitwise multiply by 5 (CAKKHU_OJAS_GAIN) = (ojas << 2) + ojas
static inline int32_t citta_formula_ojas_weighted(int32_t ojas) {
  return (ojas << 2) + ojas;
}

// 2. Density Crush (eff_ojas)
static inline int32_t citta_formula_density_crush(int32_t raw_ojas,
                                                  int32_t density,
                                                  int32_t penalty_shift,
                                                  int32_t noise) {
  int32_t eff_density = density << penalty_shift;
  return (raw_ojas * CITTA_FORMULA_DENSITY_WEIGHT) -
         (eff_density * CITTA_FORMULA_DENSITY_WEIGHT) + noise;
}

// 3. Movement Inertia EMA
static inline int32_t citta_formula_inertia_ema(int32_t raw_step,
                                                int32_t last_step) {
  return last_step + ((CITTA_FORMULA_EMA_ALPHA * (raw_step - last_step)) >>
                      CITTA_FORMULA_EMA_SHIFT);
}

// 5. Queen Election Score (Phase Space C5)
static inline int32_t citta_formula_election_score(int32_t q1, int32_t q2,
                                                   int32_t q3, int32_t q4,
                                                   int32_t q5) {
  return q1 + q2 + q3 + q4 + q5; // Trọng số đều = Homeostasis (A45)
}

// 6. Tension Pump (Sankhara)
static inline int32_t citta_formula_tension_pump(int32_t old_tension,
                                                 int32_t delta) {
  return old_tension + delta;
}

// =========================================================================
// THE BUTTERFLY MATRIX UNLOCKS (Mở khóa 4 trục EVO-51)
// =========================================================================

// [FORWARD DECLARATION] Spanda Hridaya (Monotonic Decay) dùng cho việc nén
static inline int32_t citta_formula_hridaya_static(int32_t val, int32_t max_val,
                                                   int32_t compress_shift);

// M-1: [3.Sca × 9.Siz] Retraction Reflex (Rụt vòi khi đau)
// CHỈ dùng cho HÌNH DÁNG VẬT LÝ (HUD display, va chạm).
// KHÔNG dùng cho hành vi quét radar (đã xử lý bởi wing_amplitude).
// [EVO-51 Audit] Tách biệt shape vs behavior để tránh Double Penalty.
static inline int32_t citta_formula_scar_retraction(int32_t raw_size,
                                                    int32_t scar) {
  // scar >> 2: Sẹo ăn mòn 25% kích thước mỗi đơn vị sẹo
  int32_t effective_size = raw_size - (scar >> 2);
  // Branchless floor: không cho < 1 (tế bào vẫn tồn tại ở size=1)
  int32_t is_dead = -(effective_size <= 0);
  return (effective_size & ~is_dead) | (1 & is_dead);
}

// M-2: [9.Siz × 8.Phe] Giant Pheromone (Gió khổng lồ)
// Size khuếch đại cường độ mùi bài tiết.
// size=1 → +0, size=4 → +3 (trên nền base_phero)
static inline int32_t citta_formula_giant_phero(int32_t base_phero,
                                                int32_t size,
                                                int32_t default_size) {
  return base_phero + (size - default_size);
}

// M-5: [1.Ten × 6.Vel] Panic Flight (Chạy trốn tử thần)
// Hoảng loạn làm tăng nội lực vận tốc di chuyển
// tension=0 → +0, tension=255 → +7 (trên nền base=1)
// [EVO-55 P2] Dùng Hridaya nén gia tốc. Càng hoảng loạn càng chạy nhanh nhưng
// sẽ hụt hơi ở đỉnh.
static inline int32_t citta_formula_panic_flight(int32_t base_velocity,
                                                 int32_t tension,
                                                 int32_t max_tension,
                                                 int32_t shift) {
  int32_t flight_boost =
      citta_formula_hridaya_static(tension, max_tension, shift);
  return base_velocity + flight_boost;
}

// M-6: [8.Phe × 1.Ten] Pheromone Panic Resonance (Cộng hưởng hoảng loạn)
// Mùi hóa học nồng nặc gây ngột ngạt và hoảng loạn
// [EVO-55 P2] Nén mức hoảng loạn lây nhiễm bằng Hridaya. Ngửi quá nhiều máu
// cũng bị lờn mùi. scent_nav ∈ [0..510], max_scent = 510. Dải đủ rộng cho
// half-sin.
static inline int32_t citta_formula_phero_panic_resonance(int32_t scent,
                                                          int32_t max_scent,
                                                          int32_t shift) {
  return citta_formula_hridaya_static(scent, max_scent, shift);
}

// M-7: [9.Siz × 3.Sca] Surface Area Trauma (Diện tích chấn thương)
// Tế bào càng lớn, sát thương nhận vào khi bị tấn công càng nhân lên.
// size=1 → mult=1 (x1), size=2 → mult=2 (x2), size=4 → mult=4 (x4)
static inline int32_t
citta_formula_surface_area_trauma(int32_t base_damage, int32_t size,
                                  int32_t default_size,
                                  int32_t max_trauma_shift) {
  int32_t extra_area = size - default_size;
  int32_t is_pos = -(extra_area > 0);
  int32_t safe_shift =
      citta_select(extra_area > max_trauma_shift, max_trauma_shift, extra_area);
  return base_damage << citta_mask(safe_shift, is_pos);
}

// M-4: [1.Ten × 9.Siz] Claustrophobia Tax (Thuế béo phì)
// Tuyến tính có ngưỡng: chỉ phạt khi size > default.
// size=1→0, size=2→weight, size=3→2*weight, size=4→3*weight
static inline int32_t citta_formula_claustrophobia_tax(int32_t size,
                                                       int32_t default_size,
                                                       int32_t weight_shift) {
  int32_t excess = size - default_size;
  int32_t is_pos = -(excess > 0);
  return (excess << weight_shift) & is_pos;
}

// M-8: [6.Vel × 1.Ten] Kinetic Friction (Ma sát động năng)
// Vận tốc cao xé rách không gian, tạo ra lực căng ma sát.
static inline int32_t citta_formula_kinetic_friction(int32_t internal_force,
                                                     int32_t shift) {
  return internal_force >> shift;
}

// [6.Vel × 2.Res] Kinetic Metabolic Tax (Thuế Động Năng)
static inline int32_t citta_formula_kinetic_metabolism(int32_t internal_force,
                                                       int32_t shift) {
  return internal_force >> shift;
}

// [6.Vel × 3.Sca] Crash Damage (Va Đập Vật Lý)
static inline int32_t citta_formula_crash_damage(int32_t internal_force,
                                                 int32_t shift) {
  return internal_force >> shift;
}

// [EVO-62] Thuyết Tương Đối Sinh Học (Relativistic Metabolism)
// [2.Res × 3.Sca] Tự Chữa Lành (Natural Healing)
// (4 - life_wave): Sóng thấp (life_wave=0) -> Shift nhỏ -> Lành siêu tốc
// (Wolverine).
static inline int32_t citta_formula_natural_healing(int32_t reserve,
                                                    int32_t life_wave,
                                                    int32_t base_shift,
                                                    int32_t peak_wave) {
  int32_t shift = base_shift - (peak_wave - life_wave);
  shift = citta_clamp(shift, 0, 31 /* [ALGEBRA_CONST] max_shift */);
  return reserve >> shift;
}

// [EVO-62] Thuyết Tương Đối Sinh Học (Relativistic Metabolism)
// [1.Ten × 3.Sca] Rối Loạn Tự Hoại (Self Mutilation)
// life_wave cao (life_wave=4) -> Shift nhỏ -> Hoảng loạn xé rách màng siêu tốc.
static inline int32_t citta_formula_self_mutilation(int32_t tension,
                                                    int32_t life_wave,
                                                    int32_t base_shift) {
  int32_t shift = base_shift - life_wave;
  shift = citta_clamp(shift, 0, 31 /* [ALGEBRA_CONST] max_shift */);
  return tension >> shift;
}

// M-9: [1.Ten × 8.Phe] Capillary Leak (Rỉ Máu Mao Mạch - Pha 3)
// [EVO-57 Wave 3] Áp suất tĩnh mạch (Tension) đẩy hoóc-môn hoảng loạn rỉ qua lỗ
// chân lông liên tục.
static inline int32_t
citta_formula_capillary_leak(int32_t tension, int32_t shift, int32_t phase_mask,
                             int32_t inten_mask, int32_t max_leak_scent) {
  // Tension [0..255] ánh xạ qua half_sin(K=max_leak_scent) để đạt đỉnh tại 255.
  int32_t capillary_leak_scent =
      citta_half_sin(tension, max_leak_scent, shift) & inten_mask;
  int32_t is_leaking = -(capillary_leak_scent > 0);
  return (phase_mask | capillary_leak_scent) & is_leaking;
}

// =========================================================================
// THE RESPIRATORY CYCLE (Vòng Lặp Hô Hấp Kim Tự Tháp - 01/05/2026)
// =========================================================================

// 7. PB-6: Bipolar Phase Tensor (Mùi Tích cực / Tiêu cực đối với sinh sản)
// Ánh xạ 5 Pha thành Vector cực tính (Gradient = SCENT_BIPOLAR_GRADIENT_BASE -
// 2*phase)
static inline int32_t citta_formula_bipolar_scent(int32_t raw_scent,
                                                  int32_t phase_mask,
                                                  int32_t inten_mask,
                                                  int32_t shift_val,
                                                  int32_t base_gradient) {
  int32_t phase_idx = (raw_scent & phase_mask) >> shift_val; // [0..4]
  int32_t gradient = base_gradient - (phase_idx << 1);
  int32_t intensity = raw_scent & inten_mask;

  // Lượng tử hóa Gradient thành Shift 2^n
  int32_t abs_grad = citta_abs(gradient);
  int32_t shifted = intensity >> citta_select(abs_grad > 0, abs_grad - 1, 0);
  int32_t grad_sign = citta_sign(gradient);
  int32_t net_scent =
      citta_mask(shifted, grad_sign > 0) - citta_mask(shifted, grad_sign < 0);
  int32_t is_not_void = -(phase_idx > 0);
  return net_scent & is_not_void;
}

// 9. PB-7: Biological Birth Gate (Đơn bào G1 Checkpoint + Đa bào Quorum)
// Tầng Đơn bào: birth_timer == 0 (Cell Cycle)
// Tầng Đa bào: no nội tại + mật độ thấp + ít mùi chết
// [02/05 — Cặp 3→1] Xóa has_food: Lõi Citta câm lặng, chỉ biết reserve (No nội
// tại). Ojas (thức ăn ngoại lai) ảnh hưởng metabolism tại Kaya, KHÔNG chặn
// birth tại Citta.
static inline int32_t
citta_formula_birth_gate_v2(int32_t birth_timer, int32_t reserve, int32_t ojas,
                            int32_t density, int32_t necromone,
                            int32_t threshold_reserve, int32_t density_max,
                            int32_t necromone_block) {
  (void)ojas; // Giữ signature cho ABI — Kaya vẫn truyền, Lõi bỏ qua
  int timer_ok = -(birth_timer == 0);
  int fed = -(reserve >= threshold_reserve);
  int safe_pop = -(density < density_max);
  int low_death = -(necromone < necromone_block);
  return timer_ok & fed & safe_pop & low_death;
}

// =========================================================================
// [EVO-51] Tái định nghĩa: Biên Độ Cánh Bướm (Wing Amplitude)
// Trước: Tốc độ di chuyển tĩnh = f(reserve)
// Sau:   Biên độ quét radar = f(reserve) × (1 - tension/255)
// Bướm trẻ (tension thấp): quét xa. Bướm già (tension cao): quét gần.
// =========================================================================
static inline int32_t
citta_formula_wing_amplitude(int32_t reserve, int32_t tension, int32_t scar,
                             int32_t tension_max, int32_t base_amplitude,
                             int32_t shift_factor) {
  // Sức mạnh cơ bản từ dự trữ (No → mạnh, Đói → yếu), strength in [0, 63]
  int32_t strength = citta_half_sin(reserve, tension_max, 0); // [PENDING_MAGIC]
  // Suy giảm theo tuổi: [0, 255]
  int32_t age_decay =
      citta_void_padding_i32(tension_max) - tension; // [PENDING_MAGIC]
  // Cánh rách: [0, 255]
  int32_t wing_health =
      citta_void_padding_i32(tension_max) - scar; // [PENDING_MAGIC]

  int64_t raw_amp = (int64_t)base_amplitude * (int64_t)strength *
                    (int64_t)age_decay * (int64_t)wing_health;
  int32_t amplitude = (int32_t)(raw_amp >> shift_factor);
  // Tối thiểu 1 pixel (bướm sắp chết vẫn quét được 1 ô xung quanh)
  return citta_select(amplitude > 0, amplitude, 1); // [PENDING_MAGIC]
}

// 12. PB-7: Migration Pressure — Overfed + đông → boost tốc độ (thay S6
// tension) Cell no mà không đẻ được → chạy ra vùng trống thay vì nổ chết
// [EVO-57 §FOSSIL] Triệt tiêu GRAZING_TOXIC_THRESHOLD. Sử dụng Cân Bằng Thẩm
// Thấu.
static inline int32_t citta_formula_migration_pressure(int32_t reserve,
                                                       int32_t density,
                                                       int32_t density_shift,
                                                       int32_t boost) {
  // [EVO-72 §Round 1] Sửa lỗi tràn bitshift (<< sang >>) để giới hạn lực cản
  // khuếch tán
  int diffusion_resistance = density >> density_shift;
  int migration_pressure = diffusion_resistance - reserve;
  int is_overcrowded = -(migration_pressure > 0);
  return boost & is_overcrowded; // 0 hoặc MIGRATION_BOOST
}

// 13. PB-7: Trophallaxis — Truyền thức ăn qua Hố Giun (Fick's Law rời rạc)
// Cell no truyền reserve cho cell đói qua mạng lưới hàng xóm
// transfer > 0: cho đi. transfer < 0: nhận. transfer = 0: cân bằng.
// A21 Bảo toàn: tổng reserve giảm nhẹ do tax (nhiệt trao đổi chất)
static inline int32_t citta_formula_trophallaxis(int32_t my_reserve,
                                                 int32_t neighbor_reserve,
                                                 int32_t shift) {
  return (my_reserve - neighbor_reserve) >> shift;
}

// 14. PB-7: Venous Trail Pheromone (Pha 2 - Mùi Trụ)
static inline int32_t citta_formula_venous_trail(int32_t reserve,
                                                 int32_t venous_shift,
                                                 int32_t phase_mask,
                                                 int32_t inten_mask) {
  int32_t intensity = (reserve >> venous_shift) & inten_mask;
  int32_t is_leaking = -(intensity > 0);
  return (phase_mask | intensity) & is_leaking;
}

// 15. PB-8: Death Excretion (Pha 4 - Mùi Tử)
static inline int32_t citta_formula_death_excretion(int32_t scar, int32_t shift,
                                                    int32_t phase_mask,
                                                    int32_t inten_mask) {
  int32_t intensity = (scar >> shift) & inten_mask;
  int32_t is_leaking = -(intensity > 0);
  return (phase_mask | intensity) & is_leaking;
}

// 16. PB-8: Pheromone Decay (Giữ nguyên Pha, giảm cường độ)
static inline int32_t citta_formula_pheromone_decay(int32_t current_scent,
                                                    int32_t decay_rate,
                                                    int32_t inten_mask,
                                                    int32_t phase_mask) {
  int intensity = current_scent & inten_mask;
  int phase = current_scent & phase_mask;
  int decayed = intensity - decay_rate;
  int alive = -(decayed > 0);
  return (phase | (decayed & inten_mask)) & alive;
}

// 17. XOR Crossover (Lai tạo Đực/Cái)
// Trộn 32-byte DNA bằng mask (từ Sẹo của cha mẹ). A33: Branchless.
#define CITTA_FORMULA_DNA_SIZE 32
#define CITTA_FORMULA_BYTE_MASK 7
static inline void citta_formula_crossover(unsigned char *child,
                                           const unsigned char *male,
                                           const unsigned char *female,
                                           unsigned char mask) {
  for (int i = 0; i < CITTA_FORMULA_DNA_SIZE; ++i) {
    int bit = (mask >> (i & CITTA_FORMULA_BYTE_MASK)) & 1;
    child[i] = (unsigned char)citta_select(bit, (int)male[i], (int)female[i]);
  }
}

// 18. [EVO-58] Courtship Pheromone Emit (Chirality — Mù Giới Tính)
// Mọi cell phát CÓ CÙNG MỘT loại mùi (Pha 1 Genesis + Cường độ ∝ Reserve).
// Sự khác biệt phản ứng Nam/Nữ trồi sinh từ citta_relaxation_wave
// bên trong bộ não người nhận, không phải từ mùi phát ra.
static inline int32_t citta_formula_courtship_emit(int32_t base_intensity,
                                                   int32_t phase_genesis_mask,
                                                   int32_t inten_mask) {
  return phase_genesis_mask | (base_intensity & inten_mask);
}

// 18.5 [EVO-58] Chirality Reproductive Pressure
// Sóng bất đối xứng thời gian thay thế Half-Sin đối xứng.
// Chirality=0 (Nam): Reserve tăng chậm → áp suất tăng chậm → spike cuối
// Chirality=1 (Nữ): Reserve tăng nhanh → áp suất tăng nhanh → thoái trào chậm
static inline int32_t citta_formula_reproductive_pressure(int32_t reserve,
                                                          int32_t chirality,
                                                          int32_t net_scent,
                                                          int32_t scent_shift) {

  int base_pressure = citta_relaxation_wave(reserve, chirality);
  int scent_mod = net_scent >> scent_shift;
  return citta_clamp_left(base_pressure + scent_mod, 0);
}

// 19. [EVO-58] Chirality Birth Gate
// XÓA BỎ my_sex và diff_polarity. Không còn khái niệm "Giới đối lập".
// Mùi Courtship giờ đồng nhất (không phân cực). Chỉ cần:
//   1. Áp suất sinh sản (đã bị bóp méo bởi Chirality) > Lực cản khuếch tán
//   2. Có mùi Courtship trong khu vực (tức có đồng loại gần đó)
static inline int32_t citta_formula_chirality_birth_gate(
    int32_t reproductive_pressure, int32_t local_density, int32_t density_shift,
    int32_t courtship_smell, int32_t inten_mask) {

  // [EVO-72 §Round 1] Sửa lỗi tràn bitshift (<< sang >>) ngăn cản sinh sản
  int diffusion_resistance = local_density >> density_shift;
  int effective_pressure = reproductive_pressure - diffusion_resistance;
  int is_ready_and_safe = -(effective_pressure > 0);

  int smell_intensity = courtship_smell & inten_mask;
  int has_smell = -(smell_intensity > 0);

  return is_ready_and_safe & has_smell;
}

// =========================================================================
// [EVO-49] TOÁN HỌC DI CHUYỂN VÀ ĐỊNH HƯỚNG CHO KAYA
// Bảo toàn Sẹo/ADN: Các hàm này chỉ tính hướng đi (output = dx, dy, thrust).
// Không hàm nào chạm vào SoulboundDNA hay shunyata_void.
// =========================================================================

// Struct trả về cho Chained Max (an toàn vì AGNI biên dịch .c bằng g++ C++2b)
struct CittaNavDir {
  int best;
  int dx;
  int dy;
};

// #45: Gradient Force (A33, A45)
static inline int citta_formula_gradient_force(int diff, int shift) {
  return citta_select(diff > 0, diff >> shift, 0);
}

// 18. M-8: Scent Thrust Function (P2 Compliance)
// Chuyển mùi thành gia tốc tịnh tiến. Lực đẩy (Thrust) không bao giờ tuyến
// tính. Khi mùi rất gắt, vận tốc sẽ nhảy vọt tiệm cận 255.
static inline int citta_formula_scent_thrust(int phero_val, int inten_mask,
                                             int thrust_shift, int max_thrust,
                                             int force_shift) {
  int32_t intensity = phero_val & inten_mask;
  int32_t scaled_intensity = intensity << thrust_shift; // Nén 31 lên dải 248
  int32_t thrust =
      citta_formula_hridaya_static(scaled_intensity, max_thrust, force_shift);
  int32_t is_smelling = -(intensity > 0);
  return thrust & is_smelling;
}

// #47: Heat Agitation (A45) - Kiến hoảng loạn khi phơi nắng (Ojas thấp)
static inline int citta_formula_heat_agitation(int ojas_c, int shift) {
  int heat = 255 /* [ALGEBRA_CONST] 8-bit max */ - ojas_c;
  return heat >> shift;
}

// #49: Coordinate Clamp (A33, A54)
static inline int citta_formula_coord_clamp(int val, int max_val) {
  return citta_clamp(val, 0, max_val - 1);
}

// #51: Movement Thrust — Dồn kênh I/O Nội Lực + Ngoại Lực (A45, A51)
static inline int citta_formula_movement_thrust(int internal_force,
                                                int f_gradient, int f_scent,
                                                int f_heat_agitation) {
  return internal_force + f_gradient + f_scent + f_heat_agitation;
}

// #52: Ensure Minimum Step (A33)
static inline int citta_formula_ensure_min_step(int step, int min_val) {
  return citta_select(step > 0, step, min_val);
}

// #53: Cascade Navigation Select (A53 — Anti-Matter Paradox)
static inline int citta_formula_cascade_select(int no_ojas_diff, int phero_val,
                                               int ojas_val) {
  return citta_select(no_ojas_diff, phero_val, ojas_val);
}

// =====================================================================
// CAKKHU NADI (THẦN KINH THỊ GIÁC) SSOT FORMULAS (#54 - #59)
// =====================================================================

// #54: Nadi Blob State Update (A33)
struct CittaNadiBlobState {
  int32_t currentMin;
  int32_t currentMass;
  int32_t lastSolidIndex;
  int32_t lastValidIndex;
  int32_t gapCount;
  int32_t maxMass;
  int32_t bestMin;
  int32_t bestMax;
};

static inline struct CittaNadiBlobState citta_formula_nadi_blob_scan(
    struct CittaNadiBlobState st, int32_t i, int32_t val, int32_t is_valid,
    int32_t solidThreshold, int32_t currentGate, int32_t gapTolerance) {

  int32_t is_solid = (val > solidThreshold);
  int32_t is_empty = (val <= currentGate);
  int32_t is_first = (st.currentMin == -1) & is_valid;

  st.currentMin = citta_select(is_first, i, st.currentMin);
  st.currentMass =
      citta_select(is_first, val, st.currentMass + citta_mask(val, is_valid));
  st.lastSolidIndex = citta_select(is_first, -1, st.lastSolidIndex);

  st.lastValidIndex = citta_select(is_valid, i, st.lastValidIndex);
  st.gapCount = citta_select(is_solid, 0, st.gapCount);
  st.lastSolidIndex = citta_select(is_solid, i, st.lastSolidIndex);

  int32_t active_blob = (st.currentMin != -1);
  int32_t empty_in_blob = is_empty & active_blob;
  st.gapCount = st.gapCount + empty_in_blob;

  int32_t trigger_cut = empty_in_blob & (st.gapCount > gapTolerance);

  int32_t fallbackMax =
      citta_select(st.lastValidIndex != -1, st.lastValidIndex, i);
  int32_t blobMax =
      citta_select(st.lastSolidIndex != -1, st.lastSolidIndex, fallbackMax);

  int32_t is_new_best = trigger_cut & (st.currentMass > st.maxMass);
  st.maxMass = citta_select(is_new_best, st.currentMass, st.maxMass);
  st.bestMin = citta_select(is_new_best, st.currentMin, st.bestMin);
  st.bestMax = citta_select(is_new_best, blobMax, st.bestMax);

  st.currentMin = citta_select(trigger_cut, -1, st.currentMin);
  st.gapCount = citta_select(trigger_cut, 0, st.gapCount);
  st.lastSolidIndex = citta_select(trigger_cut, -1, st.lastSolidIndex);

  return st;
}

// #55: Nadi Blob Finalize (A33)
static inline struct CittaNadiBlobState
citta_formula_nadi_blob_finalize(struct CittaNadiBlobState st, int32_t size) {
  int32_t active_blob = (st.currentMin != -1);
  int32_t fallbackMax =
      citta_select(st.lastValidIndex != -1, st.lastValidIndex, size - 1);
  int32_t blobMax =
      citta_select(st.lastSolidIndex != -1, st.lastSolidIndex, fallbackMax);
  int32_t is_new_best = active_blob & (st.currentMass > st.maxMass);

  st.bestMin = citta_select(is_new_best, st.currentMin, st.bestMin);
  st.bestMax = citta_select(is_new_best, blobMax, st.bestMax);
  st.maxMass = citta_select(is_new_best, st.currentMass, st.maxMass);
  return st;
}

// #56: Nadi EMA Update (A33)
static inline int32_t citta_formula_nadi_ema(int32_t is_first_run,
                                             int32_t current_val,
                                             int32_t ema_update) {
  return citta_select(is_first_run, current_val, ema_update);
}

// #57: Nadi Hue Selection + Wrap-around (A33)
static inline int32_t citta_formula_nadi_hue(int32_t diff, int32_t is_r_max,
                                             int32_t is_g_max, int32_t is_b_max,
                                             int32_t h_r, int32_t h_g,
                                             int32_t h_b) {
  h_r = h_r + citta_select(h_r < 0, 180, 0); // [ALGEBRA_CONST]
  int32_t H = 0;
  H = citta_select(is_r_max, h_r, H);
  H = citta_select(is_g_max, h_g, H);
  H = citta_select(is_b_max, h_b, H);
  return citta_select(diff == 0, 0, H); // Màu xám/đen trắng → H = 0
}

// #58: Nadi Dwell Time Calculation (A33)
static inline uint8_t citta_formula_nadi_dwell(int32_t has_signal,
                                               int32_t cur_dwell,
                                               int32_t inc_step,
                                               int32_t dec_step) {
  int32_t inc_dwell =
      citta_min(cur_dwell + inc_step, 255 /* [ALGEBRA_CONST] 8-bit max */);
  int32_t dec_dwell = citta_max(cur_dwell - dec_step, 0);
  return (uint8_t)citta_select(has_signal, inc_dwell, dec_dwell);
}

// #59: HSV Threshold Range Mapper (A33)
static inline uint8_t citta_formula_hsv_in_range(int32_t is_in_range) {
  return (uint8_t)citta_select(is_in_range, 0xFF, 0x00); // [ALGEBRA_CONST]
}

// =====================================================================
// SROTA RAKTA (THÍNH GIÁC) SSOT FORMULAS (#60 - #62)
// =====================================================================

// #60: Srota Dukkha Logarithmic Compression (A33)
static inline uint8_t citta_formula_srota_dukkha_log(uint32_t val) {
  uint32_t safe_val = val | (val == 0);
  uint8_t log2_val = 31 - citta_clz(safe_val); // [ALGEBRA_CONST]
  return (uint8_t)citta_select_ull(val != 0, (log2_val * 8 /* [ALGEBRA_CONST] */), 0);
}

// #61: Srota Dukkha Normalization Threshold (A33)
static inline uint8_t citta_formula_srota_norm_threshold(uint8_t mmax,
                                                         uint8_t noise_floor) {
  return (uint8_t)citta_select_ull(mmax > noise_floor, (mmax - noise_floor), 0);
}

// #62: Srota Result Mapper (A33)
static inline int32_t citta_formula_srota_error_map(int32_t res) {
  return (int32_t)citta_select_ull(res, 0, -1);
}

// =====================================================================
// TỊNH HÓA TOÁN HỌC KHỎI KAYA (#63 - #64)
// =====================================================================

// #63: (Đã dời về Ganita: citta_rounded_div)

// #64: Color Range Selector O(1) (Thay thế OpenCV inRange)
static inline uint8_t citta_formula_hsv_inRange_selector(
    int32_t R, int32_t G, int32_t B, int32_t min_H, int32_t min_S,
    int32_t min_V, int32_t max_H, int32_t max_S, int32_t max_V) {
  int32_t max_c = citta_max(R, citta_max(G, B));
  int32_t min_c = citta_min(R, citta_min(G, B));
  int32_t diff = max_c - min_c;
  int32_t V = max_c;
  int32_t safe_V = citta_void_padding_i32(V);
  int32_t S = (255 /* [ALGEBRA_CONST] */ * diff) / safe_V;

  int32_t h_r = citta_rounded_div(30 * (G - B), diff);       // [ALGEBRA_CONST]
  int32_t h_g = 60 + citta_rounded_div(30 * (B - R), diff);  // [ALGEBRA_CONST]
  int32_t h_b = 120 + citta_rounded_div(30 * (R - G), diff); // [ALGEBRA_CONST]

  int32_t is_r_max = (max_c == R);
  int32_t is_g_max = (max_c == G) & (max_c != R);
  int32_t is_b_max = (max_c == B) & (max_c != R) & (max_c != G);

  int32_t H =
      citta_formula_nadi_hue(diff, is_r_max, is_g_max, is_b_max, h_r, h_g, h_b);

  int32_t valid_H = (H >= min_H) & (H <= max_H);
  int32_t valid_S = (S >= min_S) & (S <= max_S);
  int32_t valid_V = (V >= min_V) & (V <= max_V);

  int32_t is_in_range = valid_H & valid_S & valid_V;
  return citta_formula_hsv_in_range(is_in_range);
}

// #65: Srota Audio Context Selector (A33)
static inline int32_t citta_formula_srota_ctx_select(int32_t is_exp_ctx,
                                                     int32_t exp_ctx,
                                                     int32_t def_ctx) {
  return (int32_t)citta_select_ull(is_exp_ctx, exp_ctx, def_ctx);
}

// #66: Srota Safe Element Count (A33)
static inline int32_t citta_formula_srota_safe_elems(int32_t n_elems) {
  return n_elems +
         (int32_t)citta_select_ull(n_elems <= 0, 1, 0); // [PENDING_MAGIC]
}

// #67: Genetic Drag (Cản Trở Huyết Thống)
static inline int32_t citta_formula_k_genetic_drag(int32_t reserve,
                                                   int32_t velocity_q4,
                                                   int32_t gen,
                                                   int32_t genetic_drag_shift) {
  // Huyết thống càng xa, Lực cản di truyền càng lớn (gánh nặng DNA)
  int32_t genetic_drag = gen >> genetic_drag_shift;

  // Vận tốc gốc bị trì kéo bởi sức nặng của hệ gen thoái hóa
  int32_t effective_velocity = velocity_q4 + genetic_drag;

  // k biến dạng: Dòng máu càng loãng, cánh bay càng khập khiễng
  return citta_q4_ratio(reserve, effective_velocity + 1); // [PENDING_MAGIC]
}

// #67: Absolute Tension Difference (A33)
static inline int32_t citta_formula_srota_abs_diff(int32_t diff) {
  return citta_abs(diff);
}

// =========================================================================
// [EVO-51] CÁNH BƯỚM — Rose Curve Navigation
// =========================================================================

// #68: Rose Wing — Tọa độ đầu cánh cho Navigation [EVO-51 §2]
// Thay thế MCMC 4 hướng cố định bằng k hướng do trạng thái nội tại quyết định.
// k = reserve / (velocity + 1): No+Chậm → nhiều cánh (tuần tra), Đói+Nhanh → 1
// cánh (săn mồi) theta tăng mỗi tick (tick_salt * THETA_STEP), overflow tự
// nhiên qua uint16_t amplitude = bán kính quét trên membrane (5-10 pixel)
//
// Axiom: A33 (Zero-Branching), A45 (Chokepoint — 1 primitive, 3 cách đọc)
// Cross-ref: EVO-51 §8.3
static inline void citta_formula_rose_wing(int32_t *dx, int32_t *dy,
                                           int32_t reserve, int32_t velocity,
                                           uint16_t theta, int32_t amplitude) {
  // k = Reserve / (Velocity + 1) — Cánh Quỹ Đạo (EVO-50 §3.3)
  int32_t k_q4 = citta_q4_ratio(reserve, velocity + 1); // [PENDING_MAGIC]
  // Clamp k vào [1, 128] cánh (Q4.4: [16, 2048]) tránh k=0 (vô hình) và k quá
  // lớn (tê liệt CPU)
  k_q4 = citta_clamp(k_q4, 16, 2048); // [ALGEBRA_CONST]
  // Primitive duy nhất — Kỳ Quan 15
  citta_rose_point(dx, dy, theta, k_q4, amplitude);
}

// =========================================================================
// [EVO-55] ĐỒNG HỒ NGOẠI DI TRUYỀN (Epigenetic Clock)
// [EVO-55] SỰ HOẠI TỬ TOÀN DIỆN (Somatic Atrophy & Decay)
// =========================================================================

// [ĐÃ BÃI BỎ TỪ EVO-64] citta_formula_epigenetic_clock

// [EVO-55] Sự Hoại Tử Toàn Diện (Somatic Atrophy & Decay)
// [2.Res × 9.Siz] Teo Tóp Sinh Tồn: Đói khát cạn đáy ép kích thước nhỏ lại.
static inline int32_t citta_formula_somatic_atrophy(int32_t reserve,
                                                    int32_t base_size,
                                                    int32_t shift,
                                                    int32_t void_filled) {
  int32_t hunger = void_filled - reserve;
  int32_t atrophy = hunger >> shift;
  return citta_select(base_size > atrophy, base_size - atrophy, 1);
}

// [3.Sca × 6.Vel] Què Quặt: Sẹo nhiều làm giảm vận tốc tối đa.
static inline int32_t citta_formula_scar_cripple(int32_t scar, int32_t velocity,
                                                 int32_t shift) {
  int32_t cripple = scar >> shift;
  return citta_select(velocity > cripple, velocity - cripple, 0);
}

// [6.Vel × 8.Phe] Gió Động Năng: Chạy nhanh làm pha loãng lượng Pheromone tiết
// ra.
static inline int32_t citta_formula_velocity_wind(int32_t velocity,
                                                  int32_t pheromone_emission,
                                                  int32_t shift) {
  int32_t wind_dilution = velocity >> shift;
  return citta_select(pheromone_emission > wind_dilution,
                      pheromone_emission - wind_dilution, 0);
}

// [5.Gen × 6.Vel] Lão Suy (Senility Drag): Tuổi già làm sức yếu, trừ bớt động
// năng.
static inline int32_t citta_formula_senility_drag(int32_t gen, int32_t velocity,
                                                  int32_t shift) {
  int32_t drag = gen >> shift;
  return citta_select(velocity > drag, velocity - drag, 0);
}

// [M-16: Siz×Vel] Viscous Size Drag (Lực cản Lượng tử từ Không gian)
// Định luật Stokes Lượng tử: Lực cản không tăng dần, mà vả đòn nặng nề mỗi khi
// vượt ngưỡng lượng tử.
static inline int32_t citta_formula_viscous_size_drag(int32_t cur_size,
                                                      int32_t velocity,
                                                      int32_t quantum_shift,
                                                      int32_t drag_shift) {
  int32_t quantum_size = cur_size >> quantum_shift;
  // [INV-CORE-123] Cấm nhân 2 biến trạng thái (velocity * quantum_size).
  // Phải dùng Lượng Tử Hóa Bậc Thang (2^n) thông qua dịch bit.
  int32_t base_drag = velocity >> drag_shift;
  int32_t drag =
      citta_select(quantum_size > 0, base_drag << (quantum_size - 1), 0);
  return citta_select(velocity > drag, velocity - drag, 0);
}

// [5.Gen × 8.Phe] Mùi Tuổi Tác: Tế bào già nua bốc ra mùi hương đặc trưng.
static inline int32_t citta_formula_old_age_scent(int32_t gen, int32_t shift) {
  return gen >> shift;
}

// [8.Phe × 3.Sca] Bỏng Axit (Acid Burn): Mùi hóa học quá đặc sẽ ăn mòn lớp vỏ.
static inline int32_t citta_formula_acid_burn(int32_t abs_scent,
                                              int32_t shift) {
  return abs_scent >> shift;
}

// =========================================================================
// [EVO-55] HÀM TRUYỀN HRIDAYA (Metabolic Transfer Functions)
// =========================================================================

// #69: Hridaya Spanda — Hàm Truyền Tĩnh (Amplitude Only)
// KHÔNG BẢO TOÀN NĂNG LƯỢNG: Đỉnh bị nén do half-sin là hàm lõm.
// Floor (khẩu phần tối thiểu) được CỘNG ĐỘC LẬP — đảm bảo Monotonic Decay.
// Axiom: A33 (Zero Branching), A45 (Chokepoint)
static inline int32_t citta_formula_hridaya_static(int32_t value,
                                                   int32_t max_val,
                                                   int32_t compress_shift) {
  // Dùng shift=2 trong half_sin để giảm xung lực đầu ra 4 lần (Pre-scaling hợp
  // lệ)
  int32_t sin_val = citta_half_sin(value, max_val, 2);
  int32_t peak = citta_half_sin(max_val >> 1, max_val, 2);
  int32_t floor_val = peak >> (compress_shift + 1);
  return floor_val + (sin_val >> compress_shift);
}

// #70: Động Mạch Chủ (Aortic Feed)
// Máu (Ojas) đổ vào → hridaya_static nén → Reserve. Liên tục, không rẽ nhánh.
// Axiom: A33 (Zero Branching)
static inline int32_t citta_formula_aortic_feed(int32_t food_only,
                                                int32_t max_ojas,
                                                int32_t compress_shift) {
  return citta_formula_hridaya_static(food_only, max_ojas, compress_shift);
}

// #71: Q10 Temperature — Nhiệt phân Trao đổi chất (A45, EVO-66)
// Mặt trời chiếu càng gắt (heat cao), đốt năng lượng càng nhanh.
// multiplier = 1 + (heat >> q10_shift). VD: Heat=255, shift=6 → x4.
static inline int citta_formula_q10_metabolism(int base_starve, int heat,
                                               int q10_shift) {
  return base_starve * (1 + (heat >> q10_shift));
}


// #73: Pha Loãng Vật Lý (Thermodynamic Dilution — EVO-66, INV-CORE-137)
// Đơn bào (Amip) không có hội đồng chia cơm. Khi N cá thể cùng đứng trên
// một ô tài nguyên, mỗi cá thể chỉ hấp thụ được resource/N.
// Axiom: A33 (Zero Branching), INV-CORE-137 (Hệ Quy Chiếu Đơn Bào)
static inline int32_t citta_formula_thermodynamic_dilution(int32_t resource,
                                                           int32_t quorum) {
  int32_t safe_quorum = citta_select(quorum > 0, quorum, 1);
  return resource / safe_quorum;
}

// #74: Kiến Tạo Bình Nguyên Lục Địa (Plateau Genesis — INV-EARTH-071)
// Cắt bằng đỉnh núi nhọn thành một cao nguyên phẳng (ocean_factor = 0).
// Trả về khoảng cách từ R đến biên của Bình Nguyên.
static inline int32_t citta_formula_plateau_genesis(int32_t abs_diff,
                                                    int32_t radius) {
  return citta_select(abs_diff > radius, abs_diff - radius, 0);
}

#ifdef __cplusplus
}
#endif

#endif // CITTA_FORMULA_REGISTRY_HPP
