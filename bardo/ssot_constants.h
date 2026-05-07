// ssot_constants.h — Nguồn Sự Thật Duy Nhất cho toàn bộ hệ thống
// AUTO-GENERATED bởi mandala_weaver.py từ samsara_matrix.json
// CẤM sửa tay. CẤM typedef. CẤM struct. Chỉ #define.
#pragma once

#ifndef SSOT_CONSTANTS_H
#define SSOT_CONSTANTS_H

// ===== DOMAIN (samsara_matrix.json:DOMAIN) =====
#define DOMAIN_NUCLEUS                1
#define DOMAIN_ALAYA                  2
#define DOMAIN_VIJNANA                3
#define DOMAIN_GHRANA                 4
#define DOMAIN_CAKSU                  5
#define DOMAIN_SROTRA                 6
#define DOMAIN_KAYA                   7
#define DOMAIN_PHYSIOLOGY             8
#define DOMAIN_VEDANA                 8
#define DOMAIN_SENSE_PATTERN          9
#define DOMAIN_MANAS                  9
#define DOMAIN_VIKALPA                10
#define DOMAIN_PHEROMONE              160
#define DOMAIN_JIVITA                 1

// ===== OPCODE (samsara_matrix.json:OPCODE) =====
#define OPCODE_KRIYA_INGEST           170
#define OPCODE_PHEROMONE_HEARTBEAT    161
#define OPCODE_PHEROMONE_WARNING      162
#define OPCODE_PHEROMONE_REBOUND      163
#define OPCODE_SYSTEM_ACK             172
#define OPCODE_WARN_BUFFER_FULL       253
#define OPCODE_WARN_ORPHAN_HANDLER    254
#define OPCODE_PL_CATEGORY            0
#define OPCODE_PL_SUB_TYPE            1
#define OPCODE_PL_INTENSITY           2
#define OPCODE_PL_SOURCE              3
#define OPCODE_PL_DURATION            4

// ===== TOPOLOGY (samsara_matrix.json:TOPOLOGY) =====
#define TELEMETRY_SHM_SIZE            32
#define PHEROMONE_SIZE                32
#define EEPROM_CELL_SIZE              40
#define INVARIANT_PILLARS             4
#define PILLAR_OFFSET                 25
#define CHECKSUM_OFFSET               31
#define AXIS_COUNT                    7
#define DRAWER_COUNT                  6
#define PACKET_OFFSET_AXIS            2
#define PACKET_OFFSET_WEIGHT          3
#define PACKET_OFFSET_MANAS_ECHO      3
#define PACKET_OFFSET_VOID_ECHO       4
#define CAKSU_DRAWER_ID               0
#define SROTRA_DRAWER_ID              1
#define GHRANA_DRAWER_ID              2
#define JIHVA_DRAWER_ID               3
#define KAYA_DRAWER_ID                4
#define MANAS_DRAWER_ID               5
#define AXIS_ID_0                     0
#define AXIS_ID_1                     1
#define AXIS_ID_2                     2
#define AXIS_ID_3                     3
#define AXIS_ID_4                     4
#define AXIS_ID_5                     5
#define AXIS_ID_6                     6
#define VOID_OFFSET_TENSION           0
#define VOID_OFFSET_GEN               4
#define VOID_OFFSET_EMO_WEIGHT        5
#define VOID_OFFSET_BIRTH_TIMER       6
#define VOID_OFFSET_SEGMENTS          7
#define VOID_OFFSET_SIZE              8
#define VOID_OFFSET_SCAR              1
#define VOID_OFFSET_SHADOW_D0         2
#define VOID_OFFSET_EPIGENETIC        3
#define VOID_OFFSET_MEMBRANE          9
#define VOID_EMPTY                    0
#define PISTON_FACTOR                 3
#define DORMANT_SLOT_GATE_LOOP        1
#define DORMANT_SLOT_SOCIAL           2
#define DORMANT_SLOT_GRAVITY          3
#define DORMANT_SLOT_DETERM           4
#define VIKALPA_SHAPE_COUNT           4
#define VIKALPA_DIMS_OFFSET           8
#define VIKALPA_TENSION_OFFSET        9
#define VIKALPA_LABEL_OFFSET          10
#define VIKALPA_SHAPE_STRIDE          2
#define VIKALPA_BITSHIFT_8            8
#define VIKALPA_TENSION_BOUNDARY      100
#define VIKALPA_MASK_BYTE             255
#define SCREAM_BUFFER_MAX_SIZE        128
#define SCREAM_PACKET_SIZE            4
#define SCREAM_OFFSET_ENERGY          3
#define MAX_ROUTES                    16
#define NUANCE_NEUTRAL                0
#define NUANCE_HIGH_AX0               1
#define NUANCE_LOW_AX0                2
#define NUANCE_CAKSU_DOM              3
#define NUANCE_SROTRA_DOM             4
#define CELL_ALIGNMENT_SIZE           32

// ===== PHYSIOLOGY (samsara_matrix.json:PHYSIOLOGY) =====
#define SIZE_GROWTH_SHIFT             7
#define SIZE_ATROPHY_SHIFT            6
#define SIZE_MAINTENANCE_SHIFT        5
#define SIZE_GROWTH_COST_SHIFT        1
#define TOXIC_MEMBRANE_SHIFT          2
#define HEAT_MEMBRANE_SHIFT           3
#define HEAT_AGITATION_SHIFT          3
#define Q10_SHIFT                     6
#define SPORE_SHIFT                   4
#define WATER_REPAIR_SHIFT            3
#define HIBERNATE_INTERVAL            60000
#define RESONANCE_MAX                 127
#define TRAUMA_MIN                    -127
#define TENSION_MAX                   255
#define GRAVITY_SHIFT                 4  // Convention: >> 4 = ÷16
#define DEATH_APOPTOSIS_MAX           255  // 254 = TENSION_MAX - 1
#define SCENT_PHASE_MASK              224
#define SCENT_INTEN_MASK              31
#define SCENT_PHASE_NECRO_MASK        128
#define SCENT_PHASE_PANIC_MASK        96
#define SCENT_PHASE_GENESIS_MASK      32
#define SCENT_SCALED_SHIFT            3
#define SCENT_THRUST_MAX              255
#define T6_PENALTY                    1000
#define HALF_RESERVE                  128
#define COST_DERIV_SHIFT              7
#define INSTINCT_COUNT                3  // Convention Gốc C: 3 trục bản năng (0,5,6)
#define TROPHALLAXIS_SHIFT            3
#define VENOUS_TRAIL_SHIFT            3
#define FEED_COMPRESS_SHIFT           1
#define VENOUS_TRAIL_COST_SHIFT       4
#define EMOTION_DELTA_COUNT           35
#define MANAS_STATES_COUNT            4
#define MATRIX_ACTS                   4
#define MATRIX_INTENSITY              2
#define PLUTCHIK_DIMENSIONS           8
#define EMOTION_MIN                   0
#define METABOLISM_FEED_RATE          2
#define METABOLISM_STARVE_RATE        1
#define DENSITY_PANIC_SHIFT           1
#define DENSITY_CRUSH_SHIFT           3
#define HYPERTENSION_SHIFT            4
#define BOOT_RADIUS_INIT              3
#define OJAS_FORCE_SHIFT              4
#define PHERO_FORCE_SHIFT             4
#define OJAS_SCENT_SHIFT              4
#define CELL_RADIUS_DEFAULT           1
#define CELL_RADIUS_MAX               128
#define SIZE_DRAG_SHIFT               1
#define SIZE_METABOLIC_SHIFT          2
#define CLAUSTROPHOBIA_SHIFT          1
#define KINETIC_FRICTION_SHIFT        3
#define KINETIC_METABOLIC_SHIFT       3
#define CRASH_DAMAGE_SHIFT            4
#define NATURAL_HEALING_BASE_SHIFT    7
#define SELF_MUTILATION_BASE_SHIFT    7
#define SCAR_CRIPPLE_SHIFT            3
#define VELOCITY_WIND_SHIFT           4
#define SENILITY_DRAG_SHIFT           4
#define OLD_AGE_SCENT_SHIFT           3
#define ACID_BURN_SHIFT               4
#define CAPILLARY_PERMEABILITY_SHIFT  3
#define GEN_DWARFISM_SHIFT            6
#define GEN_FEED_PENALTY_SHIFT        7
#define GEN_DENSITY_SHIFT             7
#define PHERO_RESONANCE_SHIFT         7
#define OJAS_CALM_SHIFT               4
#define TENSION_METABOLIC_SHIFT       4
#define TRAUMA_METABOLIC_SHIFT        6
#define STARVATION_AGONY_SHIFT        4
#define WATER_CATALYST_SHIFT          2
#define WATER_DETOX_SHIFT             3
#define WATER_DETOX_THRESHOLD         48
#define NECRO_DECAY_SHIFT             4
#define CHIRALITY_PEAK                4
#define WING_SPEED_SHIFT              2
#define MAX_TRAUMA_AMPLIFICATION_SHIFT 3
#define PEAK_LIFE_WAVE                4
#define SROTA_NOISE_FLOOR             32
#define EPIGENETIC_INHERITANCE_SHIFT  4
#define TENSION_DAMPENING_FACTOR      8
#define WING_KINEMATIC_FACTOR         22
#define CATARACT_SHADOW_SHIFT         2
#define MACROPHAGE_EAT_SHIFT          1
#define PATHOGEN_INCUBATION_SHIFT     3
#define SCOTOMA_BLINDNESS_THRESHOLD   12
#define HEAT_DECAY                    1
#define ACOUSTIC_DAMP                 2
#define MORPH_DECAY                   5
#define RADIO_DECAY                   1
#define LAPLACIAN_R_SHIFT             3
#define LAPLACIAN_W_SHIFT             4

// ===== HYDROLOGY (samsara_matrix.json:HYDROLOGY) =====
#define SOLAR_EVAP_BASE               4
#define SHADE_SHIFT                   3
#define CLOUD_RAIN_THRESHOLD          1000000
#define CLOUD_CAP                     2000000
#define SHADOW_DECAY                  32
#define OCEAN_PIVOT                   120
#define RAIN_SHIFT                    3
#define RAIN_SPREAD_SHIFT             5
#define TREE_G_THRESHOLD              150
#define TREE_WATER_MIN                50
#define TREE_DECOMP_SHIFT             2
#define TREE_WATER_DRINK              3
#define TREE_ROOT_SHIFT               4
#define OCEAN_WATER_LEVEL             255

// ===== BARDO (samsara_matrix.json:BARDO) =====
#define CAKKHU_W                      416
#define CAKKHU_H                      416
#define CAKKHU_CH                     3
#define HUD_W                         416
#define HUD_H                         416
#define CAKKHU_STRUCT_SIZE            8
#define HUD_PANEL_WIDTH               300
#define CAKKHU_OJAS_GAIN              5
#define CAKKHU_NOISE_FLOOR            3
#define HABITUATION_SHIFT             3
#define SROTRA_CHUNK_SIZE             512
#define SROTRA_BASELINE_RMS           1500
#define SROTRA_SENSITIVITY            12
#define MEL_N_FILTERS                 40
#define CROWDING_PENALTY_ALPHA        2  // Gốc C (probe): hệ số đàn áp mật độ kiến
#define BRIGHTNESS_ATTENUATION_SHIFT  2
#define SROTRA_MEL_SHIFT              20
#define VACA_SUBDIVISION_STEPS        16
#define MEMBRANE_R_OJAS               0
#define MEMBRANE_G_HURT               1
#define MEMBRANE_B_PHERO              2
#define MEMBRANE_A_TRAIL              3

// ===== SYNC (samsara_matrix.json:SYNC) =====
#define SYNC_IDLE                     0
#define SYNC_CAM_READY                1
#define SYNC_MIC_READY                2
#define SYNC_HUD_READY                16
#define SYNC_VACA_READY               32
#define SYNC_KEY_READY                64

// ===== SYSTEM (samsara_matrix.json:SYSTEM) =====
#define EEPROM_PATH_MAX_LEN           64
#define STREAM_BUFFER_SIZE_MAX        64
#define SYS_STDERR                    2
#define LATENCY_DEATH_MSG_LEN         22
#define RDTSC_SHIFT_32                32
#define Q16_SHIFT                     16
#define Q8_SHIFT                      8
#define F_GETFL                       3
#define F_SETFL                       4
#define PROTOCOL_VERSION              3
#define NONBLOCK_FLAG                 2048
#define WNOHANG                       1

// ===== DEBUG (samsara_matrix.json:DEBUG) =====
#define DEBUG_TICK_LIMIT              0
#define BEACON_LEN_B1                 15
#define BEACON_LEN_B2                 15
#define BEACON_LEN_B3                 15
#define BEACON_LEN_B4                 10
#define BEACON_LEN_B5                 11
#define BEACON_LEN_B6                 10
#define BEACON_LEN_B7                 11
#define BEACON_LEN_B8                 9
#define BEACON_LEN_B5A                11
#define BEACON_LEN_B5B                11
#define BEACON_LEN_B5C                11
#define BEACON_LEN_B5D                11
#define BEACON_LEN_B5E                11
#define BEACON_LEN_B9                 14
#define BEACON_LEN_B10                10
#define B9_OFF_HAS                    7
#define B9_OFF_INT                    12

// ===== GRAZING (samsara_matrix.json:GRAZING) =====
#define GRAZING_INC                   1
#define GRAZING_REGEN_RATE            3
#define GRAZING_MAX                   255
#define TOXIC_THRESHOLD               100
#define TOXIC_SHIFT                   2
#define TOXIC_MAX_DOMAIN              215
#define MEADOW_PATCH_COUNT            40
#define MEADOW_PATCH_SIZE             8
#define MEADOW_OJAS_MIN               30
#define MEADOW_OJAS_MAX               100


// ===== MATH (vật lý bất biến — Gốc A) =====
#define KARMA_Q16_ONE              65536
#define KARMA_Q16_HALF             32768
#define KARMA_PI                   205887
#define KARMA_TWO_PI               411775

// ===== BARDO THRESHOLD (derived from PHYSIOLOGY) =====
#define VACA_TENSION_THRESHOLD     95   // RESONANCE_MAX * 3 / 4
#define ANT_RENDER_THRESHOLD       128  // RESONANCE_MAX + 1
#define CLOUD_RATE_LIMIT           (SOLAR_EVAP_BASE * CAKKHU_W)


// ===== SROTRA FFT (Whisper=400 samples, FFT buffer=512 padded) =====
#define SROTA_N_FFT                400
#define SROTA_SAMPLE_RATE          16000
#define SROTA_HOP_LENGTH           160

// ===== MOTOR & VACA =====
#define MAX_MOTORS                 4
#define PROTOCOL_SPEED             80
#define VACA_CTRL_MAX              16
#define VACA_PCM_MAX               128

// ===== RUNNER =====
#define DEPTH_MAX                  7
#define N_SAMPLE                   10000
#define BUDGET_NS_TOTAL            33000000ULL

// ===== PHEROMONE PROTOCOL =====
#define PACKET_OFFSET_DRAWER       (PACKET_OFFSET_AXIS + AXIS_COUNT)
#define DOMAIN_PHEROMONE           160
#define OPCODE_PHEROMONE_HEARTBEAT 161

#endif // SSOT_CONSTANTS_H
