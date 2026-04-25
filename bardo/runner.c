/* runner.c — Citta viveka_gabhira() Probe v3
 * ============================================================
 * Dùng antara_setu.h làm SSOT cho toàn bộ syscall layer.
 * Không còn local asm — cùng pattern với zen_rupa.hpp.
 *
 * Build x86_64:   gcc runner.c -o runner_x86 -O2 -static-pie -I../../citta/chetana
 * Build aarch64:  $NDK/bin/aarch64-linux-android21-clang runner.c \
 *                   -o runner_arm64 -O2 -static-pie -I../../citta/chetana
 * Deploy Android: adb push runner_arm64 /data/local/tmp/runner
 *                 adb shell chmod +x /data/local/tmp/runner
 *                 adb shell /data/local/tmp/runner | python3 audit_runner.py
 *
 * Location: bardo/viveka_probe/ (boot-time hardware topology probe)
 * ============================================================ */

#include "antara_setu.h"

/* ─── Local type aliases (thin layer over zen_abi types) ─────────────── */
typedef zen_u64 u64;
typedef zen_u32 u32;
typedef zen_i32 i32;
typedef zen_i64 i64;
typedef zen_u8  u8;

/* ─── Invariants (NHÓM ĐỎ) ──────────────────────────────────────────── */
#define DRAWER_COUNT     6
#define DEPTH_MAX        7
#define N_SAMPLE         10000
#define BUDGET_NS_TOTAL  33000000ULL   /* 33ms = 1 frame @ 30Hz */

/* ─── Output helpers ─────────────────────────────────────────────────── */
static void zprint(const char* s) {
    u64 len = 0; while (s[len]) ++len;
    zen_abi_write(1, s, len);
}
static void zprint_u64(u64 v) {
    char buf[24]; i32 i = 22; buf[23] = '\n';
    buf[i] = '0'; i -= (v == 0);
    while (v > 0) { buf[i--] = (char)('0' + v % 10); v /= 10; }
    zen_abi_write(1, buf + i + 1, (u64)(23 - i));
}
static void zkv(const char* key_eq, u64 val) { zprint(key_eq); zprint_u64(val); }

/* ─── A47 safe div ───────────────────────────────────────────────────── */
static inline u64 safe_div64(u64 a, u64 b) { return a / (b + (b == 0)); }

/* ─── Clock ──────────────────────────────────────────────────────────── */
static inline u64 ns_now(void) {
    struct zen_timespec ts;
    zen_abi_clock_gettime(ZEN_CLOCK_MONOTONIC, &ts);
    return (u64)ts.tv_sec * 1000000000ULL + (u64)ts.tv_nsec;
}

/* ─── CPU topology probe ─────────────────────────────────────────────── */
static inline u32 probe_core_count(void) {
    zen_cpuset_t mask;
    u32 i, count = 0;
    for (i = 0; i < ZEN_CPU_SETSIZE; ++i) mask.bits[i] = 0;
    i32 ret = zen_abi_sched_getaffinity(0, ZEN_CPU_SETSIZE, &mask);
    u32 failed = (u32)((i32)(ret + (ret == 0)) <= 0);
    for (i = 0; i < ZEN_CPU_SETSIZE; ++i) {
        u8 byte = mask.bits[i];
        while (byte) { count += byte & 1; byte >>= 1; }
    }
    u32 safe_count = count + (count == 0);
    return (failed * 1) | ((!failed) * safe_count);
}

/* ─── sysfs cache reader ─────────────────────────────────────────────── */
static inline u64 read_sysfs_u64(const char* path) {
    char buf[32];
    i32 fd = zen_abi_open(path, ZEN_O_RDONLY, 0);
    u32 opened = (u32)((i32)(fd + (fd == 0)) > 0);
    i64 n = (i64)opened * zen_abi_read(fd, buf, 31);
    zen_abi_close(fd * (i32)opened);
    u64 val = 0; i32 i = 0;
    while (i < (i32)n && buf[i] >= '0' && buf[i] <= '9') {
        val = val * 10 + (u64)(buf[i] - '0'); ++i;
    }
    return val;
}

/* ─── GPU presence probe ─────────────────────────────────────────────── */
static inline u64 probe_gpu_present(void) {
    i32 fd_nv  = zen_abi_open("/dev/nvidiactl", ZEN_O_RDONLY, 0);
    u64 has_nv = (u64)((i32)(fd_nv + (fd_nv == 0)) > 0);
    zen_abi_close(fd_nv * (i32)has_nv);

    i32 fd_amd  = zen_abi_open("/dev/dri/renderD128", ZEN_O_RDONLY, 0);
    u64 has_amd = (u64)((i32)(fd_amd + (fd_amd == 0)) > 0);
    zen_abi_close(fd_amd * (i32)has_amd);

    return has_nv | has_amd;
}

/* ─── Mock cell tick (A41 branchless competition) ────────────────────── */
static void mock_cell_tick(volatile u32* cell, u32 idx) {
    u32 mask = -(u32)(idx < DRAWER_COUNT);
    *cell = (*cell & mask) | (idx & ~mask);
}

/* ─── Probe latency một tầng ─────────────────────────────────────────── */
static inline u64 probe_tier_ns(u32 fan_out) {
    u32 sfo = fan_out + (u32)(fan_out == 0);
    volatile u32 cell = 0;
    u64 t0 = ns_now();
    for (u32 i = 0; i < N_SAMPLE; ++i) mock_cell_tick(&cell, i % sfo);
    u64 t1 = ns_now();
    return (t1 - t0) / N_SAMPLE;
}

/* ─── Main ──────────────────────────────────────────────────────────── */
int main(void) {
    struct zen_sysinfo si;
    zen_abi_sysinfo(&si);

    zprint("PROBE_START=viveka_gabhira_v3\n");

    u64 free_ram_mb  = safe_div64((u64)si.freeram  * si.mem_unit, 1024ULL*1024ULL);
    u64 total_ram_mb = safe_div64((u64)si.totalram * si.mem_unit, 1024ULL*1024ULL);
    zkv("TOTAL_RAM_MB=", total_ram_mb);
    zkv("FREE_RAM_MB=",  free_ram_mb);

    u32 core_count = probe_core_count();
    zkv("CORE_COUNT=", (u64)core_count);

    u64 l1i = read_sysfs_u64("/sys/devices/system/cpu/cpu0/cache/index0/size");
    u64 l1d = read_sysfs_u64("/sys/devices/system/cpu/cpu0/cache/index1/size");
    u64 l2  = read_sysfs_u64("/sys/devices/system/cpu/cpu0/cache/index2/size");
    u64 l3  = read_sysfs_u64("/sys/devices/system/cpu/cpu0/cache/index3/size");
    zkv("L1I_CACHE_KB=", l1i);
    zkv("L1D_CACHE_KB=", l1d);
    zkv("L2_CACHE_KB=",  l2);
    zkv("L3_CACHE_KB=",  l3);

    zkv("HAS_GPU=", probe_gpu_present());

    zkv("BUDGET_PER_TIER_NS=", BUDGET_NS_TOTAL / DEPTH_MAX);

    u64 viable_depth = 0, active_cells = 0, tier_size = 1, fan_out = 2;
    u64 budget_per_tier = BUDGET_NS_TOTAL / DEPTH_MAX;

    for (u32 d = 0; d < DEPTH_MAX; ++d) {
        u64 lat   = probe_tier_ns((u32)fan_out);
        u64 slat  = lat + (lat == 0);
        u64 viable = (slat < budget_per_tier);
        u64 vmask  = -(i32)(u32)viable;

        active_cells = (active_cells & ~vmask) | ((active_cells + tier_size) & vmask);
        viable_depth = (viable_depth  & ~vmask) | ((u64)(d + 1) & vmask);

        zprint("TIER_"); zprint_u64(d);
        zkv("  LAT_NS=",  lat);
        zkv("  FAN_OUT=", fan_out);
        zkv("  VIABLE=",  viable);

        tier_size *= 10;
        u64 less = (fan_out < 10);
        fan_out = (fan_out + 1) * less + 10 * (!less);
    }

    zkv("VIABLE_DEPTH=",  viable_depth);
    zkv("ACTIVE_CELLS=",  active_cells);

    u64 sfo64 = 10 + (u64)(10 == 0);
    u64 epoch_thr = safe_div64(active_cells * (sfo64 - DRAWER_COUNT), sfo64);
    zkv("EPOCH_THRESHOLD=", epoch_thr);

    zprint("PROBE_END=OK\n");
    zen_abi_exit(0);
    return 0;
}
