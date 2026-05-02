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

// 1. Dual Attraction (raw_ojas)
static inline int32_t citta_formula_dual_attraction(int32_t ojas,
                                                    int32_t phero) {
  return (ojas * CITTA_FORMULA_OJAS_WEIGHT) + phero;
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

// 4. Movement Cost — Đạo hàm cos(πx): chi phí thấp ở 2 cực (đói/no), cao ở giữa
static inline int32_t citta_formula_movement_cost(int32_t reserve, int32_t step,
                                                  int32_t pivot,
                                                  int32_t deriv_shift) {
  int deriv = pivot - reserve;
  int abs_d = citta_select(deriv > 0, deriv, -deriv); // [0, pivot]
  int raw_cost = (step * (pivot - abs_d)) >> deriv_shift;
  return citta_select(raw_cost > 0, raw_cost, 0);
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

// 10. PB-7: Movement Speed — Sin parabola: đói chậm, vừa nhanh, no chậm
// Xấp xỉ sin(π * reserve/255) ≈ 4x(1-x) bằng parabola integer
static inline int32_t citta_formula_movement_speed(int32_t reserve,
                                                   int32_t tension_max,
                                                   int32_t shift) {
  return citta_parabola(reserve, tension_max, shift); // [Kỳ Quan 13] ∈ [0, 2]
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
    
    threshold = citta_select(threshold < min_threshold, min_threshold, threshold);
    threshold = citta_select(threshold > max_threshold, max_threshold, threshold);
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

// 20. §3 Precessing Cone: Parabolic Birth Budget
// Cùng mô hình 4x(1-x) với Movement Speed (#10)
// Lên chậm, giữ đỉnh lâu, xuống nhanh
// alive=0 → 0 (trống), alive=K/2 → MAX (đỉnh), alive=K → 0 (quá đông)
// Shift = AXIS_COUNT + DRAWER_COUNT = 13 (dẫn xuất, không hardcode)
// Cap tại BIRTH_DENSITY_MAX (15) để tránh nổ budget
static inline int32_t citta_formula_parabolic_birth_budget(int32_t alive,
                                                           int32_t max_cap,
                                                           int32_t shift,
                                                           int32_t cap) {
  // Ép kiểu sang 64-bit (long long) trước khi nhân để tránh Overflow 32-bit
  // Tại alive = 6520, max_cap = 335923 -> Tích = 2,147,707,560 > INT32_MAX
  // (2,147,483,647)
  int32_t raw =
      (int32_t)(((long long)alive * (long long)(max_cap - alive)) >> shift);
  int capped = citta_select(raw > cap, cap, raw);
  return citta_select(capped > 0, capped, 0);
}

#ifdef __cplusplus
}
#endif

#endif // CITTA_FORMULA_REGISTRY_HPP
