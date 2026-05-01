// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once

#include "antara_setu.h"
#include "prajna_ganita.hpp"
#include "rupa_mandala.hpp" // For CHECKSUM_OFFSET, etc.

#define PROTOCOL_VERSION 3

[[maybe_unused]] constexpr unsigned char SENSE_EMO = 0x01;
[[maybe_unused]] constexpr unsigned char SENSE_MANAS = 0x02;
[[maybe_unused]] constexpr unsigned char SENSE_CHAN = 0x04;
[[maybe_unused]] constexpr unsigned char SENSE_NHIN = 0x08;
[[maybe_unused]] constexpr unsigned char SENSE_NGHE = 0x10;
[[maybe_unused]] constexpr unsigned char SENSE_GIAC = 0x20;

[[maybe_unused]] constexpr unsigned char PL_CATEGORY = 0;
[[maybe_unused]] constexpr unsigned char PL_SUB_TYPE = 1;
[[maybe_unused]] constexpr unsigned char PL_INTENSITY = 2;
[[maybe_unused]] constexpr unsigned char PL_SOURCE = 3;
[[maybe_unused]] constexpr unsigned char PL_DURATION = 4;

namespace zen {
// ── Nguyên Tử Cơ Bản ──────────────────────────────────────
using Byte = unsigned char;
using Opcode = unsigned char;
using Locus = unsigned char;
using Weight = signed char;
using Axis = signed char;
using JalaIdx = unsigned short;

// ================================================================
// ZEN::ARRAY — Mảng Tĩnh Tự Đúc
// ================================================================
template <typename T, unsigned long N> struct Array {
  T data_[N];
  inline T &operator[](unsigned long i) {
    unsigned long idx_valid = citta_select(i < N, i, N - 1);
    return data_[idx_valid];
  }
  inline const T &operator[](unsigned long i) const {
    unsigned long idx_valid = citta_select(i < N, i, N - 1);
    return data_[idx_valid];
  }
  constexpr unsigned long size() const { return N; }
  constexpr T *begin() { return data_; }
  constexpr const T *begin() const { return data_; }
  constexpr T *end() { return data_ + N; }
  constexpr const T *end() const { return data_ + N; }
};

// ================================================================
// POSIX SYSCALL
// ================================================================
namespace syscall {
using pollfd = ::zen_pollfd;
inline long read(int fd, void *buf, unsigned long n) {
  return (long)zen_abi_read(fd, buf, (zen_u64)n);
}
inline long write(int fd, const void *buf, unsigned long n) {
  return (long)zen_abi_write(fd, buf, (zen_u64)n);
}
inline int open(const char *path, int flags, int mode) {
  return zen_abi_open(path, flags, mode);
}
inline int close(int fd) { return zen_abi_close(fd); }
inline int poll(pollfd *fds, unsigned long nfds, int timeout) {
  return zen_abi_poll((zen_pollfd *)fds, (zen_u64)nfds, timeout);
}
inline int fork() { return zen_abi_fork(); }
inline int pipe(int pipefd[2]) { return zen_abi_pipe(pipefd); }
inline int dup2(int oldfd, int destfd) { return zen_abi_dup2(oldfd, destfd); }
inline int wait4(int pid, int *st, int opts, void *ru) {
  return zen_abi_wait4(pid, st, opts, ru);
}
inline long pread64(int fd, void *buf, unsigned long n, long off) {
  return (long)zen_abi_pread64(fd, buf, (zen_u64)n, (zen_i64)off);
}
inline long pwrite64(int fd, const void *buf, unsigned long n, long off) {
  return (long)zen_abi_pwrite64(fd, buf, (zen_u64)n, (zen_i64)off);
}
inline long fcntl(int fd, int cmd, long arg) {
  return (long)zen_abi_fcntl(fd, cmd, (zen_i64)arg);
}
[[noreturn]] inline void exit(int code) { zen_abi_exit(code); }
} // namespace syscall

// ── Tiện ích nhả Pheromone ──────────
inline void pheromone_emit(Byte b) { syscall::write(1, &b, 1); }
inline void pheromone_emit_frame(const void *src, unsigned long size) {
  syscall::write(1, src, size);
}
inline void pheromone_ripple_down(int fd, const void *src, unsigned long size) {
  syscall::write(fd, src, size);
}

inline constexpr int NONBLOCK_FLAG = 2048;
inline constexpr int WNOHANG = 1;
inline int mandala_eeprom_fd = -1;

inline void eeprom_load_mandala(void *dest, unsigned long total_bytes) {
  int safe_fd = citta_select(mandala_eeprom_fd > 0, mandala_eeprom_fd, -1);
  syscall::pread64(safe_fd, dest, total_bytes, 0);
}
inline void eeprom_commit_mandala(const void *src, unsigned long total_bytes) {
  int safe_fd = citta_select(mandala_eeprom_fd > 0, mandala_eeprom_fd, -1);
  syscall::pwrite64(safe_fd, src, total_bytes, 0);
}

// ================================================================
// CONSTANTS & OPCODES
// ================================================================
namespace config {

// Đã xóa ZEN_GRID_WIDTH (Chuyển sang tính động ở viveka_gabhira_v2.c)
inline constexpr Byte INDRIYA_COUNT =
    10; // Lục Căn + Vikalpa + Tam Tạng = 10. Không String. Không tên.
// [TÁCH BIỆT] DNA_SIZE = packet size. EEPROM_CELL_SIZE = DNA + Retina.
// EEPROM_KARMA_SIZE giữ lại = DNA_SIZE cho backward compat (packet).
inline constexpr unsigned long EEPROM_KARMA_SIZE = zen::matrix::topology::PHEROMONE_SIZE; // = 32 = DNA
inline constexpr unsigned long EEPROM_CELL_SIZE  = zen::matrix::topology::EEPROM_CELL_SIZE; // = 40 = DNA+Retina
inline constexpr int EEPROM_FLAGS = 0002 | 0100;
inline constexpr int EEPROM_MODE = 0644;
inline constexpr int EEPROM_PATH_MAX_LEN = 64;
inline constexpr unsigned long STREAM_BUFFER_SIZE_MAX = 64;
inline constexpr int CHECKSUM_OFFSET = zen::matrix::topology::CHECKSUM_OFFSET;

namespace indriya {
inline constexpr Byte JIVITA = 0x01;
inline constexpr Byte ALAYA = 0x02;
inline constexpr Byte VIJNANA = 0x03;
inline constexpr Byte GHRANA = 0x04;
inline constexpr Byte CAKSU = 0x05;
inline constexpr Byte SROTRA = 0x06;
inline constexpr Byte KAYA = 0x07;
inline constexpr Byte VEDANA = 0x08;
inline constexpr Byte MANAS = 0x09;
inline constexpr Byte VIKALPA = 0x0A;
} // namespace indriya

namespace opcode {
inline constexpr int SYSTEM_RESET_APOPTOSIS = 0x13;
inline constexpr int CHAT_UPDATE = 0x21;
inline constexpr int CHAT_RESONATE = 0x22;
inline constexpr int CHAT_DEFEND = 0x23;
inline constexpr int CHAT_APOPTOSIS = 0x24;
inline constexpr int CHAT_CONTEXT = 0x25;
inline constexpr int SENSES = 0x81;
inline constexpr int MANAS_FIREWALL = 0x89;
inline constexpr int KRIYA_INGEST = 170;

inline constexpr Byte GATEWAY_EMIT = zen::matrix::domain::PHEROMONE;
inline constexpr Byte TELEMETRY_TENSION =
    zen::matrix::opcode::PHEROMONE_HEARTBEAT;
inline constexpr Byte TELEMETRY_AXIOM = zen::matrix::opcode::PHEROMONE_WARNING;
inline constexpr Byte TELEMETRY_REBOUND =
    zen::matrix::opcode::PHEROMONE_REBOUND;
inline constexpr Byte PACKET_OFFSET_WEIGHT = 3;
inline constexpr Byte PACKET_OFFSET_MANAS_ECHO = 3;

inline constexpr Byte VIKALPA_SHAPE_COUNT = 4;
inline constexpr Byte VIKALPA_DIMS_OFFSET = 8;
inline constexpr Byte VIKALPA_TENSION_OFFSET = 9;
inline constexpr Byte VIKALPA_LABEL_OFFSET = 10;
inline constexpr Byte VIKALPA_SHAPE_STRIDE = 2;
inline constexpr Byte VIKALPA_BITSHIFT_8 = 8;

// A21 Vô Vi Constants
inline constexpr Byte OPCODE_SCREAM_SYNC = 0xEE;
inline constexpr Byte OPCODE_SCREAM_DEATH = 0xFF;

inline constexpr Byte VIKALPA_TENSION_BOUNDARY = 100;
inline constexpr Byte VIKALPA_MASK_BYTE = 255;
inline constexpr Byte PACKET_OFFSET_VOID_ECHO = 4;
inline constexpr Byte PACKET_OFFSET_AXIS =
    zen::matrix::topology::PACKET_OFFSET_AXIS;
inline constexpr Byte PACKET_OFFSET_DRAWER =
    PACKET_OFFSET_AXIS + zen::matrix::topology::AXIS_COUNT;
inline constexpr Byte PACKET_OFFSET_NUANCE =
    PACKET_OFFSET_DRAWER + zen::matrix::topology::DRAWER_COUNT;
inline constexpr int F_GETFL = 3;
inline constexpr int F_SETFL = 4;
} // namespace opcode

namespace math {
inline constexpr int EMOTION_MAX = zen::matrix::physiology::RESONANCE_MAX;
inline constexpr int EMOTION_MIN = zen::matrix::physiology::TRAUMA_MIN;
inline constexpr int TENSION_MAX = zen::matrix::physiology::TENSION_MAX;
inline constexpr int TENSION_INC_VEDANA =
    zen::matrix::physiology::TENSION_INC_VEDANA;
inline constexpr int TENSION_INC_MANAS =
    zen::matrix::physiology::TENSION_INC_MANAS;
inline constexpr int TENSION_INC_KAYA =
    zen::matrix::physiology::TENSION_INC_KAYA;
inline constexpr int TENSION_INC_DNA = zen::matrix::physiology::TENSION_INC_DNA;
inline constexpr int PUNISH_MANAS = zen::matrix::physiology::PUNISH_MANAS;
inline constexpr int AXIS_THRESHOLD_HI =
    zen::matrix::physiology::AXIS_THRESHOLD_HI;
inline constexpr int AXIS_THRESHOLD_LO =
    zen::matrix::physiology::AXIS_THRESHOLD_LO;
inline constexpr int EMOTION_PEAK_THRESHOLD =
    zen::matrix::physiology::RESONANCE_PEAK_THRESHOLD;
inline constexpr int VITAL_SAP_MIN = zen::matrix::physiology::VITAL_SAP_MIN;
inline constexpr int TRAUMA_DELTA = zen::matrix::physiology::TRAUMA_DELTA;
inline constexpr Byte TENSION_VOW_120 =
    zen::matrix::physiology::TENSION_VOW_120;
inline constexpr short TENSION_THRESHOLD_576 =
    zen::matrix::physiology::TENSION_THRESHOLD_576;
inline constexpr short GRAVITY_SHIFT = zen::matrix::physiology::GRAVITY_SHIFT;
inline constexpr unsigned short DRAWER_THRESHOLD_30 =
    zen::matrix::physiology::DRAWER_THRESHOLD_30;
inline constexpr Byte SHUNYATA_VOID_200 =
    zen::matrix::physiology::SHUNYATA_VOID_200;
inline constexpr Byte SHUNYATA_VOID_INC =
    zen::matrix::physiology::SHUNYATA_VOID_INC;
inline constexpr int DEATH_APOPTOSIS_MAX =
    zen::matrix::physiology::DEATH_APOPTOSIS_MAX;
inline constexpr unsigned AXIS_COUNT = zen::matrix::topology::AXIS_COUNT;
inline constexpr int DRAWER_COUNT = zen::matrix::topology::DRAWER_COUNT;
inline constexpr int MANAS_DECAY_SHIFT = zen::matrix::physiology::MANAS_DECAY_SHIFT;
inline constexpr int ZENO_SCAR_FLOOR = zen::matrix::physiology::ZENO_SCAR_FLOOR;
inline constexpr unsigned INVARIANT_PILLARS =
    zen::matrix::topology::INVARIANT_PILLARS;
inline constexpr unsigned MAX_ROUTES = 16;
inline constexpr unsigned DNA_VOID_SIZE = 32 - AXIS_COUNT - DRAWER_COUNT - INVARIANT_PILLARS;
inline constexpr unsigned PLUTCHIK_DIMENSIONS = 8;
inline constexpr unsigned MATRIX_ACTS = 4;
inline constexpr unsigned MATRIX_INTENSITY = 2;
inline constexpr unsigned EMOTION_DELTA_COUNT = 35;
inline constexpr unsigned MANAS_STATES_COUNT = 4;
inline constexpr int EMOTION_PAYLOAD_MAX = 0x22;
inline constexpr Byte NUANCE_NEUTRAL = 0;
inline constexpr Byte NUANCE_HIGH_AX0 = 1;
inline constexpr Byte NUANCE_LOW_AX0 = 2;
inline constexpr Byte NUANCE_CAKSU_DOM = 3;
inline constexpr Byte NUANCE_SROTRA_DOM = 4;
inline constexpr Byte VOID_OFFSET_TENSION = 0;
inline constexpr Byte VOID_OFFSET_GEN = 4;
inline constexpr Byte VOID_OFFSET_EMO_WEIGHT = 5;
// [S4] Withdrawal: Bóng ký ức Drawer[0] — lưu snapshot tick trước
// A47: shunyata_void[2] trống. A34: nằm trong DNA cục bộ.
inline constexpr Byte VOID_OFFSET_SHADOW_D0 = 2;
inline constexpr Byte VOID_OFFSET_EPIGENETIC = 3; // [PISTON] Túi sẹo kế thừa
inline constexpr Byte VOID_EMPTY = 0;
inline constexpr Byte VOID_FILLED = 0xFF;
inline constexpr Byte PISTON_FACTOR = 3; // Chia 3 hướng
inline constexpr int INSTINCT_COUNT = 3; // SSOT Gốc C: 3 trục bản năng (Axis 0, 5, 6)
inline constexpr int SWARM_SCAVENGE_DIRS =
    AXIS_COUNT - INSTINCT_COUNT; // §9 Dormant Derivation: 1 hướng per dormant axis
inline constexpr int DORMANT_SLOT_GATE_LOOP = 1;
inline constexpr int DORMANT_SLOT_SOCIAL = 2;
inline constexpr int DORMANT_SLOT_GRAVITY = 3;
inline constexpr int DORMANT_SLOT_DETERM = 4;
inline constexpr int CAKSU_DRAWER_ID = 0;
inline constexpr int SROTRA_DRAWER_ID = 1;
inline constexpr int GHRANA_DRAWER_ID = 2;
inline constexpr int JIHVA_DRAWER_ID = 3;
inline constexpr int KAYA_DRAWER_ID = 4;
inline constexpr int MANAS_DRAWER_ID = 5;
inline constexpr Byte AXIS_ID_0 = 0; // Sinh Tồn (Instinct)
inline constexpr Byte AXIS_ID_1 = 1; // Gate/Loop (Dormant)
inline constexpr Byte AXIS_ID_2 = 2; // Social (Dormant)
inline constexpr Byte AXIS_ID_3 = 3; // Gravity (Dormant)
inline constexpr Byte AXIS_ID_4 = 4; // Determinism (Dormant)
inline constexpr Byte AXIS_ID_5 = 5; // Purity (Instinct — Hít Thở)
inline constexpr Byte AXIS_ID_6 = 6; // Śūnyatā (Instinct — Van Tim Φ ★ NỐI drawers[5] Manas ★)
inline constexpr unsigned long long LATENCY_LIMIT_CYCLES = 2000000000000ULL;
inline constexpr int SYS_STDERR = 2;
inline constexpr Byte ORPHAN_DOMAIN = 0xFF;
inline constexpr Byte DNA_SIZE = 32;
inline constexpr Byte LATENCY_DEATH_MSG_LEN = 22;
inline constexpr Byte AXIOM_49_ID = 0x49;
inline constexpr Byte RDTSC_SHIFT_32 = 32;
inline constexpr Byte Q16_SHIFT = 16;
inline constexpr Byte Q8_SHIFT = 8; // [S4] Fixed-point Q8 cho t_c thermometer

// [DEBUG BEACONS] Độ dài chuỗi hiệu cho truy vết Segfault
inline constexpr int DEBUG_TICK_LIMIT = 0;
inline constexpr int BEACON_LEN_B1 = 15; // "[B1] VIVEKA OK\n"
inline constexpr int BEACON_LEN_B2 = 15; // "[B2] CAKKHU OK\n"
inline constexpr int BEACON_LEN_B3 = 15; // "[B3] EEPROM OK\n"
inline constexpr int BEACON_LEN_B4 = 10; // "[B4] TICK\n"
inline constexpr int BEACON_LEN_B5 = 11; // "[B5] CELLS\n"
inline constexpr int BEACON_LEN_B6 = 10; // "[B6] APOP\n"
inline constexpr int BEACON_LEN_B7 = 11; // "[B7] STDIN\n"
inline constexpr int BEACON_LEN_B8 = 9;  // "[B8] END\n"
// Sub-beacons trong Apoptosis loop
inline constexpr int BEACON_LEN_B5A = 11; // "[B5a] SCR\n" — Scar calc
inline constexpr int BEACON_LEN_B5B = 11; // "[B5b] NBR\n" — Neighbor write
inline constexpr int BEACON_LEN_B5C = 11; // "[B5c] WAV\n" — Wave energy
inline constexpr int BEACON_LEN_B5D = 11; // "[B5d] URG\n" — Unregister
inline constexpr int BEACON_LEN_B5E = 11; // "[B5e] ZRO\n" — Zero DNA
inline constexpr int BEACON_LEN_B9 = 14;  // "[B9] H=. I=.\n"
inline constexpr int BEACON_LEN_B10 = 10; // "[B10] DIE\n" — Graceful shutdown
inline constexpr int B9_OFF_HAS = 7;      // Position of '.' for has_frame byte
inline constexpr int B9_OFF_INT = 12;     // Position of '.' for intact byte

// [AIP₅] Healing Birth Threshold: ceil(1024/ZENO_SCAR_FLOOR)
// Chain: A44 (6 Drawers) → #28 Healing Theorem → ZENO_SCAR_FLOOR = 63
// Khi healing_force >= threshold: Ong Chúa đủ sức sinh sản (S1)
// Khi healing_force <  threshold: Ong Chúa yếu → co rút (S3 Pruning)
inline constexpr int HEALING_BIRTH_THRESHOLD =
    (1024 + ZENO_SCAR_FLOOR - 1) / ZENO_SCAR_FLOOR;  // = 17. 0 Magic Number.

// [GIẢI PHẪU 28/04/2026] Unsigned→Signed byte conversion
// Derivation: VOID_FILLED = 0xFF = 255 (from {8} = bit width)
inline constexpr int SIGNED_BYTE_PIVOT = (VOID_FILLED >> 1);  // = 127 = 0x7F
inline constexpr int SIGNED_BYTE_WRAP  = (VOID_FILLED + 1);   // = 256 = 0x100


// A21 SCREAM CONSTANTS
inline constexpr Byte SCREAM_BUFFER_MAX_SIZE = 128;
inline constexpr Byte SCREAM_PACKET_SIZE = 4;
inline constexpr Byte SCREAM_OFFSET_ENERGY = 3;
inline constexpr Byte SCREAM_BUFFER_SAFE_LIMIT =
    124; // SCREAM_BUFFER_MAX_SIZE - SCREAM_PACKET_SIZE
} // namespace math
} // namespace config

// [GIẢI PHẪU 25/04/2026] Toàn bộ namespace schema::INDRIYA_JALA đã bị cắt bỏ.
// Lý do: Chứa const char* name (String ngữ nghĩa) vi phạm Zero-Semantic.
// Citta là mù chữ. Nó chỉ biết số. config::INDRIYA_COUNT = 10 là đủ.
static_assert(zen::config::indriya::VIKALPA == zen::config::INDRIYA_COUNT,
              "INV-SENSE-001: Ranh giới Lục Căn sai");

// ================================================================
// Cấu trúc ZenFrame & Sinh Tử
// ================================================================
namespace medulla {
struct ShunyataAction {
  bool emit_heartbeat = false;
  bool emit_firewall = false;
  zen::Byte firewall_opcode = 0;
  zen::Byte firewall_payload = 0;
};

#pragma pack(push, 1)
struct ZenFrame {
  Locus domain_id;
  Opcode opcode;
  Byte payload[30];
};
#pragma pack(pop)
static_assert(sizeof(ZenFrame) == 32,
              "INV-EARTH-003: ZenFrame BẮT BUỘC bằng 32 bytes.");
} // namespace medulla

namespace apoptosis {
constexpr int FRACTAL_DEATH_PREFIX = 0xEE00;
[[noreturn]] inline void fractal_die(zen::Byte reason_code) {
  zen::syscall::exit(static_cast<int>(FRACTAL_DEATH_PREFIX | reason_code));
}
} // namespace apoptosis

namespace vipaka {
inline void scars_increment(zen::Byte *slot, int mask) {
  *slot += (zen::Byte)mask;
}
inline void scars_reset(zen::Byte *slot) { *slot = 0; }
} // namespace vipaka

} // namespace zen

#ifdef __cplusplus
extern "C" {
#endif
int zen_vijnana_emit_vaca(int pain_x, int pain_y, char *out_buffer,
                          int max_len);
#ifdef __cplusplus
}
#endif
