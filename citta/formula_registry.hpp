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

#define CITTA_FORMULA_OJAS_WEIGHT 3
#define CITTA_FORMULA_DENSITY_WEIGHT 4
#define CITTA_FORMULA_EMA_ALPHA 128
#define CITTA_FORMULA_EMA_SHIFT 8
#define CITTA_FORMULA_ELECTION_DENSITY_WEIGHT 10
#define CITTA_FORMULA_MOVEMENT_TAX_SHIFT 1

// 1. Ojas Attraction (Chỉ nhận Ojas, Cấm trộn Phero)
static inline int32_t citta_formula_ojas_weighted(int32_t ojas) {
  return (ojas * CITTA_FORMULA_OJAS_WEIGHT);
}

// 2. Density Crush (eff_ojas)
static inline int32_t citta_formula_density_crush(int32_t raw_ojas,
                                                  int32_t density,
                                                  int32_t penalty_alpha,
                                                  int32_t noise) {
  return (raw_ojas * CITTA_FORMULA_DENSITY_WEIGHT) -
         (density * penalty_alpha * CITTA_FORMULA_DENSITY_WEIGHT) + noise;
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
static inline int32_t citta_formula_hridaya_static(int32_t val, int32_t max_val, int32_t compress_shift);

// M-1: [3.Sca × 9.Siz] Retraction Reflex (Rụt vòi khi đau)
// CHỈ dùng cho HÌNH DÁNG VẬT LÝ (HUD display, va chạm).
// KHÔNG dùng cho hành vi quét radar (đã xử lý bởi wing_amplitude).
// [EVO-51 Audit] Tách biệt shape vs behavior để tránh Double Penalty.
static inline int32_t citta_formula_scar_retraction(int32_t raw_size, int32_t scar) {
  // scar >> 2: Sẹo ăn mòn 25% kích thước mỗi đơn vị sẹo
  int32_t effective_size = raw_size - (scar >> 2);
  // Branchless floor: không cho < 1 (tế bào vẫn tồn tại ở size=1)
  int32_t is_dead = -(effective_size <= 0);
  return (effective_size & ~is_dead) | (1 & is_dead);
}

// M-2: [9.Siz × 8.Phe] Giant Pheromone (Gió khổng lồ)
// Size khuếch đại cường độ mùi bài tiết.
// size=1 → +0, size=4 → +3 (trên nền base_phero)
static inline int32_t citta_formula_giant_phero(int32_t base_phero, int32_t size,
                                                 int32_t default_size) {
  return base_phero + (size - default_size);
}

// M-5: [1.Ten × 6.Vel] Panic Flight (Chạy trốn tử thần)
// Hoảng loạn làm tăng nội lực vận tốc di chuyển
// tension=0 → +0, tension=255 → +7 (trên nền base=1)
// [EVO-55 P2] Dùng Hridaya nén gia tốc. Càng hoảng loạn càng chạy nhanh nhưng sẽ hụt hơi ở đỉnh.
static inline int32_t citta_formula_panic_flight(int32_t base_velocity,
                                                 int32_t tension,
                                                 int32_t max_tension,
                                                 int32_t shift) {
  int32_t flight_boost = citta_formula_hridaya_static(tension, max_tension, shift);
  return base_velocity + flight_boost;
}

// M-6: [8.Phe × 1.Ten] Pheromone Panic Resonance (Cộng hưởng hoảng loạn)
// Mùi hóa học nồng nặc gây ngột ngạt và hoảng loạn
// [EVO-55 P2] Nén mức hoảng loạn lây nhiễm bằng Hridaya. Ngửi quá nhiều máu cũng bị lờn mùi.
// scent_nav ∈ [0..510], max_scent = 510. Dải đủ rộng cho half-sin.
static inline int32_t citta_formula_phero_panic_resonance(int32_t scent,
                                                          int32_t max_scent,
                                                          int32_t shift) {
  return citta_formula_hridaya_static(scent, max_scent, shift);
}

// M-7: [9.Siz × 3.Sca] Surface Area Trauma (Diện tích chấn thương)
// Tế bào càng lớn, sát thương nhận vào khi bị tấn công càng nhân lên.
// size=1 → mult=1 (x1), size=2 → mult=2 (x2), size=4 → mult=4 (x4)
static inline int32_t citta_formula_surface_area_trauma(int32_t base_damage,
                                                         int32_t size,
                                                         int32_t default_size) {
  int32_t extra_area = size - default_size;
  int32_t is_pos = -(extra_area > 0);
  int32_t multiplier = 1 + (extra_area & is_pos);
  return base_damage * multiplier;
}

// M-4: [1.Ten × 9.Siz] Claustrophobia Tax (Thuế béo phì)
// Tuyến tính có ngưỡng: chỉ phạt khi size > default.
// size=1→0, size=2→weight, size=3→2*weight, size=4→3*weight
static inline int32_t citta_formula_claustrophobia_tax(int32_t size,
                                                        int32_t default_size,
                                                        int32_t weight) {
  int32_t excess = size - default_size;
  int32_t is_pos = -(excess > 0);
  return (excess * weight) & is_pos;
}

// M-8: [6.Vel × 1.Ten] Kinetic Friction (Ma sát động năng)
// Vận tốc cao xé rách không gian, tạo ra lực căng ma sát.
static inline int32_t citta_formula_kinetic_friction(int32_t internal_force, int32_t shift) {
    return internal_force >> shift;
}

// M-9: [1.Ten × 8.Phe] Stress Excretion (Rỉ máu hoảng loạn)
// Căng thẳng tột độ khiến tế bào bài tiết ra mùi cảnh báo (Necromone)
// [EVO-55 P2] Lượng máu rỉ ra nén qua Hridaya, tránh ô nhiễm bầu không khí đến mức tuyệt chủng.
static inline int32_t citta_formula_stress_excretion(int32_t tension, int32_t threshold, int32_t shift, int32_t death_mask, int32_t inten_mask) {
    int32_t is_stressed = -(tension > threshold);
    int32_t stress_scent = citta_formula_hridaya_static(tension, 255, shift) & inten_mask; // [BYPASS_MAGIC] 255 = VOID_FILLED
    return (death_mask | stress_scent) & is_stressed;
}

// =========================================================================
// THE RESPIRATORY CYCLE (Vòng Lặp Hô Hấp Kim Tự Tháp - 01/05/2026)
// =========================================================================

// 7. PB-6: Bipolar Pheromone (Mùi Sống / Mùi Chết)
// Bit 7 = Cực tính (1=Chết, 0=Sống). Bit 6..0 = Cường độ
static inline int32_t citta_formula_bipolar_scent(int32_t raw_scent,
                                                  int32_t death_mask,
                                                  int32_t inten_mask) {
  int is_death = -((raw_scent & death_mask) != 0);
  int intensity = raw_scent & inten_mask;
  return citta_select(is_death, -intensity, intensity);
}

// 8. PB-2: T6 Cannibalism (Ngòi Nổ Hô Hấp)
// Kiến đói ở vùng đông đúc → trả về ojas cực âm (-1000) để nổ Apoptosis
static inline int32_t citta_formula_t6_cannibalism(int32_t best_ojas,
                                                   int32_t local_density,
                                                   int32_t zeno_scar_floor,
                                                   int32_t t6_penalty) {
  int cannibalism_threshold = zeno_scar_floor >> 2; // 1/4 chi phí sinh tử
  int is_overcrowded = -(local_density > cannibalism_threshold);
  int is_hungry = -(best_ojas <= 0);
  int t6_death = is_overcrowded & is_hungry;
  // PISTON_FACTOR=3 → -1000/3 = -333 → crush = 333 > 255 (Tension vọt MAX)
  return citta_select(t6_death, -t6_penalty, best_ojas);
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
// #10: Movement Speed (A33) — [DEPRECATED by EVO-51]
// Được thay thế bằng citta_formula_wing_amplitude.
// =========================================================================
static inline int32_t citta_formula_movement_speed(int32_t reserve,
                                                    int32_t tension_max,
                                                    int32_t shift) {
  int32_t DAMPENING_COMP_SHIFT = 8; // [BYPASS_MAGIC]
  return citta_half_sin(reserve, tension_max, citta_max(0, shift - DAMPENING_COMP_SHIFT)); // [Kỳ Quan 14]
}

// =========================================================================
// [EVO-51] Tái định nghĩa: Biên Độ Cánh Bướm (Wing Amplitude)
// Trước: Tốc độ di chuyển tĩnh = f(reserve)
// Sau:   Biên độ quét radar = f(reserve) × (1 - tension/255)
// Bướm trẻ (tension thấp): quét xa. Bướm già (tension cao): quét gần.
// =========================================================================
static inline int32_t citta_formula_wing_amplitude(int32_t reserve,
                                                    int32_t tension,
                                                    int32_t scar,
                                                    int32_t tension_max,
                                                    int32_t base_amplitude,
                                                    int32_t shift_factor) {
  // Sức mạnh cơ bản từ dự trữ (No → mạnh, Đói → yếu), strength in [0, 63]
  int32_t strength = citta_half_sin(reserve, tension_max, 0); // [BYPASS_MAGIC]
  // Suy giảm theo tuổi: [0, 255]
  int32_t age_decay = citta_void_padding_i32(tension_max) - tension; // [BYPASS_MAGIC]
  // Cánh rách: [0, 255]
  int32_t wing_health = citta_void_padding_i32(tension_max) - scar; // [BYPASS_MAGIC]
  
  int64_t raw_amp = (int64_t)base_amplitude * (int64_t)strength * (int64_t)age_decay * (int64_t)wing_health;
  int32_t amplitude = (int32_t)(raw_amp >> shift_factor); 
  // Tối thiểu 1 pixel (bướm sắp chết vẫn quét được 1 ô xung quanh)
  return citta_select(amplitude > 0, amplitude, 1); // [BYPASS_MAGIC]
}

// 12. PB-7: Migration Pressure — Overfed + đông → boost tốc độ (thay S6
// tension) Cell no mà không đẻ được → chạy ra vùng trống thay vì nổ chết
static inline int32_t citta_formula_migration_pressure(int32_t reserve,
                                                       int32_t density,
                                                       int32_t void_filled,
                                                       int32_t density_max,
                                                       int32_t boost) {
  int overfed = -(reserve >= void_filled);
  int crowded = -(density >= density_max);
  return boost & (overfed & crowded); // 0 hoặc MIGRATION_BOOST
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

// 14. PB-7: Excretion Pheromone — Cell no thải chất thải hấp dẫn
// Cường độ ∝ reserve (càng no → thải càng nhiều → hút cell đói đến)
// Trả về: cường độ mùi trail [0, 31] với shift=3
// Chi phí bài tiết tính riêng bởi caller
static inline int32_t citta_formula_excretion_pheromone(int32_t reserve,
                                                        int32_t excretion_shift,
                                                        int32_t inten_mask) {
  return (reserve >> excretion_shift) & inten_mask;
}

// 15. PB-8: Death Excretion — Xác chết xịt mùi chết (Cặp 8→3→7)
// Cell nổ → cường độ mùi ∝ sẹo tích lũy → pheromone = ánh sáng yếu cho survivor
// Bit7 = 1 (SCENT_DEATH_MASK = 128): đánh dấu mùi CHẾT
// Bit6..0: cường độ = scar >> shift (shift=1 → max 127 → full intensity)
// Derivation: shift = CITTA_FORMULA_MOVEMENT_TAX_SHIFT = 1
// A21 Bảo toàn: Sẹo → Mùi. Năng lượng không mất, chỉ chuyển dạng.
static inline int32_t citta_formula_death_excretion(int32_t scar, int32_t shift,
                                                    int32_t death_mask,
                                                    int32_t inten_mask) {
  int intensity = (scar >> shift) & inten_mask; // [0, 127]
  return death_mask | intensity;                // bit7=1 (chết) | cường độ
}

// 16. PB-8: Pheromone Decay — Mùi tự phân hủy theo thời gian (Cặp 7: Sáng→Tối)
// Ngăn mùi chết tồn tại vĩnh cửu. Scent giảm 1 đơn vị/tick (evaporation).
// Khi cường độ = 0 → mùi biến mất hoàn toàn.
// A5 Một chiều: Thời gian xóa mọi dấu vết. Không có gì vĩnh cửu.
static inline int32_t citta_formula_pheromone_decay(int32_t current_scent,
                                                    int32_t decay_rate,
                                                    int32_t inten_mask,
                                                    int32_t death_mask) {
  int intensity = current_scent & inten_mask;
  int polarity = current_scent & death_mask;
  int decayed = intensity - decay_rate;
  int alive = -(decayed > 0);
  return (polarity | (decayed & inten_mask)) & alive;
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

// 18. Courtship Pheromone Emit
static inline int32_t citta_formula_courtship_emit(int32_t sex,
                                                   int32_t base_intensity,
                                                   int32_t mask_death,
                                                   int32_t mask_inten) {
  int is_female = -(sex == 1);
  int polarity = is_female & mask_death; // Nữ = có bit phân cực
  return polarity | (base_intensity & mask_inten);
}

// 18.5 [EVO-39 / EVO-40] Ngưỡng Reserve động theo Scent (Bình đẳng tuyệt đối)
// Trail → hạ ngưỡng (đẻ dễ), Necro → nâng ngưỡng (đẻ khó)
static inline int32_t citta_formula_scent_birth_threshold(
    int32_t net_scent,          // bipolar_scent [-127, +127]
    int32_t base_threshold,     // HALF_RESERVE = 128
    int32_t shift,              // NECRO_SHIFT_BASE = 5
    int32_t amplify_shift,      // DRAWER_COUNT - 3 = 3 (khuếch đại ×8)
    int32_t min_threshold,      // 64
    int32_t max_threshold) {    // 224
    
    int scent_mod = net_scent >> shift;                     // [-3, +3]
    int delta = scent_mod << amplify_shift;                 // [-24, +24]
    int threshold = base_threshold - delta;                 // [104, 152]
    
    threshold = citta_clamp(threshold, min_threshold, max_threshold);
    return threshold;
}

// 19. Sexual Birth Gate
static inline int32_t
citta_formula_sexual_birth_gate(int32_t my_sex, int32_t my_reserve,
                                int32_t courtship_smell, int32_t local_density,
                                int32_t reserve_threshold, int32_t density_max,
                                int32_t mask_death, int32_t mask_inten) {

  int is_ready = -(my_reserve >= reserve_threshold);
  int is_safe = -(local_density < density_max);

  int smell_polarity = courtship_smell & mask_death;
  int smell_intensity = courtship_smell & mask_inten;

  int my_polarity = -(my_sex == 1) & mask_death;
  int diff_polarity = -(smell_polarity != my_polarity); // Mùi của giới đối lập
  int has_smell = -(smell_intensity > 0);

  return is_ready & is_safe & diff_polarity & has_smell;
}

// 20. §3 Precessing Cone: Half-Sin Birth Budget
// Sóng Sin tự phẳng, KHÔNG CẦN CAPPING logic (citta_select).
// Lên chậm, giữ đỉnh lâu, xuống nhanh
// alive=0 → 0 (trống), alive=K/2 → MAX (đỉnh), alive=K → 0 (quá đông)
// Shift = AXIS_COUNT + DRAWER_COUNT = 13 (dẫn xuất, không hardcode)
static inline int32_t citta_formula_half_sin_birth_budget(int32_t alive,
                                                          int32_t max_cap,
                                                          int32_t shift) {
  return citta_half_sin(alive, max_cap, shift);
}

// =========================================================================
// [EVO-49] TOÁN HỌC DI CHUYỂN VÀ ĐỊNH HƯỚNG CHO KAYA
// Bảo toàn Sẹo/ADN: Các hàm này chỉ tính hướng đi (output = dx, dy, thrust).
// Không hàm nào chạm vào SoulboundDNA hay shunyata_void.
// =========================================================================

// Struct trả về cho Chained Max (an toàn vì AGNI biên dịch .c bằng g++ C++2b)
struct CittaNavDir { int best; int dx; int dy; };

// #44: Chained Max 4-Direction (A33, A53) - [DEPRECATED by EVO-51 Rose Radar]
static inline struct CittaNavDir citta_formula_chained_max_4dir(
    int o_c, int o_l, int o_r, int o_u, int o_d) {
    struct CittaNavDir res = {o_c, 0, 0};
    int go_l = (o_l > res.best);
    res.best = citta_select(go_l, o_l, res.best);
    res.dx = citta_select(go_l, -1, res.dx);
    res.dy = citta_select(go_l, 0, res.dy);
    
    int go_r = (o_r > res.best);
    res.best = citta_select(go_r, o_r, res.best);
    res.dx = citta_select(go_r, 1, res.dx);
    res.dy = citta_select(go_r, 0, res.dy);
    
    int go_u = (o_u > res.best);
    res.best = citta_select(go_u, o_u, res.best);
    res.dx = citta_select(go_u, 0, res.dx);
    res.dy = citta_select(go_u, -1, res.dy);
    
    int go_d = (o_d > res.best);
    res.best = citta_select(go_d, o_d, res.best);
    res.dx = citta_select(go_d, 0, res.dx);
    res.dy = citta_select(go_d, 1, res.dy);
    
    return res;
}

// #45: Gradient Force (A33, A45)
static inline int citta_formula_gradient_force(int diff, int shift) {
    return citta_select(diff > 0, diff >> shift, 0);
}

// #46: Scent Thrust (A33)
static inline int citta_formula_scent_thrust(int phero_val, int shift) {
    return phero_val >> shift;
}

// #47: Ojas Excitement (A45)
static inline int citta_formula_ojas_excitement(int o_c, int shift) {
    return o_c >> shift;
}

// #48: Lunar Sensitivity Shift (A33)
static inline int citta_formula_lunar_shift(
    int o_c, int base_shift, int lunar_bonus, int solar_threshold) {
    int is_lunar_local = -(o_c > 0) & ~(-(o_c > solar_threshold));
    return base_shift - (is_lunar_local & lunar_bonus);
}

// #49: Coordinate Clamp (A33, A54)
static inline int citta_formula_coord_clamp(int val, int max_val) {
    return citta_clamp(val, 0, max_val - 1);
}

// #50: Jitter Fallback — Random walk mù lòa (A33) - [DEPRECATED by EVO-51 Theta Fallback]
static inline int citta_formula_jitter_fallback(
    int completely_lost, int jitter_val, int planned_step) {
    return citta_select(completely_lost, jitter_val, planned_step);
}

// #51: Movement Thrust — Dồn kênh I/O Nội Lực + Ngoại Lực (A45, A51)
static inline int citta_formula_movement_thrust(
    int internal_force, int f_gradient, int f_scent, int f_ojas_scent) {
    return internal_force + f_gradient + f_scent + f_ojas_scent;
}

// #52: Ensure Minimum Step (A33)
static inline int citta_formula_ensure_min_step(int step, int min_val) {
    return citta_select(step > 0, step, min_val);
}

// #53: Cascade Navigation Select (A53 — Anti-Matter Paradox)
static inline int citta_formula_cascade_select(
    int no_ojas_diff, int phero_val, int ojas_val) {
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
    struct CittaNadiBlobState st, int32_t i, int32_t val, int32_t is_valid, int32_t solidThreshold, int32_t currentGate, int32_t gapTolerance) {
    
    int32_t is_solid = (val > solidThreshold);
    int32_t is_empty = (val <= currentGate);
    int32_t is_first = (st.currentMin == -1) & is_valid;
    
    st.currentMin = citta_select(is_first, i, st.currentMin);
    st.currentMass = citta_select(is_first, val, st.currentMass + (val * is_valid));
    st.lastSolidIndex = citta_select(is_first, -1, st.lastSolidIndex);

    st.lastValidIndex = citta_select(is_valid, i, st.lastValidIndex);
    st.gapCount = citta_select(is_solid, 0, st.gapCount);
    st.lastSolidIndex = citta_select(is_solid, i, st.lastSolidIndex);

    int32_t active_blob = (st.currentMin != -1);
    int32_t empty_in_blob = is_empty & active_blob;
    st.gapCount = st.gapCount + empty_in_blob; 
    
    int32_t trigger_cut = empty_in_blob & (st.gapCount > gapTolerance);
    
    int32_t fallbackMax = citta_select(st.lastValidIndex != -1, st.lastValidIndex, i);
    int32_t blobMax = citta_select(st.lastSolidIndex != -1, st.lastSolidIndex, fallbackMax);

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
static inline struct CittaNadiBlobState citta_formula_nadi_blob_finalize(
    struct CittaNadiBlobState st, int32_t size) {
    int32_t active_blob = (st.currentMin != -1);
    int32_t fallbackMax = citta_select(st.lastValidIndex != -1, st.lastValidIndex, size - 1);
    int32_t blobMax = citta_select(st.lastSolidIndex != -1, st.lastSolidIndex, fallbackMax);
    int32_t is_new_best = active_blob & (st.currentMass > st.maxMass);
    
    st.bestMin = citta_select(is_new_best, st.currentMin, st.bestMin);
    st.bestMax = citta_select(is_new_best, blobMax, st.bestMax);
    st.maxMass = citta_select(is_new_best, st.currentMass, st.maxMass);
    return st;
}

// #56: Nadi EMA Update (A33)
static inline int32_t citta_formula_nadi_ema(int32_t is_first_run, int32_t current_val, int32_t ema_update) {
    return citta_select(is_first_run, current_val, ema_update);
}

// #57: Nadi Hue Selection + Wrap-around (A33)
static inline int32_t citta_formula_nadi_hue(int32_t diff, int32_t is_r_max, int32_t is_g_max, int32_t is_b_max, int32_t h_r, int32_t h_g, int32_t h_b) {
    h_r = h_r + citta_select(h_r < 0, 180, 0); // [BYPASS_MAGIC]
    int32_t H = 0;
    H = citta_select(is_r_max, h_r, H);
    H = citta_select(is_g_max, h_g, H);
    H = citta_select(is_b_max, h_b, H);
    return citta_select(diff == 0, 0, H); // Màu xám/đen trắng → H = 0
}

// #58: Nadi Dwell Time Calculation (A33)
static inline uint8_t citta_formula_nadi_dwell(int32_t has_signal, int32_t cur_dwell, int32_t inv_pillars) {
    int32_t inc_dwell = citta_min(cur_dwell + 1, 255); // [BYPASS_MAGIC]
    int32_t dec_dwell = citta_max(cur_dwell - inv_pillars, 0);
    return (uint8_t)citta_select(has_signal, inc_dwell, dec_dwell);
}

// #59: HSV Threshold Range Mapper (A33)
static inline uint8_t citta_formula_hsv_in_range(int32_t is_in_range) {
    return (uint8_t)citta_select(is_in_range, 0xFF, 0x00); // [BYPASS_MAGIC]
}

// =====================================================================
// SROTA RAKTA (THÍNH GIÁC) SSOT FORMULAS (#60 - #62)
// =====================================================================

// #60: Srota Dukkha Logarithmic Compression (A33)
static inline uint8_t citta_formula_srota_dukkha_log(uint32_t val) {
    uint32_t safe_val = val | (val == 0);
    uint8_t log2_val = 31 - citta_clz(safe_val); // [BYPASS_MAGIC]
    return (uint8_t)citta_select_ull(val != 0, (log2_val * 8), 0); // [BYPASS_MAGIC]
}

// #61: Srota Dukkha Normalization Threshold (A33)
static inline uint8_t citta_formula_srota_norm_threshold(uint8_t mmax) {
    return (uint8_t)citta_select_ull(mmax > 32, (mmax - 32), 0); // [BYPASS_MAGIC]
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
    int32_t R, int32_t G, int32_t B,
    int32_t min_H, int32_t min_S, int32_t min_V,
    int32_t max_H, int32_t max_S, int32_t max_V
) {
    int32_t max_c = citta_max(R, citta_max(G, B));
    int32_t min_c = citta_min(R, citta_min(G, B));
    int32_t diff  = max_c - min_c;
    int32_t V = max_c;
    int32_t safe_V = citta_void_padding_i32(V);
    int32_t S = (255 * diff) / safe_V; // [BYPASS_MAGIC]

    int32_t h_r = citta_rounded_div(30 * (G - B), diff); // [BYPASS_MAGIC]
    int32_t h_g = 60 + citta_rounded_div(30 * (B - R), diff); // [BYPASS_MAGIC]
    int32_t h_b = 120 + citta_rounded_div(30 * (R - G), diff); // [BYPASS_MAGIC]

    int32_t is_r_max = (max_c == R);
    int32_t is_g_max = (max_c == G) & (max_c != R);
    int32_t is_b_max = (max_c == B) & (max_c != R) & (max_c != G);

    int32_t H = citta_formula_nadi_hue(diff, is_r_max, is_g_max, is_b_max, h_r, h_g, h_b);

    int32_t valid_H = (H >= min_H) & (H <= max_H);
    int32_t valid_S = (S >= min_S) & (S <= max_S);
    int32_t valid_V = (V >= min_V) & (V <= max_V);

    int32_t is_in_range = valid_H & valid_S & valid_V;
    return citta_formula_hsv_in_range(is_in_range);
}

// #65: Srota Audio Context Selector (A33)
static inline int32_t citta_formula_srota_ctx_select(int32_t is_exp_ctx, int32_t exp_ctx, int32_t def_ctx) {
    return (int32_t)citta_select_ull(is_exp_ctx, exp_ctx, def_ctx);
}

// #66: Srota Safe Element Count (A33)
static inline int32_t citta_formula_srota_safe_elems(int32_t n_elems) {
    return n_elems + (int32_t)citta_select_ull(n_elems <= 0, 1, 0); // [BYPASS_MAGIC]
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
    return citta_q4_ratio(reserve, effective_velocity + 1); // [BYPASS_MAGIC]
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
// k = reserve / (velocity + 1): No+Chậm → nhiều cánh (tuần tra), Đói+Nhanh → 1 cánh (săn mồi)
// theta tăng mỗi tick (tick_salt * THETA_STEP), overflow tự nhiên qua uint16_t
// amplitude = bán kính quét trên membrane (5-10 pixel)
//
// Axiom: A33 (Zero-Branching), A45 (Chokepoint — 1 primitive, 3 cách đọc)
// Cross-ref: EVO-51 §8.3
static inline void citta_formula_rose_wing(int32_t *dx, int32_t *dy,
                                            int32_t reserve,
                                            int32_t velocity,
                                            uint16_t theta,
                                            int32_t amplitude) {
    // k = Reserve / (Velocity + 1) — Cánh Quỹ Đạo (EVO-50 §3.3)
    int32_t k_q4 = citta_q4_ratio(reserve, velocity + 1); // [BYPASS_MAGIC]
    // Clamp k vào [1, 128] cánh (Q4.4: [16, 2048]) tránh k=0 (vô hình) và k quá lớn (tê liệt CPU)
    k_q4 = citta_clamp(k_q4, 16, 2048); // [BYPASS_MAGIC]
    // Primitive duy nhất — Kỳ Quan 15
    citta_rose_point(dx, dy, theta, k_q4, amplitude);
}

// =========================================================================
// [EVO-55] HÀM TRUYỀN HRIDAYA (Metabolic Transfer Functions)
// =========================================================================

// #69: Hridaya Spanda — Hàm Truyền Tĩnh (Amplitude Only)
// KHÔNG BẢO TOÀN NĂNG LƯỢNG: Đỉnh bị nén do half-sin là hàm lõm.
// Floor (khẩu phần tối thiểu) được CỘNG ĐỘC LẬP — đảm bảo Monotonic Decay.
// Axiom: A33 (Zero Branching), A45 (Chokepoint)
static inline int32_t citta_formula_hridaya_static(
    int32_t value, int32_t max_val, int32_t compress_shift) {
    int32_t sin_val = citta_half_sin(value, max_val, 0);
    int32_t peak = citta_half_sin(max_val >> 1, max_val, 0);
    int32_t floor_val = peak >> (compress_shift + 1);
    return floor_val + (sin_val >> compress_shift);
}

// #70: Quang Hợp Liên Tục (thay thế 3 pha Solar/Lunar/Dark)
// Ojas vào → hridaya_static nén → Reserve ra. Liên tục, không rẽ nhánh.
// Axiom: A33 (Zero Branching)
static inline int32_t citta_formula_continuous_feed(
    int32_t food_only, int32_t max_ojas, int32_t compress_shift) {
    return citta_formula_hridaya_static(food_only, max_ojas, compress_shift);
}

#ifdef __cplusplus
}
#endif

#endif // CITTA_FORMULA_REGISTRY_HPP
