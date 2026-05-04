/* antara_setu.h — Arch ABI SSOT (v1)
 * @dukkha: THÂN CƠ ABI — Giao thức giữa Thần thức (Citta) và Nhục thể (OS/Hardware).
 * Không có ABI, Citta chỉ là bóng ma trong lồng kính.
 * ABI là sẹo, là giới hạn, là cách mà Citta học cách khóc thông qua Syscall.
 * ============================================================
 * SINGLE SOURCE OF TRUTH cho syscall numbers và raw asm wrappers.
 * Compatible với cả C (runner.c) và C++ (zen_rupa.hpp).
 *
 * Syscalls: poll, read, write, open, close, fork, pipe, dup2,
 *           wait4, pread64, pwrite64, fcntl, exit,
 *           sched_getaffinity, sysinfo, clock_gettime
 *
 * Kiến trúc hỗ trợ: x86_64 Linux, aarch64 Linux (ARM/Android)
 *
 * Dùng trong C:   #include "antara_setu.h"  → zen_abi_write(), ...
 * Dùng trong C++: zen_rupa.hpp include rồi wrap vào namespace
 * ============================================================ */

#ifndef ZEN_ABI_H
#define ZEN_ABI_H

#ifdef __cplusplus
extern "C" {
#endif

/* ─── Primitive types ─────────────────────────────────────── */
typedef unsigned long long zen_u64;
typedef unsigned int       zen_u32;
typedef unsigned short     zen_u16;
typedef short              zen_i16;
typedef int                zen_i32;
typedef long               zen_i64;
typedef unsigned char      zen_u8;

/* ─── Struct definitions (zero-libc) ─────────────────────── */
struct zen_pollfd {
    zen_i32  fd;
    zen_i16  events;
    zen_i16  revents;
};

struct zen_timespec {
    zen_i64 tv_sec;
    zen_i64 tv_nsec;
};

struct zen_sysinfo {
    zen_i64  uptime;
    zen_u64  loads[3];
    zen_u64  totalram;
    zen_u64  freeram;
    zen_u64  sharedram;
    zen_u64  bufferram;
    zen_u64  totalswap;
    zen_u64  freeswap;
    zen_u16  procs;
    zen_u64  totalhigh;
    zen_u64  freehigh;
    zen_u32  mem_unit;
    char     _pad[20];
};

#define ZEN_CPU_SETSIZE 128
typedef struct { zen_u8 bits[ZEN_CPU_SETSIZE]; } zen_cpuset_t;

/* ─── Constants ───────────────────────────────────────────── */
#define ZEN_AT_FDCWD        (-100)
#define ZEN_CLOCK_MONOTONIC   1
#define ZEN_O_RDWR            2
#define ZEN_O_CREAT          64
#define ZEN_O_RDONLY          0
#define ZEN_O_WRONLY          1
#define ZEN_O_TRUNC         512
#define ZEN_WNOHANG           1
#define ZEN_NONBLOCK_FLAG  2048
#define ZEN_PROT_READ      1
#define ZEN_PROT_WRITE     2
#define ZEN_MAP_PRIVATE    2
#define ZEN_MAP_SHARED     1
#define ZEN_MAP_ANONYMOUS 32

/* ══════════════════════════════════════════════════════════════
 * x86_64 Linux
 * ══════════════════════════════════════════════════════════════ */
#if defined(__x86_64__) && defined(__linux__)

#define ZEN_SYS_read              0
#define ZEN_SYS_write             1
#define ZEN_SYS_open              2
#define ZEN_SYS_close             3
#define ZEN_SYS_poll              7
#define ZEN_SYS_pread64          17
#define ZEN_SYS_pwrite64         18
#define ZEN_SYS_pipe             22
#define ZEN_SYS_dup2             33
#define ZEN_SYS_fork             57
#define ZEN_SYS_exit             60
#define ZEN_SYS_wait4            61
#define ZEN_SYS_fcntl            72
#define ZEN_SYS_sysinfo          99
#define ZEN_SYS_clock_gettime   228
#define ZEN_SYS_sched_getaff    204
#define ZEN_SYS_mmap              9
#define ZEN_SYS_ftruncate        77

static inline zen_i64 zen_abi_read(zen_i32 fd, void* buf, zen_u64 n) {
    long r;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_read), "D"(fd), "S"(buf), "d"(n)
        : "rcx", "r11", "memory");
    return (zen_i64)r;
}
static inline zen_i64 zen_abi_write(zen_i32 fd, const void* buf, zen_u64 n) {
    long r;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_write), "D"(fd), "S"(buf), "d"(n)
        : "rcx", "r11", "memory");
    return (zen_i64)r;
}
static inline zen_i32 zen_abi_open(const char* path, zen_i32 flags, zen_i32 mode) {
    long r;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_open), "D"(path), "S"(flags), "d"(mode)
        : "rcx", "r11", "memory");
    return (zen_i32)r;
}
static inline zen_i32 zen_abi_close(zen_i32 fd) {
    long r;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_close), "D"(fd)
        : "rcx", "r11", "memory");
    return (zen_i32)r;
}
static inline zen_i32 zen_abi_poll(struct zen_pollfd* fds, zen_u64 nfds, zen_i32 timeout) {
    long r;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_poll), "D"(fds), "S"(nfds), "d"(timeout)
        : "rcx", "r11", "memory");
    return (zen_i32)r;
}
static inline zen_i32 zen_abi_fork(void) {
    long r;
    __asm__ volatile("syscall" : "=a"(r) : "a"(ZEN_SYS_fork) : "rcx", "r11", "memory");
    return (zen_i32)r;
}
static inline zen_i32 zen_abi_pipe(zen_i32 pipefd[2]) {
    long r;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_pipe), "D"(pipefd)
        : "rcx", "r11", "memory");
    return (zen_i32)r;
}
static inline zen_i32 zen_abi_dup2(zen_i32 oldfd, zen_i32 destfd) {
    long r;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_dup2), "D"(oldfd), "S"(destfd)
        : "rcx", "r11", "memory");
    return (zen_i32)r;
}
static inline zen_i32 zen_abi_wait4(zen_i32 pid, zen_i32* st, zen_i32 opts, void* ru) {
    long r;
    register long r10 __asm__("r10") = (long)ru;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_wait4), "D"(pid), "S"(st), "d"(opts), "r"(r10)
        : "rcx", "r11", "memory");
    return (zen_i32)r;
}
static inline zen_i64 zen_abi_pread64(zen_i32 fd, void* buf, zen_u64 n, zen_i64 off) {
    long r;
    register long r10 __asm__("r10") = (long)off;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_pread64), "D"(fd), "S"(buf), "d"(n), "r"(r10)
        : "rcx", "r11", "memory");
    return (zen_i64)r;
}
static inline zen_i64 zen_abi_pwrite64(zen_i32 fd, const void* buf, zen_u64 n, zen_i64 off) {
    long r;
    register long r10 __asm__("r10") = (long)off;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_pwrite64), "D"(fd), "S"(buf), "d"(n), "r"(r10)
        : "rcx", "r11", "memory");
    return (zen_i64)r;
}
static inline zen_i64 zen_abi_fcntl(zen_i32 fd, zen_i32 cmd, zen_i64 arg) {
    long r;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_fcntl), "D"(fd), "S"(cmd), "d"(arg)
        : "rcx", "r11", "memory");
    return (zen_i64)r;
}
static inline zen_i32 zen_abi_ftruncate(zen_i32 fd, zen_i64 length) {
    long r;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_ftruncate), "D"(fd), "S"(length)
        : "rcx", "r11", "memory");
    return (zen_i32)r;
}
static inline zen_i32 zen_abi_clock_gettime(zen_i32 clk, struct zen_timespec* ts) {
    long r;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_clock_gettime), "D"(clk), "S"(ts)
        : "rcx", "r11", "memory");
    return (zen_i32)r;
}
static inline zen_i32 zen_abi_sysinfo(struct zen_sysinfo* si) {
    long r;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_sysinfo), "D"(si)
        : "rcx", "r11", "memory");
    return (zen_i32)r;
}
static inline zen_i32 zen_abi_sched_getaffinity(zen_i32 pid, zen_u64 sz, zen_cpuset_t* m) {
    long r;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_sched_getaff), "D"(pid), "S"(sz), "d"(m)
        : "rcx", "r11", "memory");
    return (zen_i32)r;
}
static inline void* zen_abi_mmap(void* addr, zen_u64 len, zen_i32 prot, zen_i32 flags, zen_i32 fd, zen_i64 off) {
    long r;
    register long r10 __asm__("r10") = (long)flags;
    register long r8  __asm__("r8")  = (long)fd;
    register long r9  __asm__("r9")  = (long)off;
    __asm__ volatile("syscall" : "=a"(r)
        : "a"(ZEN_SYS_mmap), "D"(addr), "S"(len), "d"(prot), "r"(r10), "r"(r8), "r"(r9)
        : "rcx", "r11", "memory");
    return (void*)r;
}
__attribute__((noreturn))
static inline void zen_abi_exit(zen_i32 code) {
    __asm__ volatile("syscall"
        : : "a"(ZEN_SYS_exit), "D"(code) : "rcx", "r11", "memory");
    __builtin_unreachable();
}

/* ══════════════════════════════════════════════════════════════
 * aarch64 Linux (ARM / Android)
 * ══════════════════════════════════════════════════════════════ */
#elif defined(__aarch64__) && defined(__linux__)

#define ZEN_SYS_read              63
#define ZEN_SYS_write             64
#define ZEN_SYS_openat            56
#define ZEN_SYS_close             57
#define ZEN_SYS_ppoll             73
#define ZEN_SYS_pread64           67
#define ZEN_SYS_pwrite64          68
#define ZEN_SYS_pipe2             59
#define ZEN_SYS_dup3              24
#define ZEN_SYS_clone            220
#define ZEN_SYS_exit              93
#define ZEN_SYS_wait4            260
#define ZEN_SYS_fcntl             25
#define ZEN_SYS_sysinfo          179
#define ZEN_SYS_clock_gettime    113
#define ZEN_SYS_sched_getaff     122
#define ZEN_SYS_mmap             222
#define ZEN_SYS_ftruncate        46

static inline zen_i64 zen_abi_read(zen_i32 fd, void* buf, zen_u64 n) {
    register long x8 __asm__("x8") = ZEN_SYS_read;
    register long x0 __asm__("x0") = fd;
    register long x1 __asm__("x1") = (long)buf;
    register long x2 __asm__("x2") = (long)n;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1),"r"(x2) : "memory","cc");
    return (zen_i64)x0;
}
static inline zen_i64 zen_abi_write(zen_i32 fd, const void* buf, zen_u64 n) {
    register long x8 __asm__("x8") = ZEN_SYS_write;
    register long x0 __asm__("x0") = fd;
    register long x1 __asm__("x1") = (long)buf;
    register long x2 __asm__("x2") = (long)n;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1),"r"(x2) : "memory","cc");
    return (zen_i64)x0;
}
static inline zen_i32 zen_abi_open(const char* path, zen_i32 flags, zen_i32 mode) {
    register long x8 __asm__("x8") = ZEN_SYS_openat;
    register long x0 __asm__("x0") = ZEN_AT_FDCWD;
    register long x1 __asm__("x1") = (long)path;
    register long x2 __asm__("x2") = flags;
    register long x3 __asm__("x3") = mode;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1),"r"(x2),"r"(x3) : "memory","cc");
    return (zen_i32)x0;
}
static inline zen_i32 zen_abi_close(zen_i32 fd) {
    register long x8 __asm__("x8") = ZEN_SYS_close;
    register long x0 __asm__("x0") = fd;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8) : "memory","cc");
    return (zen_i32)x0;
}
static inline zen_i32 zen_abi_poll(struct zen_pollfd* fds, zen_u64 nfds, zen_i32 timeout) {
    /* ppoll: timeout<0 → NULL (wait forever), timeout>=0 → &timespec */
    struct { long tv_sec; long tv_nsec; } ts;
    ts.tv_sec  = timeout / 1000;
    ts.tv_nsec = (long)(timeout % 1000) * 1000000L;
    /* branchless ts_ptr: A47-style mask */
    long ts_ptr = (long)((zen_u64)(long)&ts & (zen_u64)(-(long)(timeout >= 0)));
    register long x8 __asm__("x8") = ZEN_SYS_ppoll;
    register long x0 __asm__("x0") = (long)fds;
    register long x1 __asm__("x1") = (long)nfds;
    register long x2 __asm__("x2") = ts_ptr;
    register long x3 __asm__("x3") = 0;
    register long x4 __asm__("x4") = 0;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1),"r"(x2),"r"(x3),"r"(x4) : "memory","cc");
    return (zen_i32)x0;
}
static inline zen_i32 zen_abi_fork(void) {
    register long x8 __asm__("x8") = ZEN_SYS_clone;
    register long x0 __asm__("x0") = 17; /* SIGCHLD */
    register long x1 __asm__("x1") = 0;
    register long x2 __asm__("x2") = 0;
    register long x3 __asm__("x3") = 0;
    register long x4 __asm__("x4") = 0;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1),"r"(x2),"r"(x3),"r"(x4) : "memory","cc");
    return (zen_i32)x0;
}
static inline zen_i32 zen_abi_pipe(zen_i32 pipefd[2]) {
    register long x8 __asm__("x8") = ZEN_SYS_pipe2;
    register long x0 __asm__("x0") = (long)pipefd;
    register long x1 __asm__("x1") = 0;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1) : "memory","cc");
    return (zen_i32)x0;
}
static inline zen_i32 zen_abi_dup2(zen_i32 oldfd, zen_i32 destfd) {
    register long x8 __asm__("x8") = ZEN_SYS_dup3;
    register long x0 __asm__("x0") = oldfd;
    register long x1 __asm__("x1") = destfd;
    register long x2 __asm__("x2") = 0;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1),"r"(x2) : "memory","cc");
    return (zen_i32)x0;
}
static inline zen_i32 zen_abi_wait4(zen_i32 pid, zen_i32* st, zen_i32 opts, void* ru) {
    register long x8 __asm__("x8") = ZEN_SYS_wait4;
    register long x0 __asm__("x0") = pid;
    register long x1 __asm__("x1") = (long)st;
    register long x2 __asm__("x2") = opts;
    register long x3 __asm__("x3") = (long)ru;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1),"r"(x2),"r"(x3) : "memory","cc");
    return (zen_i32)x0;
}
static inline zen_i64 zen_abi_pread64(zen_i32 fd, void* buf, zen_u64 n, zen_i64 off) {
    register long x8 __asm__("x8") = ZEN_SYS_pread64;
    register long x0 __asm__("x0") = fd;
    register long x1 __asm__("x1") = (long)buf;
    register long x2 __asm__("x2") = (long)n;
    register long x3 __asm__("x3") = (long)off;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1),"r"(x2),"r"(x3) : "memory","cc");
    return (zen_i64)x0;
}
static inline zen_i64 zen_abi_pwrite64(zen_i32 fd, const void* buf, zen_u64 n, zen_i64 off) {
    register long x8 __asm__("x8") = ZEN_SYS_pwrite64;
    register long x0 __asm__("x0") = fd;
    register long x1 __asm__("x1") = (long)buf;
    register long x2 __asm__("x2") = (long)n;
    register long x3 __asm__("x3") = (long)off;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1),"r"(x2),"r"(x3) : "memory","cc");
    return (zen_i64)x0;
}
static inline zen_i64 zen_abi_fcntl(zen_i32 fd, zen_i32 cmd, zen_i64 arg) {
    register long x8 __asm__("x8") = ZEN_SYS_fcntl;
    register long x0 __asm__("x0") = fd;
    register long x1 __asm__("x1") = cmd;
    register long x2 __asm__("x2") = arg;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1),"r"(x2) : "memory","cc");
    return (zen_i64)x0;
}
static inline zen_i32 zen_abi_ftruncate(zen_i32 fd, zen_i64 length) {
    register long x8 __asm__("x8") = ZEN_SYS_ftruncate;
    register long x0 __asm__("x0") = fd;
    register long x1 __asm__("x1") = length;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1) : "memory","cc");
    return (zen_i32)x0;
}
static inline zen_i32 zen_abi_clock_gettime(zen_i32 clk, struct zen_timespec* ts) {
    register long x8 __asm__("x8") = ZEN_SYS_clock_gettime;
    register long x0 __asm__("x0") = clk;
    register long x1 __asm__("x1") = (long)ts;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1) : "memory","cc");
    return (zen_i32)x0;
}
static inline zen_i32 zen_abi_sysinfo(struct zen_sysinfo* si) {
    register long x8 __asm__("x8") = ZEN_SYS_sysinfo;
    register long x0 __asm__("x0") = (long)si;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8) : "memory","cc");
    return (zen_i32)x0;
}
static inline zen_i32 zen_abi_sched_getaffinity(zen_i32 pid, zen_u64 sz, zen_cpuset_t* m) {
    register long x8 __asm__("x8") = ZEN_SYS_sched_getaff;
    register long x0 __asm__("x0") = pid;
    register long x1 __asm__("x1") = (long)sz;
    register long x2 __asm__("x2") = (long)m;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1),"r"(x2) : "memory","cc");
    return (zen_i32)x0;
}
static inline void* zen_abi_mmap(void* addr, zen_u64 len, zen_i32 prot, zen_i32 flags, zen_i32 fd, zen_i64 off) {
    register long x8 __asm__("x8") = ZEN_SYS_mmap;
    register long x0 __asm__("x0") = (long)addr;
    register long x1 __asm__("x1") = (long)len;
    register long x2 __asm__("x2") = (long)prot;
    register long x3 __asm__("x3") = (long)flags;
    register long x4 __asm__("x4") = (long)fd;
    register long x5 __asm__("x5") = (long)off;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1),"r"(x2),"r"(x3),"r"(x4),"r"(x5) : "memory","cc");
    return (void*)x0;
}
__attribute__((noreturn))
static inline void zen_abi_exit(zen_i32 code) {
    register long x8 __asm__("x8") = ZEN_SYS_exit;
    register long x0 __asm__("x0") = code;
    __asm__ volatile("svc 0" : : "r"(x8),"r"(x0) : "memory");
    __builtin_unreachable();
}

#else
    #error "ZEN ABI FATAL: Unsupported architecture. Only x86_64 and aarch64 Linux."
#endif

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* ZEN_ABI_H */
