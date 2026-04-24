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
    inline constexpr int INVARIANT_PILLARS = 4;
    inline constexpr int PILLAR_OFFSET = 25;
    inline constexpr int CHECKSUM_OFFSET = 31;
    inline constexpr int AXIS_COUNT = 10;
    inline constexpr int DRAWER_COUNT = 6;
    inline constexpr int PACKET_OFFSET_AXIS = 2;
}
namespace physiology {
    inline constexpr int RESONANCE_MAX = 127;
    inline constexpr int TRAUMA_MIN = -127;
    inline constexpr int TENSION_MAX = 255;
    inline constexpr int TENSION_INC_VEDANA = 10;
    inline constexpr int TENSION_INC_MANAS = 5;
    inline constexpr int TENSION_INC_KAYA = 25;
    inline constexpr int TENSION_INC_DNA = 5;
    inline constexpr int PUNISH_MANAS = 5;
    inline constexpr int AXIS_THRESHOLD_HI = 50;
    inline constexpr int AXIS_THRESHOLD_LO = -50;
    inline constexpr int RESONANCE_PEAK_THRESHOLD = 100;
    inline constexpr int VITAL_SAP_MIN = -100;
    inline constexpr int TRAUMA_DELTA = 64;
    inline constexpr int TENSION_VOW_120 = 120;
    inline constexpr int TENSION_THRESHOLD_576 = 576;
    inline constexpr int GRAVITY_SHIFT = 4;
    inline constexpr int DRAWER_THRESHOLD_30 = 30;
    inline constexpr int SHUNYATA_VOID_200 = 200;
    inline constexpr int SHUNYATA_VOID_INC = 10;
    inline constexpr int DEATH_APOPTOSIS_MAX = 254;
}
} // namespace matrix

namespace config {
    // [A17-V2] Topology nay do Page Arena probe runtime. Không còn trần compile-time.
} // namespace config
} // namespace zen

#endif // SOULBOUND_ZEN_MANDALA_HPP
