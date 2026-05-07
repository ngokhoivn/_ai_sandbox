// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once

#include "antara_setu.h"
#include "prajna_ganita.hpp"
#include "rupa_mandala.hpp" // For CHECKSUM_OFFSET, etc.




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
// [EVO-53] STDOUT đã bị tắt. Hai hàm này giữ lại signature để không break caller.
// Nếu cần phát pheromone, dùng SHM hoặc STDERR.
inline void pheromone_emit(Byte b) { (void)b; }
inline void pheromone_emit_frame(const void *src, unsigned long size) {
  (void)src; (void)size;
}
inline void pheromone_ripple_down(int fd, const void *src, unsigned long size) {
  syscall::write(fd, src, size);
}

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

// ════════════════════════════════════════════════════════════════════
// THE GREAT COMPILER PURGE — Phase 1 (🔴 Critical Invariants)
// Nếu bất kỳ assert nào dưới đây FAIL, Build sẽ bị đánh gãy.
// SSOT: docs/NhatKy/07052026_sandbox_compiler_purge.md
// ════════════════════════════════════════════════════════════════════

// [C1] Tràn Tension — TENSION_MAX phải vừa uint8 (8-bit container = VOID_FILLED)
static_assert(zen::matrix::physiology::TENSION_MAX <= (int)zen::matrix::topology::VOID_FILLED,
    "C1 VIOLATION: TENSION_MAX > VOID_FILLED se tran uint8. Kien se co Tension vo han.");

// [C2] Tràn Death Gate — Ngưỡng chết phải nằm trong giới hạn Tension
static_assert(zen::matrix::physiology::DEATH_APOPTOSIS_MAX <= zen::matrix::physiology::TENSION_MAX,
    "C2 VIOLATION: DEATH_APOPTOSIS_MAX > TENSION_MAX. Kien se bat tu (khong bao gio cham nguong chet).");

// [C3] Nghẹt thở bẩm sinh — Tốc độ ăn phải nhỏ hơn nửa bình dự trữ
static_assert(zen::matrix::physiology::METABOLISM_FEED_RATE < zen::matrix::physiology::HALF_RESERVE,
    "C3 VIOLATION: METABOLISM_FEED_RATE >= HALF_RESERVE. Kien se chet doi sau 2 tick.");

// [C5] Piston Division — Hệ số ép PHẢI > 0 (tránh Division by Zero → SIGFPE)
static_assert(zen::matrix::topology::PISTON_FACTOR > 0,
    "C5 VIOLATION: PISTON_FACTOR = 0 se gay Division by Zero -> Core Dump.");

// [C4] Ngộ độc — Ngưỡng ngộ độc phải nằm trong vùng hợp lệ
static_assert(zen::matrix::grazing::TOXIC_THRESHOLD > 0
           && zen::matrix::grazing::TOXIC_THRESHOLD < (int)zen::matrix::topology::VOID_FILLED,
    "C4 VIOLATION: TOXIC_THRESHOLD ngoai [1, VOID_FILLED-1]. Kien se ngo doc bam sinh hoac bat tu.");

// [C6] Scream Buffer Overflow — Bộ đệm phải chứa được ít nhất 32 vụ nổ cùng lúc (32 = TELEMETRY_SHM_SIZE)
static_assert(zen::matrix::topology::SCREAM_PACKET_SIZE * zen::matrix::topology::TELEMETRY_SHM_SIZE <= zen::matrix::topology::SCREAM_BUFFER_MAX_SIZE,
    "C6 VIOLATION: SCREAM_BUFFER_MAX_SIZE qua nho de chua 32 vu no cung luc.");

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
static_assert(sizeof(ZenFrame) == zen::matrix::topology::CELL_ALIGNMENT_SIZE,
              "INV-EARTH-003: ZenFrame BẮT BUỘC bằng CELL_ALIGNMENT_SIZE bytes.");
} // namespace medulla

namespace apoptosis {

[[noreturn]] inline void fractal_die(zen::Byte reason_code) {
  zen::syscall::exit(static_cast<int>(zen::matrix::opcode::FRACTAL_DEATH_PREFIX | reason_code));
}
} // namespace apoptosis

namespace vipaka {
inline void scars_increment(zen::Byte *slot, int mask) {
  int nxt = (int)*slot + mask;
  *slot = (zen::Byte)citta_select(nxt > (int)zen::matrix::topology::VOID_FILLED,
                                   (int)zen::matrix::topology::VOID_FILLED, nxt);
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
