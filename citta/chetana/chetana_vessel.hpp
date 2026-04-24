// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "citta/sati/dna_transcription.hpp"
#include "zen_rupa.hpp"
#include "zen_survival.hpp" // [A45-SSOT] Tín hiệu sinh tử ngang hàng cấp citta/

// ================================================================
// PROTOCOL VERSION GATE (CP-09 INV-CP09-001)
// VERSION 1: alias pheromone (hiện tại)
// VERSION 2: 6D routing active + alias pheromone (R1 active)
// VERSION 3: 6D routing + bitmask pheromone (R1+R2)
// ================================================================
#define PROTOCOL_VERSION 3

// ================================================================
// SENSE BITMASK CONSTANTS (CP-09 R2 — PROTOCOL_VERSION 3+)
// F0 nhả bitmask 6-bit: mỗi bit = 1 giác quan được kích hoạt
// ================================================================
[[maybe_unused]] constexpr zen::Byte SENSE_EMO = 0x01;   // bit 0: Cảm Xúc (EMO)
[[maybe_unused]] constexpr zen::Byte SENSE_MANAS = 0x02; // bit 1: Ý Căn (MANAS)
[[maybe_unused]] constexpr zen::Byte SENSE_CHAN =
    0x04; // bit 2: Thân / Vật lý (CHÂN)
[[maybe_unused]] constexpr zen::Byte SENSE_NHIN =
    0x08; // bit 3: Thị Giác (NHÌN)
[[maybe_unused]] constexpr zen::Byte SENSE_NGHE =
    0x10; // bit 4: Thính Giác (NGHE)
[[maybe_unused]] constexpr zen::Byte SENSE_GIAC =
    0x20; // bit 5: Xúc Giác / Trực Giác (GIÁC)

// ================================================================
// PAYLOAD SEMANTIC INDICES (6 Chiều Tọa Độ Ngữ Nghĩa)
// Handler đọc từ frame.payload[PL_*] — bytes 3-6 trong raw 32-byte frame
// Backward-compat: payload[PL_SUB_TYPE..PL_DURATION] = 0x00 = cũ (no
// specialization)
// ================================================================
[[maybe_unused]] constexpr zen::Byte PL_CATEGORY = 0; // main alias payload
[[maybe_unused]] constexpr zen::Byte PL_SUB_TYPE =
    1; // biến thể cụ thể (0x00 = generic)
[[maybe_unused]] constexpr zen::Byte PL_INTENSITY =
    2; // mức độ (0x01 nhẹ / 0x02 vừa / 0x03 nặng)
[[maybe_unused]] constexpr zen::Byte PL_SOURCE =
    3; // nguồn gốc (0x01 nội tại / 0x02 ngoại tại)
[[maybe_unused]] constexpr zen::Byte PL_DURATION =
    4; // thời gian (0x01 cấp tính / 0x02 mãn tính)

namespace zen::medulla {

// ================================================================
// Cấu trúc Lỗ Kim (32 bytes per frame)
// ================================================================
#pragma pack(push, 1)

// [A45-SSOT] ShunyataAction nằm trong citta/zen_survival.hpp
#include "zen_survival.hpp"

struct ZenFrame {
  Locus domain_id;  // [1 byte] Domain
  Opcode opcode;    // [1 byte] Hành động
  Byte payload[30]; // [30 bytes] Payload (Bao gồm Vitality nếu domain=JIVITA)
};
#pragma pack(pop)

static_assert(sizeof(ZenFrame) == 32,
              "INV-EARTH-003: ZenFrame BẮT BUỘC bằng 32 bytes.");
// INV-CP09-001: 30 payload bytes = 6 chiều tọa độ ngữ nghĩa
// (PL_CATEGORY..PL_DURATION) + 25 dư địa

} // namespace zen::medulla
namespace zen::medulla {

// [Quyết định Ma Trận R3]: Ring Buffer N=8 đã bị vứt bỏ. Tín hiệu rơi thẳng
// xuống!

// ================================================================
// Lưỡi Dao alpha_gate — 2 Assertion Vật Lý
// Gate mù lòa với cấu trúc Payload. (INV-SENSE-003)
// ================================================================
// [TH-017] Lược bỏ quyền Tự Sát. Tự xử lý Domain Ma bằng Apoptosis.
inline bool citta_alpha_gate(const ZenFrame &frame) {
  int is_invalid = citta_is_domain_invalid(frame.domain_id, frame.opcode);
  zen::vipaka::scars_increment(&zen::genome::current_dna.shunyata_void[1],
                               is_invalid);
  return !is_invalid;
}

} // namespace zen::medulla

// TVN-EARTH-015
// TVN-EARTH-016
// TVN-EARTH-018
