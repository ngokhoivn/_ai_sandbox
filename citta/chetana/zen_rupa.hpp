// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "citta/zen_algebra.hpp"
#include "zen_abi.h"   // Arch ABI SSOT — syscall numbers & raw asm
// ================================================================
// ZEN_RUPA.HPP — Cổ Chai Vật Chất Duy Nhất (TH-010 / TH-012 R5)
//
// MỌI nguyên tử trong Tủy Sống phải đi qua file này.
// TUYỆT ĐỐI CẤM include bất kỳ Header nào từ C++ Standard Library.
// Hệ thống F0 Tự Cung Tự Cấp 100%.
//
// Khi di chuyển sang kiến trúc 16-bit hoặc 32-bit,
// chỉ cần sửa file này — toàn bộ Lõi tự thích nghi.
// ================================================================

namespace zen {

    // ── Nguyên Tử Cơ Bản ──────────────────────────────────────
    using Byte    = unsigned char;   // Đơn vị nhỏ nhất của Xung Thần Kinh (1 byte)
    using Opcode  = unsigned char;   // Mã Phản Xạ (1 byte)
    using Locus   = unsigned char;   // Tọa Độ Bó Thần Kinh (Indriya)
    using Weight  = signed char;     // Trọng Lượng Cảm Xúc (có dấu)
    using Axis    = signed char;     // [Phase 8] Lực Căng Trục (signed: -127=Compression, 0=Cân Bằng, +127=Expansion)
    using JalaIdx = unsigned short;  // Chỉ mục Mạng lưới Đàn Tràng (16-bit)

    // ================================================================
    // ZEN::ARRAY — Mảng Tĩnh Tự Đúc (thay thế std::array)
    // Không phụ thuộc bất kỳ thư viện nào. Lõi F0 Tự Cung Tự Cấp.
    // ================================================================
    template <typename T, unsigned long N>
    struct Array {
        T data_[N];

        // [FIX-DD-03] Thêm bounds guard — không dùng exception (Zero-Stdlib)
        // Nếu lọt ra ngoài: clamp về phần tử cuối để tránh UB (Undefined Behavior)
        inline T& operator[](unsigned long i) {
            unsigned long idx_valid = citta_select_ull(i < N, i, N - 1);
            return data_[idx_valid];
        }
        inline const T& operator[](unsigned long i) const {
            unsigned long idx_valid = citta_select_ull(i < N, i, N - 1);
            return data_[idx_valid];
        }

        // Kích thước
        constexpr unsigned long size() const { return N; }

        // Con trỏ đầu/cuối (cho range-based for nếu cần)
        constexpr T* begin()             { return data_; }
        constexpr const T* begin() const { return data_; }
        constexpr T* end()               { return data_ + N; }
        constexpr const T* end()   const { return data_ + N; }
    };

    // ================================================================
    // POSIX SYSCALL — Delegates to zen_abi.h (Arch ABI SSOT)
    // Thin wrappers only — raw asm lives in zen_abi.h.
    // ================================================================
    namespace syscall {
        using pollfd = ::zen_pollfd;  // alias — ABI tương thích với caller cũ

        inline long read(int fd, void* buf, unsigned long n)
            { return (long)zen_abi_read(fd, buf, (zen_u64)n); }
        inline long write(int fd, const void* buf, unsigned long n)
            { return (long)zen_abi_write(fd, buf, (zen_u64)n); }
        inline int open(const char* path, int flags, int mode)
            { return zen_abi_open(path, flags, mode); }
        inline int close(int fd)
            { return zen_abi_close(fd); }
        inline int poll(pollfd* fds, unsigned long nfds, int timeout)
            { return zen_abi_poll((zen_pollfd*)fds, (zen_u64)nfds, timeout); }
        inline int fork()
            { return zen_abi_fork(); }
        inline int pipe(int pipefd[2])
            { return zen_abi_pipe(pipefd); }
        inline int dup2(int oldfd, int destfd)
            { return zen_abi_dup2(oldfd, destfd); }
        inline int wait4(int pid, int* st, int opts, void* ru)
            { return zen_abi_wait4(pid, st, opts, ru); }
        inline long pread64(int fd, void* buf, unsigned long n, long off)
            { return (long)zen_abi_pread64(fd, buf, (zen_u64)n, (zen_i64)off); }
        inline long pwrite64(int fd, const void* buf, unsigned long n, long off)
            { return (long)zen_abi_pwrite64(fd, buf, (zen_u64)n, (zen_i64)off); }
        inline long fcntl(int fd, int cmd, long arg)
            { return (long)zen_abi_fcntl(fd, cmd, (zen_i64)arg); }
        [[noreturn]] inline void exit(int code)
            { zen_abi_exit(code); }
    } // namespace syscall

    // ── Tiện ích nhả Pheromone ──────────
    inline void pheromone_emit(Byte b) {
        syscall::write(1, &b, 1);
    }
    
    inline void pheromone_emit_frame(const void* src, unsigned long size) {
        syscall::write(1, src, size);
    }

    inline void pheromone_ripple_down(int fd, const void* src, unsigned long size) {
        syscall::write(fd, src, size);
    }

    inline constexpr int NONBLOCK_FLAG = 2048;    // Thước ngắm Khung Xương Hệ Sinh Thái (Sống dựa vào config tĩnh)
    inline constexpr int WNOHANG = 1;
    
    inline int mandala_eeprom_fd = -1; // Sẽ được mở khi boot

    // [INV-A51-001] Hàm pure_itoa đã được di dời sang zen_algebra.hpp thành citta_itoa

    inline void eeprom_load_mandala(void* dest, unsigned long size) {
        int safe_fd = citta_select(mandala_eeprom_fd > 0, mandala_eeprom_fd, -1);
        syscall::pread64(safe_fd, dest, size, 0);
    }

    inline void eeprom_commit_mandala(const void* src, unsigned long size) {
        int safe_fd = citta_select(mandala_eeprom_fd > 0, mandala_eeprom_fd, -1);
        syscall::pwrite64(safe_fd, src, size, 0);
    }

} // namespace zen
