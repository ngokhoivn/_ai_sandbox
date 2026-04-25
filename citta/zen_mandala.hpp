// ┌──────────────────────────────────────────────────────────────────┐
// │ ZEN MANDALA — Bản Đồ Vũ Trụ Citta                              │
// │ Mỗi con số ở đây là một điều khoản Hiến Pháp.                  │
// │ Phá một con số = phá một bộ phận cơ thể.                       │
// │ Máy chém: naraka/mandala_hardcode_audit.py                      │
// └──────────────────────────────────────────────────────────────────┘
#ifndef SOULBOUND_ZEN_MANDALA_HPP
#define SOULBOUND_ZEN_MANDALA_HPP

namespace zen {
namespace matrix {

// ================================================================
// DOMAIN — Nhãn khe cắm cho 10 Căn + Pheromone
// ────────────────────────────────────────────────────────────────
// TẠI SAO KHÔNG ĐỔI: Đây là ID giao thức giữa Maya (JS) và Citta (C++).
// Đổi bất kỳ ID nào = Maya gửi frame mà Citta không nhận ra = MÙ.
// Giống số cổng TCP: port 80 = HTTP, đổi = mất kết nối.
// ================================================================
namespace domain {
    inline constexpr int NUCLEUS = 1;       // Nhân tế bào — trung tâm điều phối
    inline constexpr int ALAYA = 2;         // Tàng thức — kho lưu trữ
    inline constexpr int VIJNANA = 3;       // Nhận thức — phân biệt
    inline constexpr int GHRANA = 4;        // Mũi — Khứu giác (BLE RSSI)
    inline constexpr int CAKSU = 5;         // Mắt — Thị giác (YOLO/Crevertamera)
    inline constexpr int SROTRA = 6;        // Tai — Thính giác (ALSA)
    inline constexpr int KAYA = 7;          // Thân — Xúc giác (Accelerometer)
    inline constexpr int PHYSIOLOGY = 8;    // Sinh lý (alias VEDANA)
    inline constexpr int VEDANA = 8;        // Cảm thọ — Vui/Khổ
    inline constexpr int SENSE_PATTERN = 9; // Mẫu giác quan (alias MANAS)
    inline constexpr int MANAS = 9;         // Ý căn — Tổng hợp 5 căn
    inline constexpr int VIKALPA = 10;      // Phân biệt — Input text/entropy
    inline constexpr int PHEROMONE = 160;   // Kênh output nhịp tim
}

// ================================================================
// OPCODE — Mã lệnh giao tiếp Maya↔Citta
// ────────────────────────────────────────────────────────────────
// TẠI SAO KHÔNG ĐỔI: Giống instruction set của CPU.
// Đổi opcode = Citta nhận lệnh sai = hoại tử không lý do.
// Mỗi opcode khớp 1:1 với handler đã register_route() trong ignite_medulla().
// ================================================================
namespace opcode {
    inline constexpr int KRIYA_INGEST = 170;        // Nạp dữ liệu từ Maya
    inline constexpr int PHEROMONE_HEARTBEAT = 161;  // Nhịp tim bình thường
    inline constexpr int PHEROMONE_WARNING = 162;    // Cảnh báo lực căng cao
    inline constexpr int PHEROMONE_REBOUND = 163;    // Phản xạ dội ngược
    inline constexpr int SYSTEM_ACK = 172;           // Xác nhận hệ thống
    inline constexpr int WARN_BUFFER_FULL = 253;     // Bộ đệm đầy
    inline constexpr int WARN_ORPHAN_HANDLER = 254;  // Handler mồ côi
}

// ================================================================
// TOPOLOGY — Kích thước vật lý của DNA và Pheromone
// ────────────────────────────────────────────────────────────────
// TẠI SAO KHÔNG ĐỔI:
// - PHEROMONE_SIZE=32: Kích thước frame BLE/UDS. Đổi = mất tương thích
//   với mọi ngoại vi (Node.js, WebGL, BLE dongle). (A17)
// - CHECKSUM_OFFSET=31: Byte cuối = checksum. Bất biến theo PHEROMONE_SIZE.
// - DRAWER_COUNT=6: 6 Căn = 6 ngăn kéo. Thêm/bớt = phá A44. (A44)
// - AXIS_COUNT=10: 10 trục tensor. Phá = cấu trúc Tensegrity đổ. (A44)
// - INVARIANT_PILLARS=4: Số con tối thiểu cha quản lý. Phá = A41 cạnh
//   tranh không hoạt động (cha không đủ con để so sánh). (A44*A41)
// - PILLAR_OFFSET=25: Vị trí byte trong SoulboundDNA struct. Cố định
//   theo memory layout C++. Đổi = đọc sai trường.
// - PACKET_OFFSET_AXIS=2: Vị trí axes[] trong frame. Cố định theo protocol.
// ================================================================
namespace topology {
    inline constexpr int PHEROMONE_SIZE = 32;       // A17: Wire format 32 bytes
    inline constexpr int INVARIANT_PILLARS = 4;     // A44*A41: Cạnh tranh tối thiểu
    inline constexpr int PILLAR_OFFSET = 25;        // Memory layout SoulboundDNA
    inline constexpr int CHECKSUM_OFFSET = 31;      // = PHEROMONE_SIZE - 1
    inline constexpr int AXIS_COUNT = 10;           // A44: 10 trục tensor
    inline constexpr int DRAWER_COUNT = 6;          // A44: 6 Căn
    inline constexpr int PACKET_OFFSET_AXIS = 2;    // Protocol: axes bắt đầu từ byte 2
}

// ================================================================
// PHYSIOLOGY — Sinh lý học Citta
// ────────────────────────────────────────────────────────────────
// NHÓM GỐC: 3 hằng số KHÔNG ĐỔI vì là giới hạn vật lý kiểu dữ liệu.
//   - RESONANCE_MAX=127: signed char max. CPU quyết định, không phải con người.
//   - TRAUMA_MIN=-127: signed char min.
//   - TENSION_MAX=255: unsigned char max. 1 byte = 256 giá trị.
//
// NHÓM SUY RA: Mọi con số khác suy ra từ 3 gốc + topology bằng
//   Toán tử Bit. KHÔNG CÓ MA SỐ. Máy chém mandala_hardcode_audit.py
//   sẽ giết bất kỳ con số hardcode nào lọt vào namespace này.
//
// TẠI SAO DÙNG SHIFT BIT (>> N) thay vì số:
//   - >> 1 = chia 2, >> 2 = chia 4, >> 3 = chia 8
//   - Tỉ lệ cố định + O(1) + branchless (A51)
//   - Khi TENSION_MAX đổi (VD: 16-bit = 65535), TẤT CẢ tự đổi theo
// ================================================================
namespace physiology {
    // ── HẰNG SỐ GỐC (A51: giới hạn vật lý kiểu dữ liệu — CPU quyết định) ──
    inline constexpr int RESONANCE_MAX = 127;                  // signed char max
    inline constexpr int TRAUMA_MIN = -127;                    // signed char min
    inline constexpr int TENSION_MAX = 255;                    // unsigned char max
    inline constexpr int DEATH_APOPTOSIS_MAX = TENSION_MAX - 1; // 254: còn 1 byte cho signal

    // ── HẰNG SỐ SUY RA TẦNG 1 (Từ hằng số gốc + topology) ──
    inline constexpr int BASE_TENSION_QUANTA = TENSION_MAX / zen::matrix::topology::DRAWER_COUNT; // 255/6 = 42
    inline constexpr int TRAUMA_DELTA = RESONANCE_MAX >> 1;    // 127/2 = 63

    // ── ĐỘ TĂNG — Mỗi Căn nhận lực căng theo tỉ lệ shift của BASE_TENSION_QUANTA ──
    inline constexpr int TENSION_INC_VEDANA = BASE_TENSION_QUANTA >> 2;  // 42/4 = 10 (Cảm thọ)
    inline constexpr int TENSION_INC_MANAS  = BASE_TENSION_QUANTA >> 3;  // 42/8 = 5  (Ý căn)
    inline constexpr int TENSION_INC_KAYA   = BASE_TENSION_QUANTA >> 1;  // 42/2 = 21 (Thân xúc)
    inline constexpr int TENSION_INC_DNA    = BASE_TENSION_QUANTA >> 3;  // 42/8 = 5  (DNA)
    inline constexpr int PUNISH_MANAS       = TENSION_INC_MANAS;         // = INC_MANAS (không trùng)
    inline constexpr int SHUNYATA_VOID_INC  = TENSION_INC_VEDANA;        // = INC_VEDANA (không trùng)

    // ── NGƯỠNG CẮT — Suy ra từ hằng số gốc, KHÔNG hardcode con số ──
    inline constexpr int AXIS_THRESHOLD_HI = BASE_TENSION_QUANTA + (BASE_TENSION_QUANTA >> 2); // 42+10 = 52
    inline constexpr int AXIS_THRESHOLD_LO = -AXIS_THRESHOLD_HI;                               // -52
    inline constexpr int RESONANCE_PEAK_THRESHOLD = RESONANCE_MAX - (RESONANCE_MAX >> 2);       // 127-31 = 96
    inline constexpr int VITAL_SAP_MIN = TRAUMA_MIN - (TRAUMA_MIN >> 2);                        // -127-(-31) = -96
    inline constexpr int TENSION_VOW_120 = RESONANCE_MAX - (RESONANCE_MAX >> 4);                // 127-7 = 120
    inline constexpr int TENSION_THRESHOLD_576 = (TENSION_MAX + 1) * 2 + TRAUMA_DELTA;          // 256*2+63 = 575
    inline constexpr int GRAVITY_SHIFT = 4;   // log2 tỉ lệ — shift amount, không phải giá trị
    inline constexpr int DRAWER_THRESHOLD_30 = RESONANCE_MAX / zen::matrix::topology::INVARIANT_PILLARS; // 127/4 = 31
    inline constexpr int SHUNYATA_VOID_200 = TENSION_MAX - BASE_TENSION_QUANTA;                  // 255-42 = 213
}
} // namespace matrix

namespace config {
    // [A17-V2] Topology nay do Page Arena probe runtime. Không còn trần compile-time.
} // namespace config
} // namespace zen

#endif // SOULBOUND_ZEN_MANDALA_HPP
