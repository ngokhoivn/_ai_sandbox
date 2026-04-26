// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#include "kaya/pratitya/pratitya_samutpada.hpp"
#include "kaya/karma_enums.hpp"

#ifdef __cplusplus
extern "C" {
#endif

#include "kaya/karma_macros.hpp"
#include "kaya/kaya_structs.hpp"


// ============================================================================
// [PHÂN KHU 1: BƠM KHÍ LỰC - CONTEXT ARENA]
// ============================================================================
    typedef void (*karma_abort_callback_t)(const char * error_message);
    karma_abort_callback_t karma_set_abort_callback(karma_abort_callback_t callback);
    
    KARMA_NORETURN KARMA_ATTRIBUTE_FORMAT(3, 4)
    void karma_abort(const char * file, int line, const char * fmt, ...);

    typedef bool (*karma_abort_callback)(void * data);

    struct karma_context * karma_init (struct karma_init_params params);
    void                  karma_reset(struct karma_context * ctx);
    void                  karma_free (struct karma_context * ctx);

    size_t  karma_used_mem(const struct karma_context * ctx);

    bool    karma_get_no_alloc(struct karma_context * ctx);
    void    karma_set_no_alloc(struct karma_context * ctx, bool no_alloc);

    void *  karma_get_mem_buffer     (const struct karma_context * ctx);
    size_t  karma_get_mem_size       (const struct karma_context * ctx);
    size_t  karma_get_max_tensor_size(const struct karma_context * ctx);

    void * karma_new_buffer(struct karma_context * ctx, size_t nbytes);

    struct karma_tensor * karma_get_first_tensor(const struct karma_context * ctx);
    struct karma_tensor * karma_get_next_tensor (const struct karma_context * ctx, struct karma_tensor * tensor);
    struct karma_tensor * karma_get_tensor(struct karma_context * ctx, const char * name);


// ============================================================================
// [PHÂN KHU 2: ĐÚC HÌNH HÀI - TENSOR CREATION]
// ============================================================================
    struct karma_tensor * karma_new_tensor(
            struct karma_context * ctx,
            enum karma_type type,
            int    n_dims,
            const int64_t *ne);

    struct karma_tensor * karma_new_tensor_1d(
            struct karma_context * ctx,
            enum karma_type type,
            int64_t ne0);

    struct karma_tensor * karma_new_tensor_2d(
            struct karma_context * ctx,
            enum karma_type type,
            int64_t ne0,
            int64_t ne1);

    struct karma_tensor * karma_new_tensor_3d(
            struct karma_context * ctx,
            enum karma_type type,
            int64_t ne0,
            int64_t ne1,
            int64_t ne2);

    struct karma_tensor * karma_new_tensor_4d(
            struct karma_context * ctx,
            enum karma_type type,
            int64_t ne0,
            int64_t ne1,
            int64_t ne2,
            int64_t ne3);

// ============================================================================
// [PHÂN KHU 3: ĐO ĐẠC CHIỀU KÍCH - TENSOR GEOMETRY]
// ============================================================================
    static const size_t KARMA_TENSOR_SIZE = sizeof(struct karma_tensor);

    static inline int64_t karma_get_safe_ne(const struct karma_tensor * t, int i) {
        struct karma_tensor dummy = { .ne = {0} };
        const struct karma_tensor * ptrs[2] = { &dummy, t };
        return ptrs[t != NULL]->ne[i];
    }
    static inline size_t karma_get_safe_nb(const struct karma_tensor * t, int i) {
        struct karma_tensor dummy = { .nb = {0} };
        const struct karma_tensor * ptrs[2] = { &dummy, t };
        return ptrs[t != NULL]->nb[i];
    }

    int64_t karma_nelements (const struct karma_tensor * tensor);
    int64_t karma_nrows     (const struct karma_tensor * tensor);
    size_t  karma_nbytes    (const struct karma_tensor * tensor);
    size_t  karma_nbytes_pad(const struct karma_tensor * tensor);

    int64_t karma_blck_size(uint8_t type);
    size_t  karma_type_size(uint8_t type);
    size_t  karma_row_size (uint8_t type, int64_t ne);

    KARMA_DEPRECATED(
    int64_t karma_type_sizef(uint8_t type),
    "use karma_row_size() instead");

    size_t  karma_element_size(const struct karma_tensor * tensor);
    bool    karma_is_quantized(uint8_t type);

    bool karma_is_transposed(const struct karma_tensor * tensor);
    bool karma_is_permuted  (const struct karma_tensor * tensor);
    bool karma_is_empty     (const struct karma_tensor * tensor);
    bool karma_is_view      (const struct karma_tensor * tensor);
    bool karma_is_scalar    (const struct karma_tensor * tensor);
    bool karma_is_vector    (const struct karma_tensor * tensor);
    bool karma_is_matrix    (const struct karma_tensor * tensor);
    bool karma_is_3d        (const struct karma_tensor * tensor);
    int  karma_n_dims       (const struct karma_tensor * tensor);

    bool karma_is_contiguous  (const struct karma_tensor * tensor);
    bool karma_is_contiguous_0(const struct karma_tensor * tensor);
    bool karma_is_contiguous_1(const struct karma_tensor * tensor);
    bool karma_is_contiguous_2(const struct karma_tensor * tensor);

    bool karma_is_contiguously_allocated(const struct karma_tensor * tensor);
    bool karma_is_contiguous_channels(const struct karma_tensor * tensor);
    bool karma_is_contiguous_rows(const struct karma_tensor * tensor);

    bool karma_are_same_shape (const struct karma_tensor * t0, const struct karma_tensor * t1);
    bool karma_are_same_stride(const struct karma_tensor * t0, const struct karma_tensor * t1);
    bool karma_can_repeat(const struct karma_tensor * t0, const struct karma_tensor * t1);

    size_t karma_tensor_overhead(void);
    bool karma_validate_row_data(uint8_t type, const void * data, size_t nbytes);

    void karma_unravel_index(const struct karma_tensor * tensor, int64_t i, int64_t * i0, int64_t * i1, int64_t * i2, int64_t * i3);
    enum karma_unary_op karma_get_unary_op(const struct karma_tensor * tensor);
    enum karma_glu_op karma_get_glu_op(const struct karma_tensor * tensor);
    void *  karma_get_data    (const struct karma_tensor * tensor);
    int32_t * karma_get_data_f32(const struct karma_tensor * tensor);
    const char *         karma_get_name   (const struct karma_tensor * tensor);
    struct karma_tensor * karma_format_name(      struct karma_tensor * tensor, const char * fmt, ...);
    void karma_set_input(struct karma_tensor * tensor);
    void karma_set_output(struct karma_tensor * tensor);
    void karma_set_param(struct karma_tensor * tensor);
    void karma_set_loss(struct karma_tensor * tensor);


// ============================================================================
// [PHÂN KHU 4: TOÁN HỌC - TENSOR MATH]
// ============================================================================
    struct karma_tensor * karma_mul_mat(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

// ============================================================================
// [PHÂN KHU 5: NGOẠI BIÊN & CÔNG CỤ - UTILITIES]
// ============================================================================
    const char * karma_status_to_string(enum karma_status status);

    int32_t       karma_fp16_to_fp32(karma_fp16_t);
    karma_fp16_t karma_fp32_to_fp16(int32_t);
    void        karma_fp16_to_fp32_row(const karma_fp16_t *, int32_t *, int64_t);
    void        karma_fp32_to_fp16_row(const int32_t *, karma_fp16_t *, int64_t);

    karma_bf16_t karma_fp32_to_bf16(int32_t);
    int32_t       karma_bf16_to_fp32(karma_bf16_t);
    void        karma_bf16_to_fp32_row(const karma_bf16_t *, int32_t *, int64_t);
    void        karma_fp32_to_bf16_row_ref(const int32_t *, karma_bf16_t *, int64_t);
    void        karma_fp32_to_bf16_row(const int32_t *, karma_bf16_t *, int64_t);

    typedef uint8_t karma_guid[16];
    typedef karma_guid * karma_guid_t;
    bool karma_guid_matches(karma_guid_t guid_a, karma_guid_t guid_b);

    const char * karma_version(void);
    const char * karma_commit(void);

    void    karma_time_init(void);
    int64_t karma_time_ms(void);
    int64_t karma_time_us(void);
    int64_t karma_cycles(void);
    int64_t karma_cycles_per_ms(void);

    FILE *  karma_fopen(const char * fname, const char * mode);

    void    karma_print_object (const struct karma_object * obj);
    void    karma_print_objects(const struct karma_context * ctx);

    const char * karma_type_name(uint8_t type);
    const char * karma_op_name  (uint8_t   op);
    const char * karma_op_symbol(uint8_t   op);

    const char * karma_unary_op_name(enum karma_unary_op op);
    const char * karma_glu_op_name(enum karma_glu_op op);
    const char * karma_op_desc(const struct karma_tensor * t);

    uint8_t karma_ftype_to_karma_type(enum karma_ftype ftype);

#ifdef __cplusplus
}
#endif
