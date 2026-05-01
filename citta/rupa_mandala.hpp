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
}
namespace opcode {
    inline constexpr int KRIYA_INGEST = 170;
    inline constexpr int PHEROMONE_HEARTBEAT = 161;
    inline constexpr int PHEROMONE_WARNING = 162;
    inline constexpr int PHEROMONE_REBOUND = 163;
    inline constexpr int SYSTEM_ACK = 172;
    inline constexpr int WARN_BUFFER_FULL = 253;
    inline constexpr int WARN_ORPHAN_HANDLER = 254;
}
namespace topology {
    inline constexpr int PHEROMONE_SIZE = 32;
    inline constexpr int EEPROM_CELL_SIZE = 40;
    inline constexpr int INVARIANT_PILLARS = 4;
    inline constexpr int PILLAR_OFFSET = 25;
    inline constexpr int CHECKSUM_OFFSET = 31;
    inline constexpr int AXIS_COUNT = 7;
    inline constexpr int DRAWER_COUNT = 6;
    inline constexpr int PACKET_OFFSET_AXIS = 2;
}
namespace physiology {
    inline constexpr int RESONANCE_MAX = 127;
    inline constexpr int TRAUMA_MIN = -127;
    inline constexpr int TENSION_MAX = 255;
    inline constexpr int MANAS_DECAY_SHIFT = topology::DRAWER_COUNT;
    inline constexpr int ZENO_SCAR_FLOOR = (1 << MANAS_DECAY_SHIFT) - 1;
    inline constexpr int BASE_TENSION_QUANTA = 200 >> 2;
    inline constexpr int TENSION_INC_VEDANA = BASE_TENSION_QUANTA >> 2;
    inline constexpr int TENSION_INC_MANAS = BASE_TENSION_QUANTA >> 3;
    inline constexpr int TENSION_INC_KAYA = BASE_TENSION_QUANTA >> 1;
    inline constexpr int TENSION_INC_DNA = BASE_TENSION_QUANTA >> 3;
    inline constexpr int PUNISH_MANAS = BASE_TENSION_QUANTA >> 3;
    inline constexpr int AXIS_THRESHOLD_HI = BASE_TENSION_QUANTA;
    inline constexpr int AXIS_THRESHOLD_LO = -AXIS_THRESHOLD_HI;
    inline constexpr int RESONANCE_PEAK_THRESHOLD = RESONANCE_MAX * 3 / 4;
    inline constexpr int VITAL_SAP_MIN = TRAUMA_MIN * 3 / 4;
    inline constexpr int TRAUMA_DELTA = RESONANCE_MAX >> 1;
    inline constexpr int TENSION_VOW_120 = RESONANCE_MAX - TRAUMA_DELTA;
    inline constexpr int TENSION_THRESHOLD_576 = TENSION_MAX * topology::DRAWER_COUNT;
    inline constexpr int GRAVITY_SHIFT = 4;
    inline constexpr int DRAWER_THRESHOLD_30 = RESONANCE_MAX / topology::INVARIANT_PILLARS;
    inline constexpr int SHUNYATA_VOID_200 = TENSION_MAX - BASE_TENSION_QUANTA;
    inline constexpr int SHUNYATA_VOID_INC = BASE_TENSION_QUANTA >> 2;
    inline constexpr int DEATH_APOPTOSIS_MAX = 254;
    inline constexpr int INSTINCT_COUNT = 3;
    inline constexpr int BOOT_GRACE_TICKS = 10 >> 1;
}
namespace bardo {
    inline constexpr int CAKKHU_W = 416;
    inline constexpr int CAKKHU_H = 416;
    inline constexpr int CAKKHU_CH = 3;
    inline constexpr int HUD_W = 800;
    inline constexpr int HUD_H = 600;
    inline constexpr int CAKKHU_STRUCT_SIZE = 8;
    inline constexpr int HUD_PANEL_WIDTH = 300;
    inline constexpr int CAKKHU_OJAS_GAIN = 5;
    inline constexpr int CAKKHU_NOISE_FLOOR = 3;
    inline constexpr int HABITUATION_SHIFT = 3;
    inline constexpr int SROTRA_CHUNK_SIZE = 512;
    inline constexpr int SROTRA_BASELINE_RMS = 1500;
    inline constexpr int SROTRA_SENSITIVITY = 12;
    inline constexpr int MEL_N_FILTERS = 40;
    inline constexpr int VACA_TENSION_THRESHOLD = physiology::RESONANCE_PEAK_THRESHOLD;
    inline constexpr int ANT_RENDER_THRESHOLD = physiology::RESONANCE_MAX + 1;
    inline constexpr int CROWDING_PENALTY_ALPHA = 2;
    inline constexpr int PHEROMONE_EMISSION_RATE = 255.0;
    inline constexpr int PHEROMONE_BLUR_KERNEL = 31;
    inline constexpr int BRIGHTNESS_ATTENUATION_SHIFT = 2;
    inline constexpr int SROTRA_MEL_SHIFT = 20;
    inline constexpr int VACA_SUBDIVISION_STEPS = 16;
}
namespace sync {
    inline constexpr int IDLE = 0;
    inline constexpr int CAM_READY = 1;
    inline constexpr int MIC_READY = 2;
    inline constexpr int HUD_READY = 16;
    inline constexpr int VACA_READY = 32;
    inline constexpr int KEY_READY = 64;
}
} // namespace matrix

namespace config {
    // [A17-V2] Topology nay do Page Arena probe runtime. Không còn trần compile-time.
} // namespace config
} // namespace zen

#endif // SOULBOUND_ZEN_MANDALA_HPP
