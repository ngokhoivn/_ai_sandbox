// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once
#ifndef PRATITYA_SAMUTPADA_HPP
#define PRATITYA_SAMUTPADA_HPP

#include "dharma/ssot_constants.hpp"

#define UINT32_C(c) c ## U
#define UINT16_C(c) c
#define INT32_MAX 2147483647

#ifndef NULL
#ifdef __cplusplus
#define NULL nullptr
#else
#define NULL ((void*)0)
#endif
#endif

#define FILE void

// --- DUMMY LIBC FOR STONE AGE PHASE 6 ---
#define assert(x) do { if (!(x)) { while(1); } } while(0)
#define abort() while(1) {}

#define free(x) (void)(x)

// --- ULTIMATE DUMMY LIBC ---
#define SIZE_MAX ((size_t)-1)
#define stderr ((void*)2)
#define stdout ((void*)1)
#define fprintf(f, fmt, ...) do {} while(0)
#define fflush(f) do {} while(0)
#define snprintf(buf, size, fmt, ...) 0
#define va_list void*
#define va_start(v, l) do {} while(0)
#define vsnprintf(...) 0
#define va_end(v) do {} while(0)
#define clock_gettime(c, t) 0
#define CLOCK_MONOTONIC 0
#define clock() 0
#define CLOCKS_PER_SEC 1000
#define fopen(f, m) NULL

// Refactored headers
#include "dharma/ssot_karma_macros.hpp"
#include "dharma/ssot_karma_enums.hpp"
#include "dharma/ssot_structs.hpp"

#define KARMA_BACKEND_API extern

#ifdef  __cplusplus
extern "C" {
#endif

    extern void * alaya_upadana(size_t size);
    extern void alaya_nirodha();
#define malloc(x) alaya_upadana(x)
#define posix_memalign(p, a, s) (*(p) = alaya_upadana(s), 0)

    typedef struct karma_backend_buffer_type * karma_backend_buffer_type_t;
    typedef struct karma_backend_buffer * karma_backend_buffer_t;
    typedef struct karma_backend * karma_backend_t;
    typedef void * karma_backend_graph_plan_t;
    typedef struct karma_backend_device * karma_backend_dev_t;

    void                           karma_backend_buffer_free          (karma_backend_buffer_t buffer);
    void *                         karma_backend_buffer_get_base      (karma_backend_buffer_t buffer);
    size_t                         karma_backend_buffer_get_size      (karma_backend_buffer_t buffer);
    enum karma_status               karma_backend_buffer_init_tensor   (karma_backend_buffer_t buffer, struct karma_tensor * tensor);
    void                           karma_backend_buffer_clear         (karma_backend_buffer_t buffer, uint8_t value);
    void                           karma_backend_buffer_reset         (karma_backend_buffer_t buffer);

    void karma_backend_tensor_set   (      struct karma_tensor * tensor, const void * data, size_t offset, size_t size);
    void karma_backend_tensor_get   (const struct karma_tensor * tensor,       void * data, size_t offset, size_t size);
    void karma_backend_tensor_memset(      struct karma_tensor * tensor,     uint8_t value, size_t offset, size_t size);

    enum karma_status karma_backend_graph_compute      (karma_backend_t backend, struct karma_cgraph * cgraph);

    karma_backend_buffer_t      karma_backend_cpu_buffer_from_ptr(void * ptr, size_t size);
    karma_backend_buffer_type_t karma_backend_cpu_buffer_type(void);

    KARMA_BACKEND_API struct karma_tensor * karma_new_i32(struct karma_context * ctx, int32_t value);
    KARMA_BACKEND_API struct karma_tensor * karma_new_f32(struct karma_context * ctx, int32_t value);

    KARMA_BACKEND_API struct karma_tensor * karma_set_i32 (struct karma_tensor * tensor, int32_t value);
    KARMA_BACKEND_API struct karma_tensor * karma_set_f32 (struct karma_tensor * tensor, int32_t value);

    KARMA_BACKEND_API int32_t karma_get_i32_1d(const struct karma_tensor * tensor, int i);
    KARMA_BACKEND_API void    karma_set_i32_1d(const struct karma_tensor * tensor, int i, int32_t value);

    KARMA_BACKEND_API int32_t   karma_get_f32_1d(const struct karma_tensor * tensor, int i);
    KARMA_BACKEND_API void    karma_set_f32_1d(const struct karma_tensor * tensor, int i, int32_t value);

    KARMA_BACKEND_API struct karma_cplan karma_graph_plan(const struct karma_cgraph * cgraph, int n_threads);
    KARMA_BACKEND_API enum karma_status  karma_graph_compute(struct karma_cgraph * cgraph, struct karma_cplan * cplan);
    KARMA_BACKEND_API enum karma_status  karma_graph_compute_with_ctx(struct karma_context * ctx, struct karma_cgraph * cgraph, int n_threads);

    KARMA_BACKEND_API void karma_cpu_init(void);

    KARMA_BACKEND_API karma_backend_t karma_backend_cpu_init(void);
    KARMA_BACKEND_API bool karma_backend_is_cpu(karma_backend_t backend);

    KARMA_BACKEND_API void karma_cpu_fp32_to_fp32(const int32_t *,       int32_t *, int64_t);
    KARMA_BACKEND_API void karma_cpu_fp32_to_fp16(const int32_t *, karma_fp16_t *, int64_t);
    KARMA_BACKEND_API void karma_cpu_fp16_to_fp32(const karma_fp16_t *, int32_t *, int64_t);

    struct karma_tensor * karma_build_forward_select(struct karma_cgraph  * cgraph, struct karma_tensor ** tensors, int n_tensors, int idx);
    void karma_build_forward_expand(struct karma_cgraph * cgraph, struct karma_tensor * tensor);
    void karma_build_backward_expand(struct karma_context *  ctx, struct karma_cgraph  *  cgraph, struct karma_tensor  ** grad_accs);

    struct karma_cgraph * karma_new_graph       (struct karma_context * ctx);
    struct karma_cgraph * karma_new_graph_custom(struct karma_context * ctx, size_t size, bool grads);
    struct karma_cgraph * karma_graph_dup       (struct karma_context * ctx, struct karma_cgraph * cgraph, bool force_grads);
    void                 karma_graph_cpy       (struct karma_cgraph * src, struct karma_cgraph * dst);
    void                 karma_graph_reset     (struct karma_cgraph * cgraph);
    void                 karma_graph_clear     (struct karma_cgraph * cgraph);

    int                   karma_graph_size   (struct karma_cgraph * cgraph);
    struct karma_tensor *  karma_graph_node   (struct karma_cgraph * cgraph, int i);
    struct karma_tensor ** karma_graph_nodes  (struct karma_cgraph * cgraph);
    int                   karma_graph_n_nodes(struct karma_cgraph * cgraph);

    void   karma_graph_add_node(struct karma_cgraph * cgraph, struct karma_tensor * tensor);

    size_t karma_graph_overhead(void);
    size_t karma_graph_overhead_custom(size_t size, bool grads);

    struct karma_tensor * karma_graph_get_tensor  (const struct karma_cgraph * cgraph, const char * name);
    struct karma_tensor * karma_graph_get_grad    (const struct karma_cgraph * cgraph, const struct karma_tensor * node);
    struct karma_tensor * karma_graph_get_grad_acc(const struct karma_cgraph * cgraph, const struct karma_tensor * node);

    void karma_graph_print(const struct karma_cgraph * cgraph);
    void karma_graph_dump_dot(const struct karma_cgraph * gb, const struct karma_cgraph * cgraph, const char * filename);

    typedef void (*karma_log_callback)(enum karma_log_level level, const char * text, void * user_data);
    void karma_log_get(karma_log_callback * log_callback, void ** user_data);
    void karma_log_set(karma_log_callback   log_callback, void *  user_data);

    struct karma_tensor * karma_set_zero(struct karma_tensor * tensor);

    const struct karma_type_traits * karma_get_type_traits(enum karma_type type);

    struct karma_threadpool;
    typedef struct karma_threadpool * karma_threadpool_t;

    struct karma_threadpool_params karma_threadpool_params_default(int n_threads);
    void                          karma_threadpool_params_init   (struct karma_threadpool_params * p, int n_threads);
    bool                          karma_threadpool_params_match  (const struct karma_threadpool_params * p0, const struct karma_threadpool_params * p1);

#ifdef  __cplusplus
}
#endif

#endif // PRATITYA_SAMUTPADA_HPP
