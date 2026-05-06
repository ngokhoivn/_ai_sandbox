// KHÔNG CHỈNH SỬA TAY! File Tự Động Sinh Từ samsara_matrix.json
#ifndef SOULBOUND_ZEN_MANDALA_HPP
#define SOULBOUND_ZEN_MANDALA_HPP

namespace zen {
namespace matrix {
namespace domain {
    inline constexpr int NUCLEUS = 1;
    inline constexpr int ALAYA = 2;
    inline constexpr int VIJNANA = 3;
    inline constexpr int GHRANA = 4;
    inline constexpr int CAKSU = 5;
    inline constexpr int SROTRA = 6;
    inline constexpr int KAYA = 7;
    inline constexpr int PHYSIOLOGY = 8;
    inline constexpr int VEDANA = 8;
    inline constexpr int SENSE_PATTERN = 9;
    inline constexpr int MANAS = 9;
    inline constexpr int VIKALPA = 10;
    inline constexpr int PHEROMONE = 160;
    inline constexpr int JIVITA = 1;
}
namespace opcode {
    inline constexpr int KRIYA_INGEST = 170;
    inline constexpr int PHEROMONE_HEARTBEAT = 161;
    inline constexpr int PHEROMONE_WARNING = 162;
    inline constexpr int PHEROMONE_REBOUND = 163;
    inline constexpr int SYSTEM_ACK = 172;
    inline constexpr int WARN_BUFFER_FULL = 253;
    inline constexpr int WARN_ORPHAN_HANDLER = 254;
    inline constexpr auto SYSTEM_RESET_APOPTOSIS = 0x13;
    inline constexpr auto CHAT_UPDATE = 0x21;
    inline constexpr auto CHAT_RESONATE = 0x22;
    inline constexpr auto CHAT_DEFEND = 0x23;
    inline constexpr auto CHAT_APOPTOSIS = 0x24;
    inline constexpr auto CHAT_CONTEXT = 0x25;
    inline constexpr auto SENSES = 0x81;
    inline constexpr auto MANAS_FIREWALL = 0x89;
    inline constexpr auto SCREAM_SYNC = 0xEE;
    inline constexpr auto SCREAM_DEATH = 0xFF;
    inline constexpr auto FRACTAL_DEATH_PREFIX = 0xEE00;
    inline constexpr auto SENSE_EMO = 0x01;
    inline constexpr auto SENSE_MANAS = 0x02;
    inline constexpr auto SENSE_CHAN = 0x04;
    inline constexpr auto SENSE_NHIN = 0x08;
    inline constexpr auto SENSE_NGHE = 0x10;
    inline constexpr auto SENSE_GIAC = 0x20;
    inline constexpr int PL_CATEGORY = 0;
    inline constexpr int PL_SUB_TYPE = 1;
    inline constexpr int PL_INTENSITY = 2;
    inline constexpr int PL_SOURCE = 3;
    inline constexpr int PL_DURATION = 4;
    inline constexpr auto GATEWAY_EMIT = 0x55;
    inline constexpr auto TELEMETRY_TENSION = 0x56;
    inline constexpr auto TELEMETRY_AXIOM = 0x57;
    inline constexpr auto TELEMETRY_REBOUND = 0x58;
}
namespace topology {
    inline constexpr int TELEMETRY_SHM_SIZE = 32;
    inline constexpr int PHEROMONE_SIZE = 32;
    inline constexpr int EEPROM_CELL_SIZE = 40;
    inline constexpr int INVARIANT_PILLARS = 4;
    inline constexpr int PILLAR_OFFSET = 25;
    inline constexpr int CHECKSUM_OFFSET = 31;
    inline constexpr int AXIS_COUNT = 7;
    inline constexpr int DRAWER_COUNT = 6;
    inline constexpr int PACKET_OFFSET_AXIS = 2;
    inline constexpr auto ORPHAN_DOMAIN = 0xFF;
    inline constexpr auto AXIOM_49_ID = 0x49;
    inline constexpr int PACKET_OFFSET_WEIGHT = 3;
    inline constexpr int PACKET_OFFSET_MANAS_ECHO = 3;
    inline constexpr int PACKET_OFFSET_VOID_ECHO = 4;
    inline constexpr int CAKSU_DRAWER_ID = 0;
    inline constexpr int SROTRA_DRAWER_ID = 1;
    inline constexpr int GHRANA_DRAWER_ID = 2;
    inline constexpr int JIHVA_DRAWER_ID = 3;
    inline constexpr int KAYA_DRAWER_ID = 4;
    inline constexpr int MANAS_DRAWER_ID = 5;
    inline constexpr int AXIS_ID_0 = 0;
    inline constexpr int AXIS_ID_1 = 1;
    inline constexpr int AXIS_ID_2 = 2;
    inline constexpr int AXIS_ID_3 = 3;
    inline constexpr int AXIS_ID_4 = 4;
    inline constexpr int AXIS_ID_5 = 5;
    inline constexpr int AXIS_ID_6 = 6;
    inline constexpr int VOID_OFFSET_TENSION = 0;
    inline constexpr int VOID_OFFSET_GEN = 4;
    inline constexpr int VOID_OFFSET_EMO_WEIGHT = 5;
    inline constexpr int VOID_OFFSET_BIRTH_TIMER = 6;
    inline constexpr int VOID_OFFSET_SEGMENTS = 7;
    inline constexpr int VOID_OFFSET_SIZE = 8;
    inline constexpr int VOID_OFFSET_SCAR = 1;
    inline constexpr int VOID_OFFSET_SHADOW_D0 = 2;
    inline constexpr int VOID_OFFSET_EPIGENETIC = 3;
    inline constexpr int VOID_OFFSET_MEMBRANE = 9;
    inline constexpr int VOID_EMPTY = 0;
    inline constexpr auto VOID_FILLED = 0xFF;
    inline constexpr int PISTON_FACTOR = 3;
    inline constexpr int DORMANT_SLOT_GATE_LOOP = 1;
    inline constexpr int DORMANT_SLOT_SOCIAL = 2;
    inline constexpr int DORMANT_SLOT_GRAVITY = 3;
    inline constexpr int DORMANT_SLOT_DETERM = 4;
    inline constexpr int VIKALPA_SHAPE_COUNT = 4;
    inline constexpr int VIKALPA_DIMS_OFFSET = 8;
    inline constexpr int VIKALPA_TENSION_OFFSET = 9;
    inline constexpr int VIKALPA_LABEL_OFFSET = 10;
    inline constexpr int VIKALPA_SHAPE_STRIDE = 2;
    inline constexpr int VIKALPA_BITSHIFT_8 = 8;
    inline constexpr int VIKALPA_TENSION_BOUNDARY = 100;
    inline constexpr int VIKALPA_MASK_BYTE = 255;
    inline constexpr int SCREAM_BUFFER_MAX_SIZE = 128;
    inline constexpr int SCREAM_PACKET_SIZE = 4;
    inline constexpr int SCREAM_OFFSET_ENERGY = 3;
    inline constexpr auto SCREAM_BUFFER_SAFE_LIMIT = SCREAM_BUFFER_MAX_SIZE - SCREAM_PACKET_SIZE;
    inline constexpr auto DNA_VOID_SIZE = 32 - topology::AXIS_COUNT - topology::DRAWER_COUNT - topology::INVARIANT_PILLARS;
    inline constexpr int MAX_ROUTES = 16;
    inline constexpr auto EEPROM_KARMA_SIZE = topology::PHEROMONE_SIZE;
    inline constexpr int NUANCE_NEUTRAL = 0;
    inline constexpr int NUANCE_HIGH_AX0 = 1;
    inline constexpr int NUANCE_LOW_AX0 = 2;
    inline constexpr int NUANCE_CAKSU_DOM = 3;
    inline constexpr int NUANCE_SROTRA_DOM = 4;
    inline constexpr auto PACKET_OFFSET_DRAWER = topology::PACKET_OFFSET_AXIS + topology::AXIS_COUNT;
    inline constexpr auto PACKET_OFFSET_NUANCE = topology::PACKET_OFFSET_DRAWER + topology::DRAWER_COUNT;
    inline constexpr int CELL_ALIGNMENT_SIZE = 32;
}
namespace physiology {
    inline constexpr int TOXIC_MEMBRANE_SHIFT = 2;
    inline constexpr int HEAT_MEMBRANE_SHIFT = 3;
    inline constexpr int WATER_REPAIR_SHIFT = 3;
    inline constexpr int HIBERNATE_INTERVAL = 60000;
    inline constexpr int RESONANCE_MAX = 127;
    inline constexpr int TRAUMA_MIN = -127;
    inline constexpr int TENSION_MAX = 255;
    inline constexpr auto MANAS_DECAY_SHIFT = topology::DRAWER_COUNT;
    inline constexpr auto ZENO_SCAR_FLOOR = (1 << MANAS_DECAY_SHIFT) - 1;
    inline constexpr auto BASE_TENSION_QUANTA = 200 >> 2;
    inline constexpr auto TENSION_INC_VEDANA = BASE_TENSION_QUANTA >> 2;
    inline constexpr auto TENSION_INC_MANAS = BASE_TENSION_QUANTA >> 3;
    inline constexpr auto TENSION_INC_KAYA = BASE_TENSION_QUANTA >> 1;
    inline constexpr auto TENSION_INC_DNA = BASE_TENSION_QUANTA >> 3;
    inline constexpr auto PUNISH_MANAS = BASE_TENSION_QUANTA >> 3;
    inline constexpr auto AXIS_THRESHOLD_HI = BASE_TENSION_QUANTA;
    inline constexpr auto AXIS_THRESHOLD_LO = -AXIS_THRESHOLD_HI;
    inline constexpr auto TRAUMA_DELTA = RESONANCE_MAX >> 1;
    inline constexpr auto TENSION_VOW_120 = RESONANCE_MAX - TRAUMA_DELTA;
    inline constexpr auto TENSION_THRESHOLD_576 = TENSION_MAX * topology::DRAWER_COUNT;
    inline constexpr int GRAVITY_SHIFT = 4;
    inline constexpr auto DRAWER_THRESHOLD_30 = RESONANCE_MAX / topology::INVARIANT_PILLARS;
    inline constexpr auto SHUNYATA_VOID_200 = TENSION_MAX - BASE_TENSION_QUANTA;
    inline constexpr auto SHUNYATA_VOID_INC = BASE_TENSION_QUANTA >> 2;
    inline constexpr int DEATH_APOPTOSIS_MAX = 255;
    inline constexpr int SCENT_PHASE_MASK = 224;
    inline constexpr int SCENT_INTEN_MASK = 31;
    inline constexpr int SCENT_PHASE_NECRO_MASK = 128;
    inline constexpr int SCENT_PHASE_PANIC_MASK = 96;
    inline constexpr auto SCENT_PHASE_TRAIL_MASK = RESONANCE_MAX >> 1;
    inline constexpr int SCENT_PHASE_GENESIS_MASK = 32;
    inline constexpr auto SCENT_PHASE_SHIFT = BASE_TENSION_QUANTA >> 3;
    inline constexpr auto SCENT_BIPOLAR_GRADIENT_BASE = BASE_TENSION_QUANTA >> 3;
    inline constexpr int SCENT_SCALED_SHIFT = 3;
    inline constexpr int SCENT_THRUST_MAX = 255;
    inline constexpr int T6_PENALTY = 1000;
    inline constexpr int HALF_RESERVE = 128;
    inline constexpr auto GESTATION_TICKS = physiology::ZENO_SCAR_FLOOR;
    inline constexpr auto DENSITY_RESISTANCE_SHIFT = topology::DRAWER_COUNT >> 1;
    inline constexpr auto FERTILITY_SHIFT = topology::DRAWER_COUNT - 1;
    inline constexpr auto SIN_SPEED_SHIFT = topology::AXIS_COUNT + topology::DRAWER_COUNT;
    inline constexpr int COST_DERIV_SHIFT = 7;
    inline constexpr auto MAX_SEGMENTS_ARRAY = physiology::ZENO_SCAR_FLOOR + 1;
    inline constexpr int INSTINCT_COUNT = 3;
    inline constexpr auto MIGRATION_BOOST = physiology::INSTINCT_COUNT;
    inline constexpr int TROPHALLAXIS_SHIFT = 3;
    inline constexpr int VENOUS_TRAIL_SHIFT = 3;
    inline constexpr int FEED_COMPRESS_SHIFT = 1;
    inline constexpr int VENOUS_TRAIL_COST_SHIFT = 4;
    inline constexpr auto BOOT_GRACE_TICKS = topology::VOID_FILLED - topology::PILLAR_OFFSET;
    inline constexpr auto HEALING_BIRTH_THRESHOLD = (1024 + physiology::ZENO_SCAR_FLOOR - 1) / physiology::ZENO_SCAR_FLOOR;
    inline constexpr auto SIGNED_BYTE_PIVOT = (topology::VOID_FILLED >> 1);
    inline constexpr auto SIGNED_BYTE_WRAP = (topology::VOID_FILLED + 1);
    inline constexpr int EMOTION_DELTA_COUNT = 35;
    inline constexpr int MANAS_STATES_COUNT = 4;
    inline constexpr auto EMOTION_PAYLOAD_MAX = 0x22;
    inline constexpr int MATRIX_ACTS = 4;
    inline constexpr int MATRIX_INTENSITY = 2;
    inline constexpr int PLUTCHIK_DIMENSIONS = 8;
    inline constexpr auto SYNAPSE_RESISTANCE_SHIFT = topology::AXIS_COUNT + topology::DRAWER_COUNT;
    inline constexpr int EMOTION_MIN = 0;
    inline constexpr auto EMOTION_MAX = topology::VIKALPA_TENSION_BOUNDARY;
    inline constexpr auto SWARM_SCAVENGE_DIRS = topology::AXIS_COUNT - physiology::INSTINCT_COUNT;
    inline constexpr int METABOLISM_FEED_RATE = 2;
    inline constexpr int METABOLISM_STARVE_RATE = 1;
    inline constexpr auto AGING_PARABOLA_SHIFT = 2 * topology::DRAWER_COUNT;
    inline constexpr auto DENSITY_STRESS_SHIFT = topology::INVARIANT_PILLARS;
    inline constexpr int DENSITY_PANIC_SHIFT = 1;
    inline constexpr int DENSITY_CRUSH_SHIFT = 3;
    inline constexpr auto NECRO_SHIFT_BASE = topology::DRAWER_COUNT - 1;
    inline constexpr auto RESERVE_PARABOLA_SHIFT = 2 * topology::DRAWER_COUNT;
    inline constexpr int HYPERTENSION_SHIFT = 4;
    inline constexpr auto BOOT_GRID_DIM = topology::INVARIANT_PILLARS * 2 + 2;
    inline constexpr auto BOOT_STEP_SHIFT = topology::INVARIANT_PILLARS + 1;
    inline constexpr auto BOOT_OFFSET_DISPERSION = topology::PILLAR_OFFSET * 6 + 10;
    inline constexpr auto BOOT_RESERVE = topology::VOID_FILLED;
    inline constexpr int BOOT_RADIUS_INIT = 3;
    inline constexpr int OJAS_FORCE_SHIFT = 4;
    inline constexpr int PHERO_FORCE_SHIFT = 4;
    inline constexpr int OJAS_SCENT_SHIFT = 4;
    inline constexpr int CELL_RADIUS_DEFAULT = 1;
    inline constexpr int CELL_RADIUS_MAX = 255;
    inline constexpr int SIZE_DRAG_SHIFT = 1;
    inline constexpr int SIZE_METABOLIC_SHIFT = 2;
    inline constexpr int CLAUSTROPHOBIA_SHIFT = 1;
    inline constexpr auto PANIC_FLIGHT_SHIFT = topology::DRAWER_COUNT - 1;
    inline constexpr int KINETIC_FRICTION_SHIFT = 3;
    inline constexpr int KINETIC_METABOLIC_SHIFT = 3;
    inline constexpr int CRASH_DAMAGE_SHIFT = 4;
    inline constexpr int NATURAL_HEALING_BASE_SHIFT = 5;
    inline constexpr int SELF_MUTILATION_BASE_SHIFT = 7;
    inline constexpr auto TENSION_AGING_SHIFT = topology::DRAWER_COUNT - 1;
    inline constexpr auto OJAS_YOUTH_SHIFT = topology::INVARIANT_PILLARS;
    inline constexpr auto RESERVE_ATROPHY_SHIFT = topology::DRAWER_COUNT - 1;
    inline constexpr int SCAR_CRIPPLE_SHIFT = 3;
    inline constexpr int VELOCITY_WIND_SHIFT = 4;
    inline constexpr int SENILITY_DRAG_SHIFT = 4;
    inline constexpr int OLD_AGE_SCENT_SHIFT = 3;
    inline constexpr int ACID_BURN_SHIFT = 4;
    inline constexpr int CAPILLARY_PERMEABILITY_SHIFT = 3;
    inline constexpr int GEN_DWARFISM_SHIFT = 6;
    inline constexpr int GEN_FEED_PENALTY_SHIFT = 7;
    inline constexpr int GEN_DENSITY_SHIFT = 7;
    inline constexpr int PHERO_RESONANCE_SHIFT = 7;
    inline constexpr int OJAS_CALM_SHIFT = 1;
    inline constexpr int TENSION_METABOLIC_SHIFT = 4;
    inline constexpr int TRAUMA_METABOLIC_SHIFT = 6;
    inline constexpr int STARVATION_AGONY_SHIFT = 6;
    inline constexpr int WATER_CATALYST_SHIFT = 2;
    inline constexpr int WATER_DETOX_SHIFT = 3;
    inline constexpr int WATER_DETOX_THRESHOLD = 48;
    inline constexpr int NECRO_DECAY_SHIFT = 4;
}
namespace hydrology {
    inline constexpr int SOLAR_EVAP_BASE = 4;
    inline constexpr int SHADE_SHIFT = 3;
    inline constexpr int CLOUD_RAIN_THRESHOLD = 50000;
    inline constexpr int RAIN_SHIFT = 3;
    inline constexpr int RAIN_SPREAD_SHIFT = 5;
    inline constexpr int TREE_G_THRESHOLD = 150;
    inline constexpr int TREE_WATER_MIN = 50;
    inline constexpr int TREE_DECOMP_SHIFT = 2;
    inline constexpr int TREE_WATER_DRINK = 3;
    inline constexpr int TREE_ROOT_SHIFT = 4;
    inline constexpr int OCEAN_WATER_LEVEL = 255;
}
namespace bardo {
    inline constexpr int CAKKHU_W = 416;
    inline constexpr int CAKKHU_H = 416;
    inline constexpr int CAKKHU_CH = 3;
    inline constexpr int HUD_W = 416;
    inline constexpr int HUD_H = 416;
    inline constexpr int CAKKHU_STRUCT_SIZE = 8;
    inline constexpr int HUD_PANEL_WIDTH = 300;
    inline constexpr int CAKKHU_OJAS_GAIN = 5;
    inline constexpr int CAKKHU_NOISE_FLOOR = 3;
    inline constexpr int HABITUATION_SHIFT = 3;
    inline constexpr int SROTRA_CHUNK_SIZE = 512;
    inline constexpr int SROTRA_BASELINE_RMS = 1500;
    inline constexpr int SROTRA_SENSITIVITY = 12;
    inline constexpr int MEL_N_FILTERS = 40;
    inline constexpr auto ACOUSTIC_RESISTANCE_SHIFT = topology::DRAWER_COUNT >> 1;
    inline constexpr auto ANT_RENDER_THRESHOLD = physiology::RESONANCE_MAX + 1;
    inline constexpr int CROWDING_PENALTY_ALPHA = 2;
    inline constexpr int BRIGHTNESS_ATTENUATION_SHIFT = 2;
    inline constexpr int SROTRA_MEL_SHIFT = 20;
    inline constexpr int VACA_SUBDIVISION_STEPS = 16;
    inline constexpr int MEMBRANE_R_OJAS = 0;
    inline constexpr int MEMBRANE_G_HURT = 1;
    inline constexpr int MEMBRANE_B_PHERO = 2;
    inline constexpr int MEMBRANE_A_TRAIL = 3;
}
namespace sync {
    inline constexpr int IDLE = 0;
    inline constexpr int CAM_READY = 1;
    inline constexpr int MIC_READY = 2;
    inline constexpr int HUD_READY = 16;
    inline constexpr int VACA_READY = 32;
    inline constexpr int KEY_READY = 64;
}
namespace system {
    inline constexpr auto EEPROM_FLAGS = 0002 | 0100;
    inline constexpr auto EEPROM_MODE = 0644;
    inline constexpr int EEPROM_PATH_MAX_LEN = 64;
    inline constexpr int STREAM_BUFFER_SIZE_MAX = 64;
    inline constexpr auto LATENCY_LIMIT_CYCLES = 2000000000000ULL;
    inline constexpr int SYS_STDERR = 2;
    inline constexpr int LATENCY_DEATH_MSG_LEN = 22;
    inline constexpr int RDTSC_SHIFT_32 = 32;
    inline constexpr int Q16_SHIFT = 16;
    inline constexpr int Q8_SHIFT = 8;
    inline constexpr int F_GETFL = 3;
    inline constexpr int F_SETFL = 4;
    inline constexpr int PROTOCOL_VERSION = 3;
    inline constexpr int NONBLOCK_FLAG = 2048;
    inline constexpr int WNOHANG = 1;
}
namespace debug {
    inline constexpr int DEBUG_TICK_LIMIT = 0;
    inline constexpr int BEACON_LEN_B1 = 15;
    inline constexpr int BEACON_LEN_B2 = 15;
    inline constexpr int BEACON_LEN_B3 = 15;
    inline constexpr int BEACON_LEN_B4 = 10;
    inline constexpr int BEACON_LEN_B5 = 11;
    inline constexpr int BEACON_LEN_B6 = 10;
    inline constexpr int BEACON_LEN_B7 = 11;
    inline constexpr int BEACON_LEN_B8 = 9;
    inline constexpr int BEACON_LEN_B5A = 11;
    inline constexpr int BEACON_LEN_B5B = 11;
    inline constexpr int BEACON_LEN_B5C = 11;
    inline constexpr int BEACON_LEN_B5D = 11;
    inline constexpr int BEACON_LEN_B5E = 11;
    inline constexpr int BEACON_LEN_B9 = 14;
    inline constexpr int BEACON_LEN_B10 = 10;
    inline constexpr int B9_OFF_HAS = 7;
    inline constexpr int B9_OFF_INT = 12;
}
namespace grazing {
    inline constexpr int GRAZING_INC = 1;
    inline constexpr int GRAZING_REGEN_RATE = 3;
    inline constexpr int GRAZING_MAX = 255;
    inline constexpr int TOXIC_THRESHOLD = 100;
    inline constexpr int TOXIC_SHIFT = 2;
    inline constexpr int TOXIC_MAX_DOMAIN = 215;
    inline constexpr int MEADOW_PATCH_COUNT = 40;
    inline constexpr int MEADOW_PATCH_SIZE = 8;
    inline constexpr int MEADOW_OJAS_MIN = 30;
    inline constexpr int MEADOW_OJAS_MAX = 100;
}
} // namespace matrix

namespace config {
    // [A17-V2] Topology nay do Page Arena probe runtime. Không còn trần compile-time.
} // namespace config
} // namespace zen

#endif // SOULBOUND_ZEN_MANDALA_HPP
