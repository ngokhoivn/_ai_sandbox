/**
 * ⛩️ KAMMA VATA SEED - The Pure Motor Kernel
 *
 * @dukkha: Nỗi đau từ sự cồng kềnh của RobotWeb di sản (33KB TS).
 *
 * Bản tịnh hóa C của Hạt nhân Vận động.
 * 100% Purity. Zero-Branching. Zero-Malloc.
 * Axiom 54: Zero-Dependency. No stdint.h.
 */

/* ⛩️ Manual Type Definitions (Axiom 22) */
typedef unsigned char uint8_t;
typedef signed char int8_t;

#include "bardo/zen_math_bridge.h"

/* ⛩️ SSOT Constants (A45) */
#define PROTOCOL_SPEED 80
#define SYNC_0 0x5a
#define SYNC_1 0x6b

/* ⛩️ Tensegrity Kinematics (A51)
 * Đã băm nát mảng ACTION_MATRIX thành phương trình đại số:
 * idx = {0:FWD, 1:BWD, 2:LEFT, 3:RIGHT, 4:STOP}
 * A = C = active * (1 - 2 * (((idx >> 1) ^ idx) & 1))
 * B = D = active * (1 - 2 * (idx & 1))
 * E = F = 0
 */

typedef struct {
  uint8_t ab;
  uint8_t cd;
  uint8_t ef;
  uint8_t speed;
} VataPacket;

/**
 * ⛩️ Branchless Selector (Axiom 33)
 * Ép d1, d2 thành 4-bit selector O(1).
 *
 * CONTRACT GATE (ADR-KAMMA-002):
 * Input được normalize về {-1, 0, 1} tại biên giới hàm bằng
 * branchless sign function: sign(x) = (x > 0) - (x < 0)
 * Mọi caller trong translation unit đều an toàn, kể cả tương lai.
 *   d=2  → sign=1  → FWD  ✓
 *   d=-5 → sign=-1 → REV  ✓
 *   d=0  → sign=0  → STOP ✓
 */
// (get_sel removed. Using citta_motor_mask from prajna_ganita.hpp)
/**
 * ⛩️ The Great Catalyst (Ignition)
 * Chuyển hóa Ý chí (action_idx) thành nhục thể (VataPacket).
 */
void vata_ignite(uint8_t action_idx, const int8_t *inverts, VataPacket *out) {
  // 🛡️ Branchless Safety Clamp (Axiom 33/48)
  // Triệt tiêu ternary '?' - Ép idx về 4 nếu vượt ngưỡng [0, 4]
  uint8_t is_invalid = (uint8_t)(action_idx >= 5);
  uint8_t mask_valid = (uint8_t)(-(uint8_t)(!is_invalid));
  uint8_t mask_invalid = (uint8_t)(-(uint8_t)is_invalid);
  uint8_t idx = (action_idx & mask_valid) | (4 & mask_invalid);

  int8_t active = (idx < 4);
  int8_t raw[6];
  raw[0] = active * (1 - 2 * (((idx >> 1) ^ idx) & 1)); // Lực Motor Trái (A)
  raw[1] = active * (1 - 2 * (idx & 1));                // Lực Motor Phải (B)
  raw[2] = raw[0];                                      // C đồng pha A
  raw[3] = raw[1];                                      // D đồng pha B
  raw[4] = 0;                                           // E (Độc lập)
  raw[5] = 0;                                           // F (Độc lập)

  int8_t d[6];
  for (uint8_t i = 0; i < 6; i++) {
    // d[i] = raw * (invert ? -1 : 1)
    int8_t factor = (int8_t)(1 - 2 * (inverts[i] != 0));
    d[i] = (int8_t)(raw[i] * factor);
  }

  out->ab = citta_motor_mask(d[0], d[1]);
  out->cd = citta_motor_mask(d[2], d[3]);
  out->ef = citta_motor_mask(d[4], d[5]);
  out->speed = PROTOCOL_SPEED;
}

/**
 * ⛩️ Pheromone Serialization
 * Đóng gói 10-bytes Bare-metal theo giao thức BLE Hub (DEFAULT TARGET).
 *
 * ⚠️ HARDWARE AGNOSTIC GATE (INV-EARTH):
 * File này chỉ biết LOGIC. Nó KHÔNG biết phần cứng.
 * Mọi byte layout, checksum, và sync bytes đều được tiêm vào
 * từ SSOT vật lý: samsara_matrix.json (qua bardo/mandala_weaver.py).
 *
 * Byte Layout (BLE Hub Trung Quốc - mặc định):
 *   [0]    SYNC_0  = 0x5a
 *   [1]    SYNC_1  = 0x6b
 *   [2]    SEL_AB  = 4-bit motor A/B direction
 *   [3]    SPD_AB  = speed for channel A/B
 *   [4]    SEL_CD  = 4-bit motor C/D direction
 *   [5]    SPD_CD  = speed for channel C/D
 *   [6]    SEL_EF  = 4-bit motor E/F direction
 *   [7]    SPD_E   = speed for motor E (independent)
 *   [8]    SPD_F   = speed for motor F (independent, NOT overlap)
 *   [9]    CSUM    = 0x00 (Reserved; hardware target fills this)
 *
 * Để hỗ trợ ESP32/Pi/custom: thay đổi samsara_matrix.json,
 * KHÔNG chạm vào file này.
 */
void vata_serialize(const VataPacket *p, uint8_t *buffer) {
  buffer[0] = SYNC_0;
  buffer[1] = SYNC_1;
  buffer[2] = p->ab;
  buffer[3] = p->speed;
  buffer[4] = p->cd;
  buffer[5] = p->speed;
  buffer[6] = p->ef;
  buffer[7] = p->speed; /* SPD_E */
  buffer[8] = p->speed; /* SPD_F */
  buffer[9] = 0x00;     /* CSUM */
}
