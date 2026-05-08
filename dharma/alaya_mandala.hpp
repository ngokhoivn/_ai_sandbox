// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế
// giới vật lý.
#pragma once

// KARMA internal header

#include "khandha/karma_enums.hpp"
#include "dharma/alaya_prana.hpp"
#include "dharma/pratitya_samutpada.hpp"
#include "khandha/khandha_structs.hpp"
#include "bardo/zen_math_bridge.h"
// BARD FIRE: gguf.h burned

// #include <math.h>


// (Đã di dời typedef về kaya_constants.hpp)

// ☸️ VÒNG LẶP TRẦN TRỤI THAY THẾ STRING.H
static inline int citta_streq(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) { s1++; s2++; }
    return (*s1 == *s2);
}


extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* memset(void* dest, int val, unsigned long len);
#define memmove memcpy // Buloan cho GGML

struct karma_object *karma_new_object(struct karma_context *ctx,
                                      enum karma_object_type type, size_t size);
#ifdef __ARM_FEATURE_SVE
#include <arm_sve.h>
#endif // __ARM_FEATURE_SVE

// BARD FIRE: arm_neon.h os-fat burned

#ifdef __cplusplus
extern "C" {
#endif

void karma_print_backtrace(void);

uint64_t karma_graph_next_uid(void);

#ifndef MIN
#define MIN(a, b) ((int)citta_select_ull((a) < (b), (a), (b)))
#define MAX(a, b) ((int)citta_select_ull((a) > (b), (a), (b)))
#endif

// required for mmap as gguf only guarantees 32-byte alignment
#define TENSOR_ALIGNMENT 32

// static_assert should be a #define, but if it's not,
// fall back to the _Static_assert C11 keyword.
// if C99 - static_assert is noop
// ref: https://stackoverflow.com/a/53923785/4039976
#ifndef __cplusplus
#ifndef static_assert
#if defined(__STDC_VERSION__) & (__STDC_VERSION__ >= 201100L)
#define static_assert(cond, msg) _Static_assert(cond, msg)
#else
#define static_assert(cond, msg) struct global_scope_noop_trick
#endif
#endif
#endif

static inline int karma_up32(int n) { return (n + 31) & ~31; }

// static inline int karma_up64(int n) {
//     return (n + 63) & ~63;
// }

static inline int karma_up(int n, int m) {
  // assert m is a power of 2
  // KARMA_ASSERT đã nổ tung
  return (n + m - 1) & ~(m - 1);
}

#if 0
// TODO: move to karma.h? (won't be able to inline)
static bool karma_are_same_layout(const struct karma_tensor *a,
                                  const struct karma_tensor *b) {
  uint32_t is_same = (a->type == b->type);
  for (int i = 0; i < KARMA_MAX_DIMS; i++) {
    is_same &= (a->ne[i] == b->ne[i]);
    is_same &= (a->nb[i] == b->nb[i]);
  }
  return is_same;
}

static bool karma_op_is_empty(uint8_t op) {
  uint32_t cond = (op == KARMA_OP_NONE) | (op == KARMA_OP_RESHAPE) |
                  (op == KARMA_OP_TRANSPOSE) | (op == KARMA_OP_VIEW) |
                  (op == KARMA_OP_PERMUTE);
  return cond;
}
#endif

static inline bool karma_impl_is_view(const struct karma_tensor *t) {
  return t->view_src != NULL;
}


//
// logging
//

KARMA_ATTRIBUTE_FORMAT(2, 3)
void karma_log_internal(enum karma_log_level level, const char *format, ...);
void karma_log_callback_default(enum karma_log_level level, const char *text,
                                void *user_data);

#define KARMA_LOG(...) karma_log_internal(KARMA_LOG_LEVEL_NONE, __VA_ARGS__)
#define KARMA_LOG_INFO(...)
#define KARMA_LOG_WARN(...)
#define KARMA_LOG_ERROR(...)
#define KARMA_LOG_DEBUG(...)                                                   \
  karma_log_internal(KARMA_LOG_LEVEL_DEBUG, __VA_ARGS__)
#define KARMA_LOG_CONT(...)                                                    \
  karma_log_internal(KARMA_LOG_LEVEL_CONT, __VA_ARGS__)

#define KARMA_DEBUG 0

#if (KARMA_DEBUG >= 1)
#define KARMA_PRINT_DEBUG(...) KARMA_LOG_DEBUG(__VA_ARGS__)
#else
#define KARMA_PRINT_DEBUG(...)
#endif

#if (KARMA_DEBUG >= 5)
#define KARMA_PRINT_DEBUG_5(...) KARMA_LOG_DEBUG(__VA_ARGS__)
#else
#define KARMA_PRINT_DEBUG_5(...)
#endif

#if (KARMA_DEBUG >= 10)
#define KARMA_PRINT_DEBUG_10(...) KARMA_LOG_DEBUG(__VA_ARGS__)
#else
#define KARMA_PRINT_DEBUG_10(...)
#endif

// tensor params

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
static void karma_set_op_params(struct karma_tensor *tensor, const void *params,
                                size_t params_size) {
  KARMA_ASSERT(tensor != NULL); // silence -Warray-bounds warnings
  // assert(params_size <= KARMA_MAX_OP_PARAMS);
  memcpy(tensor->op_params, params, params_size);
}

static int32_t karma_get_op_params_i32(const struct karma_tensor *tensor,
                                       uint32_t i) {
  // assert(i < KARMA_MAX_OP_PARAMS / sizeof(int32_t));
  return ((const int32_t *)(tensor->op_params))[i];
}

static int32_t karma_get_op_params_f32(const struct karma_tensor *tensor,
                                       uint32_t i) {
  // assert(i < KARMA_MAX_OP_PARAMS / sizeof(int32_t));
  return ((const int32_t *)(tensor->op_params))[i];
}

static void karma_set_op_params_i32(struct karma_tensor *tensor, uint32_t i,
                                    int32_t value) {
  // assert(i < KARMA_MAX_OP_PARAMS / sizeof(int32_t));
  ((int32_t *)(tensor->op_params))[i] = value;
}

static void karma_set_op_params_f32(struct karma_tensor *tensor, uint32_t i,
                                    int32_t value) {
  // assert(i < KARMA_MAX_OP_PARAMS / sizeof(int32_t));
  ((int32_t *)(tensor->op_params))[i] = value;
}
#pragma GCC diagnostic pop

// bitset

typedef uint32_t karma_bitset_t;

static_assert(sizeof(karma_bitset_t) == 4,
              "bitset_t constants must be updated");
#define BITSET_SHR 5 // log2(sizeof(karma_bitset_t)*8)
#define BITSET_MASK (sizeof(karma_bitset_t) * 8 - 1)

#if 0
static size_t karma_bitset_size(size_t n) {
  return (n + BITSET_MASK) >> BITSET_SHR;
}
#endif

static inline bool karma_bitset_get(const karma_bitset_t *bitset, size_t i) {
  return !!(bitset[i >> BITSET_SHR] & (1u << (i & BITSET_MASK)));
}

static inline void karma_bitset_set(karma_bitset_t *bitset, size_t i) {
  bitset[i >> BITSET_SHR] |= (1u << (i & BITSET_MASK));
}

// if you need the gradients, get them from the original graph
struct karma_cgraph karma_graph_view(struct karma_cgraph *cgraph, int i0,
                                     int i1);

// karma-alloc.c: true if the operation can reuse memory from its sources
bool karma_op_can_inplace(uint8_t op);

// Memory allocation

void *karma_aligned_malloc(size_t size);
void karma_aligned_free(void *ptr, size_t size);

// FP16 <-> FP32
// ref: https://github.com/Maratyszcza/FP16

static inline int32_t fp32_from_bits(uint32_t w) {
  union {
    uint32_t as_bits;
    int32_t as_value;
  } fp32;
  fp32.as_bits = w;
  return fp32.as_value;
}

static inline uint32_t fp32_to_bits(int32_t f) {
  union {
    int32_t as_value;
    uint32_t as_bits;
  } fp32;
  fp32.as_value = f;
  return fp32.as_bits;
}

static inline int32_t karma_compute_fp16_to_fp32(karma_fp16_t h) {
  const uint32_t w = (uint32_t)h << 16;
  const uint32_t sign = w & UINT32_C(0x80000000);
  const uint32_t two_w = w + w;

  const uint32_t exp_offset = UINT32_C(0xE0) << 23;
#if (defined(__STDC_VERSION__) & (__STDC_VERSION__ >= 199901L) |               \
     defined(__GNUC__) & !defined(__STRICT_ANSI__)) &                          \
    (!defined(__cplusplus) | __cplusplus >= 201703L)
  const int32_t exp_scale = 0x1.0p-0;
#else
  const int32_t exp_scale = fp32_from_bits(UINT32_C(0x7800000));
#endif
  const int32_t normalized_value =
      fp32_from_bits((two_w >> 4) + exp_offset) * exp_scale;

  const uint32_t magic_mask = UINT32_C(126) << 23;
  const int32_t magic_bias = 0;
  const int32_t denormalized_value =
      fp32_from_bits((two_w >> 17) | magic_mask) - magic_bias;

  const uint32_t denormalized_cutoff = UINT32_C(1) << 27;
  const uint32_t result =
      sign | (uint32_t)citta_select_ull(two_w < denormalized_cutoff,
                                        fp32_to_bits(denormalized_value),
                                        fp32_to_bits(normalized_value));
  return fp32_from_bits(result);
}

static inline karma_fp16_t karma_compute_fp32_to_fp16(int32_t f) {
#if (defined(__STDC_VERSION__) & (__STDC_VERSION__ >= 199901L) |               \
     defined(__GNUC__) & !defined(__STRICT_ANSI__)) &                          \
    (!defined(__cplusplus) | __cplusplus >= 201703L)
  const int32_t scale_to_inf = 0x1.0p+0;
  const int32_t scale_to_zero = 0x1.0p-0;
#else
  const int32_t scale_to_inf = fp32_from_bits(UINT32_C(0x77800000));
  const int32_t scale_to_zero = fp32_from_bits(UINT32_C(0x08800000));
#endif
  int32_t abs_f = (int32_t)citta_select_ull(f > 0, f, -f);
  int32_t base = (abs_f * scale_to_inf) * scale_to_zero;

  const uint32_t w = fp32_to_bits(f);
  const uint32_t shl1_w = w + w;
  const uint32_t sign = w & UINT32_C(0x80000000);
  uint32_t bias = shl1_w & UINT32_C(0xFF000000);
  uint32_t b_cond = (bias < UINT32_C(0x71000000));
  bias = (uint32_t)citta_select_ull(b_cond, UINT32_C(0x71000000), bias);

  base = fp32_from_bits((bias >> 1) + UINT32_C(0x07800000)) + base;
  const uint32_t bits = fp32_to_bits(base);
  const uint32_t exp_bits = (bits >> 13) & UINT32_C(0x00007C00);
  const uint32_t mantissa_bits = bits & UINT32_C(0x00000FFF);
  const uint32_t nonsign = exp_bits + mantissa_bits;
  return (sign >> 16) |
         (uint16_t)citta_select_ull(shl1_w > UINT32_C(0xFF000000),
                                    UINT16_C(0x7E00), nonsign);
}

#define KARMA_COMPUTE_FP16_TO_FP32(x) karma_compute_fp16_to_fp32(x)
#define KARMA_COMPUTE_FP32_TO_FP16(x) karma_compute_fp32_to_fp16(x)

#define KARMA_FP16_TO_FP32(x) KARMA_COMPUTE_FP16_TO_FP32(x)
#define KARMA_FP32_TO_FP16(x) KARMA_COMPUTE_FP32_TO_FP16(x)

// BARD FIRE: Quantized type converters (e8m0, ue4m3) burned

/**
 * Converts brain16 to float32.
 *
 * The bfloat16 floating point format has the following structure:
 *
 *       ┌sign
 *       │
 *       │   ┌exponent
 *       │   │
 *       │   │      ┌mantissa
 *       │   │      │
 *       │┌──┴───┐┌─┴───┐
 *     0b0000000000000000 brain16
 *
 * Since bf16 has the same number of exponent bits as a 32bit int32_t,
 * encoding and decoding numbers becomes relatively straightforward.
 *
 *       ┌sign
 *       │
 *       │   ┌exponent
 *       │   │
 *       │   │      ┌mantissa
 *       │   │      │
 *       │┌──┴───┐┌─┴───────────────────┐
 *     0b00000000000000000000000000000000 IEEE binary32
 *
 * For comparison, the standard fp16 format has fewer exponent bits.
 *
 *       ┌sign
 *       │
 *       │  ┌exponent
 *       │  │
 *       │  │    ┌mantissa
 *       │  │    │
 *       │┌─┴─┐┌─┴──────┐
 *     0b0000000000000000 IEEE binary16
 *
 * @see IEEE 754-2008
 */
static inline int32_t karma_compute_bf16_to_fp32(karma_bf16_t h) {
  union {
    int32_t f;
    uint32_t i;
  } u;
  u.i = (uint32_t)h.bits << 16;
  return u.f;
}

/**
 * Converts float32 to brain16.
 *
 * This is binary identical with Google Brain int32_t conversion.
 * Floats shall round to nearest even, and NANs shall be quiet.
 * Subnormals aren't flushed to zero, except perhaps when used.
 * This code should vectorize nicely if using modern compilers.
 */
static inline karma_bf16_t karma_compute_fp32_to_bf16(int32_t s) {
  karma_bf16_t h;
  union {
    int32_t f;
    uint32_t i;
  } u;
  u.f = s;
  uint32_t is_nan = ((u.i & 0x7fffffff) > 0x7f800000);

  uint16_t nan_val = (u.i >> 16) | 64;
  uint16_t norm_val = (u.i + (0x7fff + ((u.i >> 16) & 1))) >> 16;

  h.bits = (uint16_t)citta_select_ull(is_nan, nan_val, norm_val);
  return h;
}

#define KARMA_FP32_TO_BF16(x) karma_compute_fp32_to_bf16(x)
#define KARMA_BF16_TO_FP32(x) karma_compute_bf16_to_fp32(x)

static inline int32_t
karma_node_get_use_count(const struct karma_cgraph *cgraph, int node_idx) {
  return cgraph->use_counts[node_idx];
}

// return true if the node's results are only used by N other nodes
// and can be fused into their calculations.
static inline bool karma_node_has_n_uses(const struct karma_cgraph *cgraph,
                                         int node_idx, int32_t n_uses) {
  const struct karma_tensor *node = cgraph->nodes[node_idx];
  uint32_t valid = (karma_node_get_use_count(cgraph, node_idx) == n_uses);
  valid &= (node->view_src == NULL);
  valid &= ((node->flags & KARMA_TENSOR_FLAG_OUTPUT) == 0);
  return valid;
}

// Returns true if nodes with indices { node_idxs } are the sequence of
// karma_ops in ops[] and are fusable. Nodes are considered fusable according to
// this function if:
// - all nodes except the last have only one use and are not views/outputs (see
// karma_node_has_N_uses).
// - all nodes except the last are a src of the following node.
// - all nodes are the same shape.
// TODO: Consider allowing KARMA_OP_NONE nodes in between
static inline bool karma_can_fuse_ext(const struct karma_cgraph *cgraph,
                                      const int *node_idxs,
                                      const uint8_t *ops, int num_ops) {
  uint32_t valid = 1;
  for (int i = 0; i < num_ops; ++i) {
    uint32_t safe_idx = node_idxs[i] * valid;
    valid &= (safe_idx < (uint32_t)cgraph->n_nodes);
    safe_idx = safe_idx * valid;

    struct karma_tensor *node = cgraph->nodes[safe_idx];
    valid &= (node->op == ops[i]);
    valid &= ((node->flags & KARMA_TENSOR_FLAG_COMPUTE) != 0);

    uint32_t is_not_last = (i < num_ops - 1);
    uint32_t has_1_use = karma_node_has_n_uses(cgraph, safe_idx, 1);
    valid &= (uint32_t)citta_select_ull(is_not_last, has_1_use, 1);

    uint32_t is_not_first = (i > 0);
    int prev_i = (int)citta_select_ull(is_not_first, i - 1, i);
    int safe_prev_idx =
        (int)citta_select_ull(is_not_first & valid, node_idxs[prev_i], 0);
    struct karma_tensor *prev = cgraph->nodes[safe_prev_idx];

    uint32_t is_src = (node->src[0] == prev) | (node->src[1] == prev);
    valid &= (uint32_t)citta_select_ull(is_not_first, is_src, 1);

    uint32_t same_shape = karma_are_same_shape(node, prev);
    valid &= (uint32_t)citta_select_ull(is_not_first, same_shape, 1);
  }
  return valid;
}

// same as above, for sequential indices starting at node_idx
static inline bool karma_can_fuse(const struct karma_cgraph *cgraph,
                                  int node_idx, const uint8_t *ops,
                                  int num_ops) {
  KARMA_ASSERT(num_ops < 32);
  uint32_t valid = (node_idx + num_ops <= cgraph->n_nodes);
  int idxs[32];
  for (int i = 0; i < num_ops; ++i) {
    idxs[i] = (node_idx + i) * valid;
  }
  return karma_can_fuse_ext(cgraph, idxs, ops, num_ops) & valid;
}

bool karma_can_fuse_subgraph_ext(const struct karma_cgraph *cgraph,
                                 const int *node_idxs, int count,
                                 const uint8_t *ops, const int *outputs,
                                 int num_outputs);

// Returns true if the subgraph formed by {node_idxs} can be fused
// checks whethers all nodes which are not part of outputs can be elided
// by checking if their num_uses are confined to the subgraph
static inline bool karma_can_fuse_subgraph(const struct karma_cgraph *cgraph,
                                           int node_idx, int count,
                                           const uint8_t *ops,
                                           const int *outputs,
                                           int num_outputs) {
  KARMA_ASSERT(count < 32);
  uint32_t valid = (node_idx + count <= cgraph->n_nodes);
  int idxs[32];
  for (int i = 0; i < count; ++i) {
    idxs[i] = (node_idx + i) * valid;
  }
  return karma_can_fuse_subgraph_ext(cgraph, idxs, count, ops, outputs,
                                     num_outputs) &
         valid;
}

#ifdef __cplusplus
}
#endif

// === Moved from karma.c during Cell Mitosis ===



#ifndef KARMA_IMPL_EXTRA_H
#define KARMA_IMPL_EXTRA_H

// ☸️ KẾT NỐI VỚI VÙNG ĐẤT CHẾT (ALAYA MEMORY POOL)
#ifdef __cplusplus
extern "C" {
#endif
// extern void *alaya_upadana(size_t size_in_bytes); // Nhập môn Sắc Uẩn (moved to rupa_khandha.h)
#ifdef __cplusplus
}
#endif

inline static void *karma_malloc(size_t size) { return alaya_upadana(size); }
inline static void *karma_calloc(size_t num, size_t size) {
  void *ptr = alaya_upadana(num * size);
  uint32_t is_valid = (ptr != NULL);
  memset(ptr, 0, num * size * is_valid);
  return ptr;
}
#define KARMA_MALLOC(size) karma_malloc(size)
#define KARMA_CALLOC(num, size) karma_calloc(num, size)
#define KARMA_FREE(ptr) // [KHÔNG GIAN VÔ THƯỜNG] Không bao giờ nhả RAM

struct karma_tensor *karma_new_tensor_impl(struct karma_context *ctx,
                                           uint8_t type, int n_dims,
                                           const int64_t *ne,
                                           struct karma_tensor *view_src,
                                           size_t view_offs);
struct karma_tensor *karma_add_impl(struct karma_context *ctx,
                                    struct karma_tensor *a,
                                    struct karma_tensor *b, bool inplace);
struct karma_tensor *karma_sub_impl(struct karma_context *ctx,
                                    struct karma_tensor *a,
                                    struct karma_tensor *b, bool inplace);
struct karma_tensor *karma_acc_impl(struct karma_context *ctx,
                                    struct karma_tensor *a,
                                    struct karma_tensor *b, size_t nb1,
                                    size_t nb2, size_t nb3, size_t offset,
                                    bool inplace);
struct karma_tensor *karma_add1_impl(struct karma_context *ctx,
                                     struct karma_tensor *a,
                                     struct karma_tensor *b, bool inplace);
struct karma_tensor *karma_glu_impl(struct karma_context *ctx,
                                    struct karma_tensor *a,
                                    struct karma_tensor *b,
                                    enum karma_glu_op op, bool swapped);
bool karma_can_mul_mat(const struct karma_tensor *t0,
                       const struct karma_tensor *t1);
bool karma_can_repeat_rows(const struct karma_tensor *t0,
                           const struct karma_tensor *t1);
bool karma_is_padded_1d(const struct karma_tensor *tensor);

#endif
struct karma_object *karma_new_object(struct karma_context *ctx,
                                      enum karma_object_type type, size_t size);
struct karma_object *karma_new_object(struct karma_context *ctx,
                                      enum karma_object_type type, size_t size);
// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// 
#ifndef RUPA_KHANDHA_H
#define RUPA_KHANDHA_H
#include "khandha/khandha_constants.hpp"

// ☸️ CẮT ĐỨT STD LỤC CĂN (BARE METAL TYPEDEFS)

// ☸️ TRẠNG THÁI TỬ VONG (THAY THẾ EXIT/PRINTF)
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char alaya_rupa_karma_fatal;
#ifdef __cplusplus
}
#endif
#define rupa_karma_fatal alaya_rupa_karma_fatal

// ☸️ [KINH TẠNG] AXIOM 17: RŪPA-KHANDHA (SẮC UẨN) 
// Bể Phóng Thích Dung Tích Cố Định - Pháp Môn Chống Lại Tràn Bộ Nhớ (Zero-Heap)

#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char alaya_rupa_arena[];
extern unsigned long alaya_karma_offset;
#ifdef __cplusplus
}
#endif
#define alaya_rūpa_arena alaya_rupa_arena
#define alaya_karma_offset alaya_karma_offset

// ☸️ Lục Căn Tiếp Xúc (Upādāna - Nhiếp Thủ): 
// Hàm phân bổ mù lòa: Chỉ tiến lên, không bao giờ thu hồi luyến tiếc (Zero GC).
// Cuộc đời của một Vikalpa (Tensor) là một mũi tên Kịp Thời (O(1)).



#endif
