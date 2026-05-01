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
static inline int32_t citta_formula_dual_attraction(int32_t ojas, int32_t phero) {
    return (ojas * CITTA_FORMULA_OJAS_WEIGHT) + phero;
}

// 2. Density Crush (eff_ojas)
static inline int32_t citta_formula_density_crush(int32_t raw_ojas, int32_t density, int32_t penalty_alpha, int32_t noise) {
    return (raw_ojas * CITTA_FORMULA_DENSITY_WEIGHT) - (density * penalty_alpha * CITTA_FORMULA_DENSITY_WEIGHT) + noise;
}

// 3. Movement Inertia EMA
static inline int32_t citta_formula_inertia_ema(int32_t raw_step, int32_t last_step) {
    return last_step + ((CITTA_FORMULA_EMA_ALPHA * (raw_step - last_step)) >> CITTA_FORMULA_EMA_SHIFT);
}

// 4. Movement Cost — Đạo hàm cos(πx): chi phí thấp ở 2 cực (đói/no), cao ở giữa
static inline int32_t citta_formula_movement_cost(int32_t reserve, int32_t step, int32_t pivot, int32_t deriv_shift) {
    int deriv = pivot - reserve;
    int abs_d = citta_select(deriv > 0, deriv, -deriv);  // [0, pivot]
    int raw_cost = (step * (pivot - abs_d)) >> deriv_shift;
    return citta_select(raw_cost > 0, raw_cost, 0);
}

// 5. Queen Election Score (Environmental Pressure)
static inline int32_t citta_formula_election_score(int32_t density, int32_t ojas, int32_t phero) {
    return (ojas * CITTA_FORMULA_OJAS_WEIGHT) + phero + (density * CITTA_FORMULA_ELECTION_DENSITY_WEIGHT);
}

// 6. Tension Pump (Sankhara)
static inline int32_t citta_formula_tension_pump(int32_t old_tension, int32_t delta) {
    return old_tension + delta;
}

// =========================================================================
// THE RESPIRATORY CYCLE (Vòng Lặp Hô Hấp Kim Tự Tháp - 01/05/2026)
// =========================================================================

// 7. PB-6: Bipolar Pheromone (Mùi Sống / Mùi Chết)
// Bit 7 = Cực tính (1=Chết, 0=Sống). Bit 6..0 = Cường độ
static inline int32_t citta_formula_bipolar_scent(int32_t raw_scent, int32_t death_mask, int32_t inten_mask) {
    int is_death = -((raw_scent & death_mask) != 0);
    int intensity = raw_scent & inten_mask;
    return citta_select(is_death, -intensity, intensity);
}

// 8. PB-2: T6 Cannibalism (Ngòi Nổ Hô Hấp)
// Kiến đói ở vùng đông đúc → trả về ojas cực âm (-1000) để nổ Apoptosis
static inline int32_t citta_formula_t6_cannibalism(int32_t best_ojas, int32_t local_density, int32_t zeno_scar_floor, int32_t t6_penalty) {
    int cannibalism_threshold = zeno_scar_floor >> 2; // 1/4 chi phí sinh tử
    int is_overcrowded = -(local_density > cannibalism_threshold);
    int is_hungry = -(best_ojas <= 0);
    int t6_death = is_overcrowded & is_hungry;
    // PISTON_FACTOR=3 → -1000/3 = -333 → crush = 333 > 255 (Tension vọt MAX)
    return citta_select(t6_death, -t6_penalty, best_ojas);
}

// 9. PB-7: Biological Birth Gate (Đơn bào G1 Checkpoint + Đa bào Quorum)
// Tầng Đơn bào: birth_timer == 0 (Cell Cycle)
// Tầng Đa bào: no + có thức ăn + mật độ thấp + ít mùi chết
static inline int32_t citta_formula_birth_gate_v2(
    int32_t birth_timer, int32_t reserve, int32_t ojas,
    int32_t density, int32_t necromone,
    int32_t threshold_reserve, int32_t density_max, int32_t necromone_block) {
    int timer_ok   = -(birth_timer == 0);
    int fed        = -(reserve >= threshold_reserve);
    int has_food   = -(ojas > 0);
    int safe_pop   = -(density < density_max);
    int low_death  = -(necromone < necromone_block);
    return timer_ok & fed & has_food & safe_pop & low_death;
}

// 10. PB-7: Movement Speed — Sin parabola: đói chậm, vừa nhanh, no chậm
// Xấp xỉ sin(π * reserve/255) ≈ 4x(1-x) bằng parabola integer
static inline int32_t citta_formula_movement_speed(int32_t reserve, int32_t tension_max, int32_t shift) {
    return (reserve * (tension_max - reserve)) >> shift;  // ∈ [0, 2] with shift=13
}

// 12. PB-7: Migration Pressure — Overfed + đông → boost tốc độ (thay S6 tension)
// Cell no mà không đẻ được → chạy ra vùng trống thay vì nổ chết
static inline int32_t citta_formula_migration_pressure(
    int32_t reserve, int32_t density,
    int32_t void_filled, int32_t density_max, int32_t boost) {
    int overfed  = -(reserve >= void_filled);
    int crowded  = -(density >= density_max);
    return boost & (overfed & crowded);  // 0 hoặc MIGRATION_BOOST
}

// 13. PB-7: Trophallaxis — Truyền thức ăn qua Hố Giun (Fick's Law rời rạc)
// Cell no truyền reserve cho cell đói qua mạng lưới hàng xóm
// transfer > 0: cho đi. transfer < 0: nhận. transfer = 0: cân bằng.
// A21 Bảo toàn: tổng reserve giảm nhẹ do tax (nhiệt trao đổi chất)
static inline int32_t citta_formula_trophallaxis(
    int32_t my_reserve, int32_t neighbor_reserve, int32_t shift) {
    return (my_reserve - neighbor_reserve) >> shift;
}

// 14. PB-7: Excretion Pheromone — Cell no thải chất thải hấp dẫn
// Cường độ ∝ reserve (càng no → thải càng nhiều → hút cell đói đến)
// Trả về: cường độ mùi trail [0, 31] với shift=3
// Chi phí bài tiết tính riêng bởi caller
static inline int32_t citta_formula_excretion_pheromone(
    int32_t reserve, int32_t excretion_shift, int32_t inten_mask) {
    return (reserve >> excretion_shift) & inten_mask;
}

#ifdef __cplusplus
}
#endif

#endif // CITTA_FORMULA_REGISTRY_HPP
