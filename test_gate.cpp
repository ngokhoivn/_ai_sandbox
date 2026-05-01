#include <stdio.h>
#include <stdint.h>

static inline int32_t citta_formula_birth_gate_v2(
    int32_t birth_timer, int32_t reserve, int32_t ojas,
    int32_t density, int32_t necromone,
    int32_t threshold_reserve, int32_t density_max, int32_t necromone_block) {
    int timer_ok   = -(birth_timer == 0);
    int fed        = -(reserve >= threshold_reserve) | -(ojas > 0);
    int safe_pop   = -(density < density_max);
    int low_death  = -(necromone < necromone_block);
    return timer_ok & fed & safe_pop & low_death;
}

int main() {
    int r = citta_formula_birth_gate_v2(0, 0, 0, 0, 0, 128, 64, 64);
    printf("Result: %d\n", r);
    return 0;
}
