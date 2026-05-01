#include <stdio.h>
#include <stdint.h>

static inline int32_t citta_select(int32_t condition, int32_t true_val, int32_t false_val) {
    int32_t mask = -(condition != 0);
    return (true_val & mask) | (false_val & ~mask);
}

static inline int32_t citta_formula_birth_gate_v2(
    int32_t birth_timer, int32_t reserve, int32_t ojas,
    int32_t density, int32_t necromone,
    int32_t threshold_reserve, int32_t density_max, int32_t necromone_block) {
    int timer_ok   = -(birth_timer == 0);
    int fed        = -(reserve >= threshold_reserve);
    int safe_pop   = -(density < density_max);
    int low_death  = -(necromone < necromone_block);
    return timer_ok & fed & safe_pop & low_death;
}

int main() {
    int birth_timer = 0;
    int reserve = 248;
    int ojas = -40;
    int density = 1;
    int necromone = 0;
    int threshold_reserve = 128;
    int density_max = 15;
    int necromone_block = 64;

    int gate = citta_formula_birth_gate_v2(birth_timer, reserve, ojas, density, necromone, threshold_reserve, density_max, necromone_block);
    
    int children_exist = -1;
    int q_can_birth = gate & children_exist;
    
    int womb_empty = 1;
    int do_birth = womb_empty & q_can_birth;
    
    printf("Gate: %d, Can Birth: %d, Do Birth: %d\n", gate, q_can_birth, do_birth);
    return 0;
}
