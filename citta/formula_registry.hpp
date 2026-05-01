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

// 4. Movement Tax (Cost)
static inline int32_t citta_formula_movement_tax(int32_t actual_step) {
    return actual_step >> CITTA_FORMULA_MOVEMENT_TAX_SHIFT;
}

// 5. Queen Election Score (Environmental Pressure)
static inline int32_t citta_formula_election_score(int32_t density, int32_t ojas, int32_t phero) {
    return (ojas * CITTA_FORMULA_OJAS_WEIGHT) + phero + (density * CITTA_FORMULA_ELECTION_DENSITY_WEIGHT);
}

// 6. Tension Pump (Sankhara)
static inline int32_t citta_formula_tension_pump(int32_t old_tension, int32_t delta) {
    return old_tension + delta;
}

#ifdef __cplusplus
}
#endif

#endif // CITTA_FORMULA_REGISTRY_HPP
