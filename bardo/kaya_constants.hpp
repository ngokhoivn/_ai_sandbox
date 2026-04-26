// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#ifndef KAYA_CONSTANTS_HPP
#define KAYA_CONSTANTS_HPP

// AXIOM 22: CORE PURITY (NO POSIX, NO STDLIB). TỰ ĐỊNH NGHĨA KHÔNG GIAN SỐ
// Tuyệt đối cấm khai báo typedef phân tán. Toàn bộ hội tụ tại đây.
typedef signed char int8_t;
typedef short int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned long size_t;

typedef long intptr_t;
typedef unsigned long uintptr_t;

#ifndef __cplusplus
typedef int32_t bool;
#define true 1
#define false 0
#endif

// ============================================================================
// TRỤ CỘT 1: SSOT HẰNG SỐ KHÔNG GIAN (THE SPATIAL CONSTANTS)
// ============================================================================
// AXIOM 43: TOPO-ENTROPY DOCTRINE (KHÔNG CẤU HÌNH ĐỘNG, MỌI KÍCH THƯỚC LÀ TĨNH)
// Lưu ý: Tuyệt đối CẤM chứa Logic/Macro tính toán tại đây. Chỉ định nghĩa hằng số.

// --- 1. CHIỀU KÍCH TENSOR (TENSOR DIMENSIONS) ---
#define KARMA_MAX_DIMS           4
#define KARMA_MAX_PARAMS         2048
#define KARMA_MAX_SRC            10
#define KARMA_MAX_OP_PARAMS      64

// --- 2. CHIỀU KÍCH ĐỒ THỊ (GRAPH DIMENSIONS) ---
#define KARMA_DEFAULT_GRAPH_SIZE 2048
#define KARMA_MAX_NODES          4096
#define KARMA_MAX_CONTEXTS       64
#define KARMA_MAX_TENSORS        256

// --- 3. BỘ NHỚ VÀ TIẾN TRÌNH (MEMORY & THREADS) ---
#define KARMA_MEM_ALIGN          16
#define KARMA_MAX_N_THREADS      512
#define KARMA_DEFAULT_N_THREADS  4
#define KARMA_N_TASKS_MAX        (-1)

// --- 4. HẰNG SỐ TOÁN HỌC TĨNH (FIXED-POINT Q16.16) ---
#define KARMA_Q16_ONE            65536
#define KARMA_Q16_HALF           32768
#define KARMA_PI                 205887 // approx 3.14159265 * 65536
#define KARMA_TWO_PI             411775

// --- 5. HỆ THỐNG TRUYỀN ĐỘNG (MOTOR CONSTANTS) ---
#define MAX_MOTORS               4

// --- 6. MÃ LỖI VÀ ĐỊNH DANH (ERROR CODES & MAGIC) ---
#define KARMA_EXIT_SUCCESS       0
#define KARMA_EXIT_ABORTED       1
#define KARMA_FILE_MAGIC         0x67676d6c // "karma"
#define KARMA_FILE_VERSION       2
#define KARMA_HASHSET_FULL             ((size_t)-1)
#define KARMA_HASHSET_ALREADY_EXISTS   ((size_t)-2)
#define KARMA_MAX_PROBE          16

// --- 7. CÔNG TẮC GỠ LỖI (DEBUGGING) ---
#define KARMA_DEBUG              0

// --- 8. PHÂN KHU THÍNH GIÁC (SROTA CONSTANTS) ---
#define SROTA_N_FFT              400
#define SROTA_SAMPLE_RATE        16000
#define SROTA_HOP_LENGTH         160

// --- 9. PHÂN KHU THỊ GIÁC (CAKKHU CONSTANTS) ---
#define CAKSU_ARENA_MEMORY_LIMIT 100000000 // 100 MB

// --- 10. PHÂN KHU KHUNG XƯƠNG NGHIỆP LỰC (KAMMA / PRATITYA CONSTANTS) ---
#define MAX_HETU_INPUTS          8
#define MAX_PHALA_OUTPUTS        4
#define MAX_VIKALPA_TENSORS      1000
#define MAX_SANKHARA_OPERATORS   500
#define KAYA_FATAL_OOM           1
#define KAYA_MAHABHUTA_SIZE      (50 * 1024 * 1024) // 50 Megabytes cho Tứ Đại

// --- 11. HỆ CƠ BẮP VÀ THANH QUẢN (MOTOR & VACA CONSTANTS) ---
#define PROTOCOL_SPEED           80
#define SYNC_0                   0x5a
#define SYNC_1                   0x6b
#define VACA_CTRL_MAX            16
#define VACA_PCM_MAX             128

// --- 12. CỖ MÁY HUẤN LUYỆN (RUNNER CONSTANTS) ---
#define DRAWER_COUNT             6
#define DEPTH_MAX                7
#define N_SAMPLE                 10000
#define BUDGET_NS_TOTAL          33000000ULL

// --- 13. POLYFILL HỆ ĐIỀU HÀNH (OS STUBS) ---
#ifndef _TIMESPEC_DEFINED
#define _TIMESPEC_DEFINED
struct timespec { int tv_sec; int tv_nsec; };
#endif

#endif // KAYA_CONSTANTS_HPP
