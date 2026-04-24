// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "zen_mandala.hpp"

namespace zen::config {
    using Byte = unsigned char;
    // ── MANDALA TOPOLOGY (SỰ NHÂN BẢN MẠN ĐÀ LA) ──
    // [A17-V2] Topology nay do RAM vật lý quyết định thông qua active_cell_count.
    inline constexpr int ZEN_GRID_WIDTH = 10;

    // ── FILESYSTEM BINDINGS (TRỤC I/O) ──
    inline constexpr unsigned long EEPROM_KARMA_SIZE = 32;
    inline constexpr int EEPROM_FLAGS = 0002 | 0100; // O_RDWR | O_CREAT
    inline constexpr int EEPROM_MODE = 0644;
    inline constexpr int EEPROM_PATH_MAX_LEN = 64;
    inline constexpr unsigned long STREAM_BUFFER_SIZE_MAX = 64;
    inline constexpr int CHECKSUM_OFFSET = zen::matrix::topology::CHECKSUM_OFFSET;

    // ── PROTOCOL OPCODES (Mã Giao Tiếp) ──
    namespace opcode {
        inline constexpr int SYSTEM_RESET_APOPTOSIS = 0x13;
        inline constexpr int CHAT_UPDATE   = 0x21;
        inline constexpr int CHAT_RESONATE = 0x22;
        inline constexpr int CHAT_DEFEND   = 0x23;
        inline constexpr int CHAT_APOPTOSIS= 0x24;
        inline constexpr int CHAT_CONTEXT  = 0x25;
        inline constexpr int SENSES        = 0x81;
        inline constexpr int MANAS_FIREWALL= 0x89;
        inline constexpr int KRIYA_INGEST  = 170; // 0xAA

        inline constexpr Byte GATEWAY_EMIT         = zen::matrix::domain::PHEROMONE;
        inline constexpr Byte TELEMETRY_TENSION    = zen::matrix::opcode::PHEROMONE_HEARTBEAT;
        inline constexpr Byte TELEMETRY_AXIOM      = zen::matrix::opcode::PHEROMONE_WARNING;
        inline constexpr Byte TELEMETRY_REBOUND    = zen::matrix::opcode::PHEROMONE_REBOUND;
        inline constexpr Byte PACKET_OFFSET_WEIGHT     = 3;
        inline constexpr Byte PACKET_OFFSET_MANAS_ECHO = 3;
        
        inline constexpr Byte VIKALPA_SHAPE_COUNT = 4;
        inline constexpr Byte VIKALPA_DIMS_OFFSET = 8;
        inline constexpr Byte VIKALPA_TENSION_OFFSET = 9;
        inline constexpr Byte VIKALPA_LABEL_OFFSET = 10;
        inline constexpr Byte VIKALPA_SHAPE_STRIDE = 2;
        inline constexpr Byte VIKALPA_BITSHIFT_8 = 8;
        inline constexpr Byte VIKALPA_TENSION_BOUNDARY = 100;
        inline constexpr Byte VIKALPA_MASK_BYTE = 255;
        inline constexpr Byte PACKET_OFFSET_VOID_ECHO  = 4;
        inline constexpr Byte PACKET_OFFSET_AXIS   = zen::matrix::topology::PACKET_OFFSET_AXIS;
        inline constexpr Byte PACKET_OFFSET_DRAWER = PACKET_OFFSET_AXIS + zen::matrix::topology::AXIS_COUNT;
        inline constexpr Byte PACKET_OFFSET_NUANCE = PACKET_OFFSET_DRAWER + zen::matrix::topology::DRAWER_COUNT;
        inline constexpr int F_GETFL = 3;
        inline constexpr int F_SETFL = 4;
    }

    // ── PHYSIOLOGY MATH (A∞: không có số cô lập — tất cả đến từ SAMSARA_MATRIX.json) ──
    namespace math {
        // Biên cảm xúc (Khước từ chữ Emotion, dùng Resonance/Trạm chân lý)
        inline constexpr int EMOTION_MAX            = zen::matrix::physiology::RESONANCE_MAX;
        inline constexpr int EMOTION_MIN            = zen::matrix::physiology::TRAUMA_MIN;
        inline constexpr int TENSION_MAX            = zen::matrix::physiology::TENSION_MAX;
        // Lực Căng Lục Căn (Cạnh dương ↔ âm theo A∞)
        inline constexpr int TENSION_INC_VEDANA     = zen::matrix::physiology::TENSION_INC_VEDANA;
        inline constexpr int TENSION_INC_MANAS      = zen::matrix::physiology::TENSION_INC_MANAS;
        inline constexpr int TENSION_INC_KAYA       = zen::matrix::physiology::TENSION_INC_KAYA;
        inline constexpr int TENSION_INC_DNA        = zen::matrix::physiology::TENSION_INC_DNA;
        inline constexpr int PUNISH_MANAS           = zen::matrix::physiology::PUNISH_MANAS;
        // Ngưỡng Trạng Thái
        inline constexpr int AXIS_THRESHOLD_HI      = zen::matrix::physiology::AXIS_THRESHOLD_HI;
        inline constexpr int AXIS_THRESHOLD_LO      = zen::matrix::physiology::AXIS_THRESHOLD_LO;
        inline constexpr int EMOTION_PEAK_THRESHOLD = zen::matrix::physiology::RESONANCE_PEAK_THRESHOLD;
        inline constexpr int VITAL_SAP_MIN          = zen::matrix::physiology::VITAL_SAP_MIN;
        // Chấn Thương & Tánh Không
        inline constexpr int   TRAUMA_DELTA         = zen::matrix::physiology::TRAUMA_DELTA;
        inline constexpr Byte  TENSION_VOW_120      = zen::matrix::physiology::TENSION_VOW_120;
        inline constexpr short TENSION_THRESHOLD_576= zen::matrix::physiology::TENSION_THRESHOLD_576;
        inline constexpr short GRAVITY_SHIFT        = zen::matrix::physiology::GRAVITY_SHIFT;
        inline constexpr unsigned short DRAWER_THRESHOLD_30 = zen::matrix::physiology::DRAWER_THRESHOLD_30;
        inline constexpr Byte  SHUNYATA_VOID_200    = zen::matrix::physiology::SHUNYATA_VOID_200;
        inline constexpr Byte  SHUNYATA_VOID_INC    = zen::matrix::physiology::SHUNYATA_VOID_INC;
        inline constexpr int   DEATH_APOPTOSIS_MAX  = zen::matrix::physiology::DEATH_APOPTOSIS_MAX;
        // Tọa độ Cấu Trúc
        inline constexpr unsigned AXIS_COUNT        = zen::matrix::topology::AXIS_COUNT;
        inline constexpr int DRAWER_COUNT           = zen::matrix::topology::DRAWER_COUNT;
        inline constexpr unsigned INVARIANT_PILLARS = zen::matrix::topology::INVARIANT_PILLARS;
        inline constexpr unsigned MAX_ROUTES        = 16;
        inline constexpr unsigned DNA_VOID_SIZE     = 16 - INVARIANT_PILLARS; // Luật Bảo Toàn Samsara: VOID + PILLARS == 16
        // [A17-V2] Structural constants removed.
        // Nuance
        inline constexpr unsigned PLUTCHIK_DIMENSIONS = 8;
        inline constexpr unsigned MATRIX_ACTS         = 4;
        inline constexpr unsigned MATRIX_INTENSITY    = 2;
        inline constexpr unsigned EMOTION_DELTA_COUNT = 35;
        inline constexpr unsigned MANAS_STATES_COUNT  = 4;
        inline constexpr int EMOTION_PAYLOAD_MAX      = 0x22;
        inline constexpr Byte NUANCE_NEUTRAL    = 0;
        inline constexpr Byte NUANCE_HIGH_AX0   = 1;
        inline constexpr Byte NUANCE_LOW_AX0    = 2;
        inline constexpr Byte NUANCE_CAKSU_DOM  = 3;
        inline constexpr Byte NUANCE_SROTRA_DOM = 4;
        // Void slots
        inline constexpr Byte VOID_OFFSET_TENSION = 1;
        inline constexpr Byte VOID_OFFSET_GEN     = 4;
        inline constexpr Byte VOID_OFFSET_EMO_WEIGHT = 5;
        inline constexpr Byte VOID_EMPTY          = 0;
        inline constexpr Byte VOID_FILLED         = 0xFF;
        // INV-CORE-059 v2: Axis Dormancy — KHÔNG HARDCODE ngưỡng.
        // Công thức: woken = active_pillars * (AXIS_COUNT - INSTINCT_COUNT) / INVARIANT_PILLARS
        // Tự scale khi AXIS_COUNT hoặc INVARIANT_PILLARS thay đổi.
        inline constexpr int INSTINCT_COUNT = 3; // axes[0], axes[AXIS_COUNT-2], axes[AXIS_COUNT-1]
        // Thứ tự thức dậy của các trục dormant (1-indexed vì woken bắt đầu từ 1):
        inline constexpr int DORMANT_SLOT_GATE     = 1; // axis 4: Gate
        inline constexpr int DORMANT_SLOT_ISOLATE  = 2; // axis 3: Isolation
        inline constexpr int DORMANT_SLOT_LOOP     = 3; // axis 7: Loop
        inline constexpr int DORMANT_SLOT_DETERM   = 4; // axis 1: Determinism
        inline constexpr int DORMANT_SLOT_EXPLICIT = 5; // axis 2: Explicit
        inline constexpr int DORMANT_SLOT_GRAVITY  = 6; // axis 5: Gravity
        inline constexpr int DORMANT_SLOT_MAPPING  = 7; // axis 6: Mapping
        // Lục Căn Drawer IDs
        inline constexpr int CAKSU_DRAWER_ID  = 0;
        inline constexpr int SROTRA_DRAWER_ID = 1;
        inline constexpr int GHRANA_DRAWER_ID = 2;
        inline constexpr int JIHVA_DRAWER_ID  = 3;
        inline constexpr int KAYA_DRAWER_ID   = 4;
        inline constexpr int MANAS_DRAWER_ID  = 5;
        // Axis IDs
        inline constexpr Byte AXIS_ID_0 = 0;
        inline constexpr Byte AXIS_ID_1 = 1;
        inline constexpr Byte AXIS_ID_2 = 2;
        inline constexpr Byte AXIS_ID_3 = 3;
        inline constexpr Byte AXIS_ID_4 = 4;
        inline constexpr Byte AXIS_ID_5 = 5;
        inline constexpr Byte AXIS_ID_6 = 6;
        inline constexpr Byte AXIS_ID_7 = 7;
        inline constexpr Byte AXIS_ID_8 = 8;
        inline constexpr Byte AXIS_ID_9 = 9;
        
        // ── A49 LATENCY DEATH (MÁY CHÉM TỬ TRỄ) ──
        inline constexpr unsigned long long LATENCY_LIMIT_CYCLES = 2000000;
        inline constexpr int SYS_STDERR = 2;
        inline constexpr Byte ORPHAN_DOMAIN = 0xFF;
        inline constexpr Byte DNA_SIZE = 32;
        inline constexpr Byte LATENCY_DEATH_MSG_LEN = 22;
        inline constexpr Byte AXIOM_49_ID = 0x49;
        inline constexpr Byte RDTSC_SHIFT_32 = 32;
    }
}
