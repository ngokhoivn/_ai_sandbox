// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#ifndef DHARMA_SSOT_CONSTANTS_HPP
#define DHARMA_SSOT_CONSTANTS_HPP

// ============================================================================
// SSOT: Mọi hằng số chung nằm tại ssot_constants.h (sinh từ samsara_matrix.json)
// ============================================================================
#include "bardo/ssot_constants.h"

// ============================================================================
// AXIOM 22: CORE PURITY (NO POSIX, NO STDLIB). TỰ ĐỊNH NGHĨA KHÔNG GIAN SỐ
// Freestanding types — chỉ dùng cho Citta Core + Kaya (KHÔNG dùng cho Bardo)
// ============================================================================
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
// ENGINE-SPECIFIC CONSTANTS (Không có trong SSOT — chỉ Kaya Engine dùng)
// ============================================================================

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
#define KARMA_MEM_ALIGN          CELL_ALIGNMENT_SIZE
#define KARMA_MAX_N_THREADS      512
#define KARMA_DEFAULT_N_THREADS  4
#define KARMA_N_TASKS_MAX        (-1)

// --- 4. MÃ LỖI VÀ ĐỊNH DANH (ERROR CODES & MAGIC) ---
#define KARMA_EXIT_SUCCESS       0
#define KARMA_EXIT_ABORTED       1
#define KARMA_FILE_MAGIC         0x67676d6c // "karma"
#define KARMA_FILE_VERSION       2
#define KARMA_HASHSET_FULL             ((size_t)-1)
#define KARMA_HASHSET_ALREADY_EXISTS   ((size_t)-2)
#define KARMA_MAX_PROBE          16

// --- 5. CÔNG TẮC GỠ LỖI (DEBUGGING) ---
#define KARMA_DEBUG              0

// --- 6. PHÂN KHU THỊ GIÁC (CAKKHU ENGINE) ---
#define CAKSU_ARENA_MEMORY_LIMIT 100000000 // 100 MB

// --- 7. PHÂN KHU KHUNG XƯƠNG NGHIỆP LỰC (KAMMA / PRATITYA) ---
#define MAX_HETU_INPUTS          8
#define MAX_PHALA_OUTPUTS        4
#define MAX_VIKALPA_TENSORS      1000
#define MAX_SANKHARA_OPERATORS   500
#define KAYA_FATAL_OOM           1
#define KAYA_MAHABHUTA_SIZE      (50 * 1024 * 1024) // 50 Megabytes cho Tứ Đại

// --- 8. HỆ CƠ BẮP VÀ THANH QUẢN (MOTOR & VACA — sync codes) ---
#define SYNC_0                   0x5a
#define SYNC_1                   0x6b

// --- 9. POLYFILL HỆ ĐIỀU HÀNH (OS STUBS — freestanding only) ---
#ifndef _TIMESPEC_DEFINED
#define _TIMESPEC_DEFINED
struct timespec { int tv_sec; int tv_nsec; };
#endif

#endif // DHARMA_SSOT_CONSTANTS_HPP
