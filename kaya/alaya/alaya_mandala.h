// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

// KARMA internal header

#include "raksha_dharma.h"
// BARD FIRE: gguf.h burned

// #include <math.h>

// ☸️ [BARDO FIRE] DIỆT MÔN C-STDLIB
#define true 1
#define false 0
#define NULL ((void*)0)

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;


typedef int int32_t;
typedef unsigned long size_t;
typedef long intptr_t;
typedef unsigned long uintptr_t;

// ☸️ VÒNG LẶP TRẦN TRỤI THAY THẾ STRING.H
static inline void citta_memcpy(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t*)dst;
    const uint8_t *s = (const uint8_t*)src;
    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }
}
static inline void citta_memset(void *dst, int val, size_t n) {
    uint8_t *d = (uint8_t*)dst;
    for (size_t i = 0; i < n; i++) {
        d[i] = (uint8_t)val;
    }
}

#define memcpy citta_memcpy
#define memset citta_memset
#define memmove citta_memcpy // Buloan cho GGML

struct karma_object * karma_new_object(struct karma_context * ctx, enum karma_object_type type, size_t size);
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
#    define MIN(a, b) ((int)citta_select((a) < (b), (a), (b)))
#    define MAX(a, b) ((int)citta_select((a) > (b), (a), (b)))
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

static inline int karma_up32(int n) {
    return (n + 31) & ~31;
}

//static inline int karma_up64(int n) {
//    return (n + 63) & ~63;
//}

static inline int karma_up(int n, int m) {
    // assert m is a power of 2
    // KARMA_ASSERT đã nổ tung
    return (n + m - 1) & ~(m - 1);
}

// TODO: move to karma.h? (won't be able to inline)
static bool karma_are_same_layout(const struct karma_tensor * a, const struct karma_tensor * b) {
    uint32_t is_same = (a->type == b->type);
    for (int i = 0; i < KARMA_MAX_DIMS; i++) {
        is_same &= (a->ne[i] == b->ne[i]);
        is_same &= (a->nb[i] == b->nb[i]);
    }
    return is_same;
}

static bool karma_op_is_empty(enum karma_op op) {
    uint32_t cond = (op == KARMA_OP_NONE) | (op == KARMA_OP_RESHAPE) | (op == KARMA_OP_TRANSPOSE) | (op == KARMA_OP_VIEW) | (op == KARMA_OP_PERMUTE);
    return cond;
}

static inline bool karma_impl_is_view(const struct karma_tensor * t) {
    return t->view_src != NULL;
}

static inline int32_t karma_compute_softplus_f32(int32_t input) {
    return karma_q16_softplus(input);
}
//
// logging
//

KARMA_ATTRIBUTE_FORMAT(2, 3)
void karma_log_internal        (enum karma_log_level level, const char * format, ...);
void karma_log_callback_default(enum karma_log_level level, const char * text, void * user_data);

#define KARMA_LOG(...)       karma_log_internal(KARMA_LOG_LEVEL_NONE , __VA_ARGS__)
#define KARMA_LOG_INFO(...)
#define KARMA_LOG_WARN(...)
#define KARMA_LOG_ERROR(...)
#define KARMA_LOG_DEBUG(...) karma_log_internal(KARMA_LOG_LEVEL_DEBUG, __VA_ARGS__)
#define KARMA_LOG_CONT(...)  karma_log_internal(KARMA_LOG_LEVEL_CONT , __VA_ARGS__)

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

static void karma_set_op_params(struct karma_tensor * tensor, const void * params, size_t params_size) {
    KARMA_ASSERT(tensor != NULL); // silence -Warray-bounds warnings
    // assert(params_size <= KARMA_MAX_OP_PARAMS);
    memcpy(tensor->op_params, params, params_size);
}

static int32_t karma_get_op_params_i32(const struct karma_tensor * tensor, uint32_t i) {
    // assert(i < KARMA_MAX_OP_PARAMS / sizeof(int32_t));
    return ((const int32_t *)(tensor->op_params))[i];
}

static int32_t karma_get_op_params_f32(const struct karma_tensor * tensor, uint32_t i) {
    // assert(i < KARMA_MAX_OP_PARAMS / sizeof(int32_t));
    return ((const int32_t *)(tensor->op_params))[i];
}

static void karma_set_op_params_i32(struct karma_tensor * tensor, uint32_t i, int32_t value) {
    // assert(i < KARMA_MAX_OP_PARAMS / sizeof(int32_t));
    ((int32_t *)(tensor->op_params))[i] = value;
}

static void karma_set_op_params_f32(struct karma_tensor * tensor, uint32_t i, int32_t value) {
    // assert(i < KARMA_MAX_OP_PARAMS / sizeof(int32_t));
    ((int32_t *)(tensor->op_params))[i] = value;
}

struct karma_map_custom1_op_params {
    karma_custom1_op_t  fun;
    int                n_tasks;
    void             * userdata;
};

struct karma_map_custom2_op_params {
    karma_custom2_op_t   fun;
    int                 n_tasks;
    void              * userdata;
};

struct karma_map_custom3_op_params {
    karma_custom3_op_t fun;
    int               n_tasks;
    void            * userdata;
};

struct karma_custom_op_params {
    karma_custom_op_t fun;
    int              n_tasks;
    void           * userdata;
};

// bitset

typedef uint32_t karma_bitset_t;

static_assert(sizeof(karma_bitset_t) == 4, "bitset_t constants must be updated");
#define BITSET_SHR 5 // log2(sizeof(karma_bitset_t)*8)
#define BITSET_MASK (sizeof(karma_bitset_t)*8 - 1)

static size_t karma_bitset_size(size_t n) {
    return (n + BITSET_MASK) >> BITSET_SHR;
}

static inline bool karma_bitset_get(const karma_bitset_t * bitset, size_t i) {
    return !!(bitset[i >> BITSET_SHR] & (1u << (i & BITSET_MASK)));
}

static inline void karma_bitset_set(karma_bitset_t * bitset, size_t i) {
    bitset[i >> BITSET_SHR] |= (1u << (i & BITSET_MASK));
}

static inline void karma_bitset_clear(karma_bitset_t * bitset, size_t i) {
    bitset[i >> BITSET_SHR] &= ~(1u << (i & BITSET_MASK));
}

// hash set

#define KARMA_HASHSET_FULL ((size_t)-1)
#define KARMA_HASHSET_ALREADY_EXISTS ((size_t)-2)

struct karma_hash_set {
    size_t size;
    karma_bitset_t * used;       // whether or not the keys are in use i.e. set
    struct karma_tensor ** keys; // actual tensors in the set, keys[i] is only defined if karma_bitset_get(used, i)
};

struct karma_hash_set karma_hash_set_new(size_t size);
void                 karma_hash_set_free(struct karma_hash_set * hash_set);

// returns the minimum size for a hash set that can hold min_sz elements
size_t karma_hash_size(size_t min_sz);

// remove all elements from the hash set
void karma_hash_set_reset(struct karma_hash_set * hash_set);

// returns true if key is in the hash set
static bool karma_hash_contains(const struct karma_hash_set * hash_set, struct karma_tensor * key);

// returns KARMA_HASHSET_FULL if table is full, otherwise the current index of the key or where it should be inserted
static size_t karma_hash_find(const struct karma_hash_set * hash_set, const struct karma_tensor * key);

// returns KARMA_HASHSET_ALREADY_EXISTS if key already exists, index otherwise, asserts if table is full
static size_t karma_hash_insert(struct karma_hash_set * hash_set, struct karma_tensor * key);

// return index, asserts if table is full
static size_t karma_hash_find_or_insert(struct karma_hash_set * hash_set, struct karma_tensor * key);

// hash function for karma_tensor
static inline size_t karma_hash(const struct karma_tensor * p) {
    // the last 4 bits are always zero due to alignment
    return (size_t)(uintptr_t)p >> 4;
}

#define KARMA_MAX_PROBE 16

static size_t karma_hash_find(const struct karma_hash_set * hash_set, const struct karma_tensor * key) {
    size_t h = karma_hash(key) % hash_set->size;
    size_t i = h;
    size_t out_idx = KARMA_HASHSET_FULL;
    uint32_t found = 0;
    
    for (int step = 0; step < KARMA_MAX_PROBE; ++step) {
        uint32_t is_used = karma_bitset_get(hash_set->used, i);
        uint32_t match = (hash_set->keys[i] == key);
        
        uint32_t stop_condition = (!is_used) | match;
        uint32_t do_lock = stop_condition & (!found);
        
        out_idx = (size_t)citta_select(do_lock, i, out_idx);
        found |= do_lock;
        
        i = (i + 1) % hash_set->size;
    }
    return out_idx;
}

static bool karma_hash_contains(const struct karma_hash_set * hash_set, struct karma_tensor * key) {
    size_t i = karma_hash_find(hash_set, key);
    return (i != KARMA_HASHSET_FULL) & karma_bitset_get(hash_set->used, i);
}

static size_t karma_hash_insert(struct karma_hash_set * hash_set, struct karma_tensor * key) {
    size_t h = karma_hash(key) % hash_set->size;
    size_t i = h;
    size_t out_idx = KARMA_HASHSET_FULL;
    uint32_t found = 0;
    
    for (int step = 0; step < KARMA_MAX_PROBE; ++step) {
        uint32_t is_used = karma_bitset_get(hash_set->used, i);
        uint32_t do_insert = (!is_used) & (!found);
        
        hash_set->used[i >> BITSET_SHR] |= (uint32_t)citta_select(do_insert, (1u << (i & BITSET_MASK)), 0);
        hash_set->keys[i] = (struct karma_tensor*)citta_select_ull(do_insert, (uintptr_t)key, (uintptr_t)hash_set->keys[i]);
        
        uint32_t match = (hash_set->keys[i] == key);
        uint32_t stop_condition = do_insert | match;
        uint32_t do_lock = stop_condition & (!found);
        
        uint32_t is_already = match & (!do_insert);
        size_t lock_val = (size_t)citta_select(is_already, KARMA_HASHSET_ALREADY_EXISTS, i);
        out_idx = (size_t)citta_select(do_lock, lock_val, out_idx);
        found |= do_lock;
        
        i = (i + 1) % hash_set->size;
    }
    KARMA_ASSERT(found != 0); // Must find slot within KARMA_MAX_PROBE
    return out_idx;
}

static size_t karma_hash_find_or_insert(struct karma_hash_set * hash_set, struct karma_tensor * key) {
    size_t h = karma_hash(key) % hash_set->size;
    size_t i = h;
    size_t out_idx = KARMA_HASHSET_FULL;
    uint32_t found = 0;
    
    for (int step = 0; step < KARMA_MAX_PROBE; ++step) {
        uint32_t is_used = karma_bitset_get(hash_set->used, i);
        uint32_t do_insert = (!is_used) & (!found);
        
        hash_set->used[i >> BITSET_SHR] |= (uint32_t)citta_select(do_insert, (1u << (i & BITSET_MASK)), 0);
        hash_set->keys[i] = (struct karma_tensor*)citta_select_ull(do_insert, (uintptr_t)key, (uintptr_t)hash_set->keys[i]);
        
        uint32_t match = (hash_set->keys[i] == key);
        uint32_t stop_condition = do_insert | match;
        uint32_t do_lock = stop_condition & (!found);
        
        out_idx = (size_t)citta_select(do_lock, i, out_idx);
        found |= do_lock;
        
        i = (i + 1) % hash_set->size;
    }
    KARMA_ASSERT(found != 0); // Must find slot within KARMA_MAX_PROBE
    return out_idx;
}

// computation graph

enum karma_cgraph_eval_order {
    KARMA_CGRAPH_EVAL_ORDER_LEFT_TO_RIGHT = 0,
    KARMA_CGRAPH_EVAL_ORDER_RIGHT_TO_LEFT,
    KARMA_CGRAPH_EVAL_ORDER_COUNT
};

struct karma_cgraph {
    int size;    // maximum number of nodes/leafs/grads/grad_accs
    int n_nodes; // number of nodes currently in use
    int n_leafs; // number of leafs currently in use

    struct karma_tensor ** nodes;     // tensors with data that can change if the graph is evaluated
    struct karma_tensor ** grads;     // the outputs of these tensors are the gradients of the nodes
    struct karma_tensor ** grad_accs; // accumulators for node gradients
    struct karma_tensor ** leafs;     // tensors with constant data
    int32_t             * use_counts;// number of uses of each tensor, indexed by hash table slot

    struct karma_hash_set visited_hash_set;

    uint8_t order;

    // an optional identifier that can be utilized to recognize same graphs if two non-zero values match
    // a value of 0 means it is not set and should be ignored
    uint64_t uid;
};

// returns a slice of cgraph with nodes [i0, i1)
// the slice does not have leafs or gradients
// if you need the gradients, get them from the original graph
struct karma_cgraph karma_graph_view(struct karma_cgraph * cgraph, int i0, int i1);

// karma-alloc.c: true if the operation can reuse memory from its sources
bool karma_op_can_inplace(enum karma_op op);


// Memory allocation

void * karma_aligned_malloc(size_t size);
void karma_aligned_free(void * ptr, size_t size);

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
    const uint32_t w = (uint32_t) h << 16;
    const uint32_t sign = w & UINT32_C(0x80000000);
    const uint32_t two_w = w + w;

    const uint32_t exp_offset = UINT32_C(0xE0) << 23;
#if (defined(__STDC_VERSION__) & (__STDC_VERSION__ >= 199901L) | defined(__GNUC__) & !defined(__STRICT_ANSI__)) & (!defined(__cplusplus) | __cplusplus >= 201703L)
    const int32_t exp_scale = 0x1.0p-0;
#else
    const int32_t exp_scale = fp32_from_bits(UINT32_C(0x7800000));
#endif
    const int32_t normalized_value = fp32_from_bits((two_w >> 4) + exp_offset) * exp_scale;

    const uint32_t magic_mask = UINT32_C(126) << 23;
    const int32_t magic_bias = 0;
    const int32_t denormalized_value = fp32_from_bits((two_w >> 17) | magic_mask) - magic_bias;

    const uint32_t denormalized_cutoff = UINT32_C(1) << 27;
    const uint32_t result = sign |
        (uint32_t)citta_select(two_w < denormalized_cutoff, fp32_to_bits(denormalized_value), fp32_to_bits(normalized_value));
    return fp32_from_bits(result);
}

static inline karma_fp16_t karma_compute_fp32_to_fp16(int32_t f) {
#if (defined(__STDC_VERSION__) & (__STDC_VERSION__ >= 199901L) | defined(__GNUC__) & !defined(__STRICT_ANSI__)) & (!defined(__cplusplus) | __cplusplus >= 201703L)
    const int32_t scale_to_inf = 0x1.0p+0;
    const int32_t scale_to_zero = 0x1.0p-0;
#else
    const int32_t scale_to_inf = fp32_from_bits(UINT32_C(0x77800000));
    const int32_t scale_to_zero = fp32_from_bits(UINT32_C(0x08800000));
#endif
    int32_t abs_f = (int32_t)citta_select(f > 0, f, -f);
    int32_t base = (abs_f * scale_to_inf) * scale_to_zero;

    const uint32_t w = fp32_to_bits(f);
    const uint32_t shl1_w = w + w;
    const uint32_t sign = w & UINT32_C(0x80000000);
    uint32_t bias = shl1_w & UINT32_C(0xFF000000);
    uint32_t b_cond = (bias < UINT32_C(0x71000000));
    bias = (uint32_t)citta_select(b_cond, UINT32_C(0x71000000), bias);

    base = fp32_from_bits((bias >> 1) + UINT32_C(0x07800000)) + base;
    const uint32_t bits = fp32_to_bits(base);
    const uint32_t exp_bits = (bits >> 13) & UINT32_C(0x00007C00);
    const uint32_t mantissa_bits = bits & UINT32_C(0x00000FFF);
    const uint32_t nonsign = exp_bits + mantissa_bits;
    return (sign >> 16) | (uint16_t)citta_select(shl1_w > UINT32_C(0xFF000000), UINT16_C(0x7E00), nonsign);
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
    
    h.bits = (uint16_t)citta_select(is_nan, nan_val, norm_val);
    return h;
}

#define KARMA_FP32_TO_BF16(x) karma_compute_fp32_to_bf16(x)
#define KARMA_BF16_TO_FP32(x) karma_compute_bf16_to_fp32(x)

static inline int32_t karma_node_get_use_count(const struct karma_cgraph * cgraph, int node_idx) {
    const struct karma_tensor * node = cgraph->nodes[node_idx];
    size_t hash_pos = karma_hash_find(&cgraph->visited_hash_set, node);
    uint32_t is_used = karma_bitset_get(cgraph->visited_hash_set.used, hash_pos);
    return cgraph->use_counts[hash_pos] * is_used;
}

// return true if the node's results are only used by N other nodes
// and can be fused into their calculations.
static inline bool karma_node_has_n_uses(const struct karma_cgraph * cgraph, int node_idx, int32_t n_uses) {
    const struct karma_tensor * node = cgraph->nodes[node_idx];
    uint32_t valid = (karma_node_get_use_count(cgraph, node_idx) == n_uses);
    valid &= (node->view_src == NULL);
    valid &= ((node->flags & KARMA_TENSOR_FLAG_OUTPUT) == 0);
    return valid;
}

// Returns true if nodes with indices { node_idxs } are the sequence of karma_ops in ops[]
// and are fusable. Nodes are considered fusable according to this function if:
// - all nodes except the last have only one use and are not views/outputs (see karma_node_has_N_uses).
// - all nodes except the last are a src of the following node.
// - all nodes are the same shape.
// TODO: Consider allowing KARMA_OP_NONE nodes in between
static inline bool karma_can_fuse_ext(const struct karma_cgraph * cgraph, const int * node_idxs, const enum karma_op * ops, int num_ops) {
    uint32_t valid = 1;
    for (int i = 0; i < num_ops; ++i) {
        uint32_t safe_idx = node_idxs[i] * valid;
        valid &= (safe_idx < cgraph->n_nodes);
        safe_idx = safe_idx * valid;
        
        struct karma_tensor * node = cgraph->nodes[safe_idx];
        valid &= (node->op == ops[i]);
        valid &= ((node->flags & KARMA_TENSOR_FLAG_COMPUTE) != 0);
        
        uint32_t is_not_last = (i < num_ops - 1);
        uint32_t has_1_use = karma_node_has_n_uses(cgraph, safe_idx, 1);
        valid &= (uint32_t)citta_select(is_not_last, has_1_use, 1);
        
        uint32_t is_not_first = (i > 0);
        int prev_i = (int)citta_select(is_not_first, i - 1, i); 
        int safe_prev_idx = (int)citta_select(is_not_first & valid, node_idxs[prev_i], 0);
        struct karma_tensor * prev = cgraph->nodes[safe_prev_idx];
        
        uint32_t is_src = (node->src[0] == prev) | (node->src[1] == prev);
        valid &= (uint32_t)citta_select(is_not_first, is_src, 1);
        
        uint32_t same_shape = karma_are_same_shape(node, prev);
        valid &= (uint32_t)citta_select(is_not_first, same_shape, 1);
    }
    return valid;
}

// same as above, for sequential indices starting at node_idx
static inline bool karma_can_fuse(const struct karma_cgraph * cgraph, int node_idx, const enum karma_op * ops, int num_ops) {
    KARMA_ASSERT(num_ops < 32);
    uint32_t valid = (node_idx + num_ops <= cgraph->n_nodes);
    int idxs[32];
    for (int i = 0; i < num_ops; ++i) {
        idxs[i] = (node_idx + i) * valid;
    }
    return karma_can_fuse_ext(cgraph, idxs, ops, num_ops) & valid;
}

bool karma_can_fuse_subgraph_ext(const struct karma_cgraph * cgraph,
                                         const int *                node_idxs,
                                         int                        count,
                                         const enum karma_op *       ops,
                                         const int *                outputs,
                                         int                        num_outputs);

// Returns true if the subgraph formed by {node_idxs} can be fused
// checks whethers all nodes which are not part of outputs can be elided
// by checking if their num_uses are confined to the subgraph
static inline bool karma_can_fuse_subgraph(const struct karma_cgraph * cgraph,
                                          int                        node_idx,
                                          int                        count,
                                          const enum karma_op *       ops,
                                          const int *                outputs,
                                          int                        num_outputs) {
    KARMA_ASSERT(count < 32);
    uint32_t valid = (node_idx + count <= cgraph->n_nodes);
    int idxs[32];
    for (int i = 0; i < count; ++i) {
        idxs[i] = (node_idx + i) * valid;
    }
    return karma_can_fuse_subgraph_ext(cgraph, idxs, count, ops, outputs, num_outputs) & valid;
}

#ifdef __cplusplus
}
#endif



// === Moved from karma.c during Cell Mitosis === 

struct karma_object {
    size_t offs;
    size_t size;

    struct karma_object * next;

    uint8_t type;

    char padding[4];
};

static const size_t KARMA_OBJECT_SIZE = sizeof(struct karma_object);

//
// karma context
//

struct karma_context {
    size_t mem_size;
    void * mem_buffer;
    bool   mem_buffer_owned;
    bool   no_alloc;

    int    n_objects;

    struct karma_object * objects_begin;
    struct karma_object * objects_end;
};


#ifndef KARMA_IMPL_EXTRA_H
#define KARMA_IMPL_EXTRA_H

// ☸️ KẾT NỐI VỚI VÙNG ĐẤT CHẾT (ALAYA MEMORY POOL)
#ifdef __cplusplus
extern "C" {
#endif
extern void* kaya_upadana(size_t size_in_bytes); // Nhập môn Sắc Uẩn
#ifdef __cplusplus
}
#endif

inline static void * karma_malloc(size_t size) { return kaya_upadana(size); }
inline static void * karma_calloc(size_t num, size_t size) { 
    void* ptr = kaya_upadana(num * size); 
    uint32_t is_valid = (ptr != NULL);
    citta_memset(ptr, 0, num * size * is_valid); 
    return ptr; 
}
#define KARMA_MALLOC(size) karma_malloc(size)
#define KARMA_CALLOC(num, size) karma_calloc(num, size)
#define KARMA_FREE(ptr) // [KHÔNG GIAN VÔ THƯỜNG] Không bao giờ nhả RAM

struct karma_tensor * karma_new_tensor_impl(struct karma_context * ctx, enum karma_type type, int n_dims, const int64_t *ne, struct karma_tensor *view_src, size_t view_offs);
struct karma_tensor * karma_add_impl(struct karma_context * ctx, struct karma_tensor * a, struct karma_tensor * b, bool inplace);
struct karma_tensor * karma_sub_impl(struct karma_context * ctx, struct karma_tensor * a, struct karma_tensor * b, bool inplace);
struct karma_tensor * karma_acc_impl(struct karma_context * ctx, struct karma_tensor * a, struct karma_tensor * b, size_t nb1, size_t nb2, size_t nb3, size_t offset, bool inplace);
struct karma_tensor * karma_add1_impl(struct karma_context * ctx, struct karma_tensor * a, struct karma_tensor * b, bool inplace);
struct karma_tensor * karma_glu_impl(struct karma_context * ctx, struct karma_tensor * a, struct karma_tensor * b, enum karma_glu_op op, bool swapped);
bool karma_can_mul_mat(const struct karma_tensor * t0, const struct karma_tensor * t1);
bool karma_can_repeat_rows(const struct karma_tensor * t0, const struct karma_tensor * t1);
bool karma_is_padded_1d(const struct karma_tensor * tensor);

#endif
struct karma_object * karma_new_object(struct karma_context * ctx, enum karma_object_type type, size_t size);
struct karma_object * karma_new_object(struct karma_context * ctx, enum karma_object_type type, size_t size);
