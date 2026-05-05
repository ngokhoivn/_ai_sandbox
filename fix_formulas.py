with open("citta/formula_registry.hpp", "a") as f:
    f.write("""
// [EVO-63] Đồng Hồ Ngoại Di Truyền
static inline int32_t citta_formula_epigenetic_clock(int32_t tension, int32_t ojas, int32_t tension_shift, int32_t ojas_shift) {
    int32_t age_acceleration = tension >> tension_shift;
    int32_t age_rejuvenation = ojas >> ojas_shift;
    return age_acceleration - age_rejuvenation;
}

// [EVO-64] Sự Hoại Tử Toàn Diện (Somatic Atrophy & Decay)
static inline int32_t citta_formula_somatic_atrophy(int32_t reserve, int32_t base_size, int32_t shift, int32_t void_filled) {
    int32_t hunger = void_filled - reserve;
    int32_t atrophy = hunger >> shift;
    return citta_select(base_size > atrophy, base_size - atrophy, 1);
}

static inline int32_t citta_formula_scar_cripple(int32_t scar, int32_t velocity, int32_t shift) {
    int32_t cripple = scar >> shift;
    return citta_select(velocity > cripple, velocity - cripple, 0);
}

static inline int32_t citta_formula_velocity_wind(int32_t velocity, int32_t pheromone_emission, int32_t shift) {
    int32_t wind_dilution = velocity >> shift;
    return citta_select(pheromone_emission > wind_dilution, pheromone_emission - wind_dilution, 0);
}

static inline int32_t citta_formula_senility_drag(int32_t gen, int32_t velocity, int32_t shift) {
    int32_t drag = gen >> shift;
    return citta_select(velocity > drag, velocity - drag, 0);
}

static inline int32_t citta_formula_old_age_scent(int32_t gen, int32_t shift) {
    return gen >> shift;
}

static inline int32_t citta_formula_acid_burn(int32_t abs_scent, int32_t shift) {
    return abs_scent >> shift;
}
""")
