// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once
#pragma once


#define KARMA_DEPRECATED(func, hint) func __attribute__((deprecated(hint)))

#define KARMA_ATTRIBUTE_FORMAT(...) __attribute__((format(printf, __VA_ARGS__)))


#define KARMA_FILE_MAGIC   0x67676d6c // "karma"
#define KARMA_FILE_VERSION 2


#define KARMA_MAX_DIMS           4
#define KARMA_MAX_PARAMS         2048
#define KARMA_MAX_SRC            10
#define KARMA_MAX_N_THREADS      512
#define KARMA_MAX_OP_PARAMS      64

#ifndef KARMA_MAX_NAME
#   define KARMA_MAX_NAME        64
#endif

#define KARMA_DEFAULT_N_THREADS  4
#define KARMA_DEFAULT_GRAPH_SIZE 2048

#define KARMA_MEM_ALIGN 16

#define KARMA_EXIT_SUCCESS 0
#define KARMA_EXIT_ABORTED 1


#define KARMA_UNUSED(x) (void)(x)
#define KARMA_UNUSED_VARS(...) do { (void)sizeof((__VA_ARGS__, 0)); } while(0)
#define KARMA_PAD(x, n) (((x) + (n) - 1) & ~((n) - 1))

#define KARMA_UNREACHABLE() __builtin_unreachable()
#ifdef __cplusplus
#define KARMA_NORETURN [[noreturn]]
#else
#define KARMA_NORETURN _Noreturn
#endif

#define KARMA_ABORT(...) karma_abort(__FILE__, __LINE__, __VA_ARGS__)
#define KARMA_ASSERT(x) if (!(x)) KARMA_ABORT("KARMA_ASSERT(%s) failed", #x)
#define KARMA_TENSOR_LOCALS_1(type, prefix, pointer, array) \
    const type prefix##0 = karma_get_safe_##array(pointer, 0); \
    KARMA_UNUSED(prefix##0);
#define KARMA_TENSOR_LOCALS_2(type, prefix, pointer, array) \
    KARMA_TENSOR_LOCALS_1    (type, prefix, pointer, array) \
    const type prefix##1 = karma_get_safe_##array(pointer, 1); \
    KARMA_UNUSED(prefix##1);
#define KARMA_TENSOR_LOCALS_3(type, prefix, pointer, array) \
    KARMA_TENSOR_LOCALS_2    (type, prefix, pointer, array) \
    const type prefix##2 = karma_get_safe_##array(pointer, 2); \
    KARMA_UNUSED(prefix##2);
#define KARMA_TENSOR_LOCALS(type, prefix, pointer, array) \
    KARMA_TENSOR_LOCALS_3  (type, prefix, pointer, array) \
    const type prefix##3 = karma_get_safe_##array(pointer, 3); \
    KARMA_UNUSED(prefix##3);

#define KARMA_TENSOR_UNARY_OP_LOCALS \
    KARMA_TENSOR_LOCALS(int64_t, ne0, src0, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb0, src0, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne,  dst,  ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb,  dst,  nb)

#define KARMA_TENSOR_BINARY_OP_LOCALS \
    KARMA_TENSOR_LOCALS(int64_t, ne0, src0, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb0, src0, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne1, src1, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb1, src1, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne,  dst,  ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb,  dst,  nb)

#define KARMA_TENSOR_TERNARY_OP_LOCALS \
    KARMA_TENSOR_LOCALS(int64_t, ne0, src0, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb0, src0, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne1, src1, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb1, src1, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne2, src2, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb2, src2, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne,  dst,  ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb,  dst,  nb)

#define KARMA_TENSOR_BINARY_OP_LOCALS01 \
    KARMA_TENSOR_LOCALS(int64_t, ne0, src0, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb0, src0, nb) \
    KARMA_TENSOR_LOCALS(int64_t, ne1, src1, ne) \
    KARMA_TENSOR_LOCALS(size_t,  nb1, src1, nb)

#ifdef  __cplusplus
extern "C" {
#endif

    // Function type used in fatal error callbacks
    typedef void (*karma_abort_callback_t)(const char * error_message);

    // Set the abort callback (passing null will restore original abort functionality: printing a message to stdout)
    // Returns the old callback for chaining
    karma_abort_callback_t karma_set_abort_callback(karma_abort_callback_t callback);

    KARMA_NORETURN KARMA_ATTRIBUTE_FORMAT(3, 4)
    void karma_abort(const char * file, int line, const char * fmt, ...);

    enum karma_status {
        KARMA_STATUS_ALLOC_FAILED = -2,
        KARMA_STATUS_FAILED = -1,
        KARMA_STATUS_SUCCESS = 0,
        KARMA_STATUS_ABORTED = 1,
    };

    // get karma_status name string
    const char * karma_status_to_string(enum karma_status status);

    // ieee 754-2008 half-precision float16
    // todo: make this not an integral type
    typedef uint16_t karma_fp16_t;
    int32_t       karma_fp16_to_fp32(karma_fp16_t);
    karma_fp16_t karma_fp32_to_fp16(int32_t);
    void        karma_fp16_to_fp32_row(const karma_fp16_t *, int32_t *, int64_t);
    void        karma_fp32_to_fp16_row(const int32_t *, karma_fp16_t *, int64_t);

    // google brain half-precision bfloat16
    typedef struct { uint16_t bits; } karma_bf16_t;
    karma_bf16_t karma_fp32_to_bf16(int32_t);
    int32_t       karma_bf16_to_fp32(karma_bf16_t);  // consider just doing << 16
    void        karma_bf16_to_fp32_row(const karma_bf16_t *, int32_t *, int64_t);
    void        karma_fp32_to_bf16_row_ref(const int32_t *, karma_bf16_t *, int64_t);
    void        karma_fp32_to_bf16_row(const int32_t *, karma_bf16_t *, int64_t);

    struct karma_object;
    struct karma_context;
    struct karma_cgraph;

    // NOTE: always add types at the end of the enum to keep backward compatibility
    enum karma_type {        KARMA_TYPE_F32     = 0,
        KARMA_TYPE_F16     = 1,
        KARMA_TYPE_I8      = 24,
        KARMA_TYPE_I16     = 25,
        KARMA_TYPE_I32     = 26,
        KARMA_TYPE_I64     = 27,
        KARMA_TYPE_F64     = 28,
        KARMA_TYPE_COUNT   = 42,
    };

    // precision
    enum karma_prec {
        KARMA_PREC_DEFAULT =  0, // stored as karma_tensor.op_params, 0 by default
        KARMA_PREC_F32     = 10,
    };

    // model file types
    enum karma_ftype {        KARMA_FTYPE_UNKNOWN        = -1,
        KARMA_FTYPE_ALL_F32        = 0,
        KARMA_FTYPE_MOSTLY_F16     = 1,  // except 1d tensors
    };

    // available tensor operations:
    enum karma_op {
        KARMA_OP_NONE = 0,

        KARMA_OP_DUP,
        KARMA_OP_ADD,
        KARMA_OP_ADD_ID,
        KARMA_OP_ADD1,
        KARMA_OP_ACC,
        KARMA_OP_SUB,
        KARMA_OP_MUL,
        KARMA_OP_DIV,
        KARMA_OP_SQR,
        KARMA_OP_SQRT,
        KARMA_OP_LOG,
        KARMA_OP_SIN,
        KARMA_OP_COS,
        KARMA_OP_SUM,
        KARMA_OP_SUM_ROWS,
        KARMA_OP_CUMSUM,
        KARMA_OP_MEAN,
        KARMA_OP_ARGMAX,
        KARMA_OP_COUNT_EQUAL,
        KARMA_OP_REPEAT,
        KARMA_OP_REPEAT_BACK,
        KARMA_OP_CONCAT,
        KARMA_OP_SILU_BACK,
        KARMA_OP_NORM, // normalize

        KARMA_OP_MUL_MAT,
        KARMA_OP_MUL_MAT_ID,
        KARMA_OP_OUT_PROD,

        KARMA_OP_SCALE,
        KARMA_OP_SET,
        KARMA_OP_CPY,
        KARMA_OP_CONT,
        KARMA_OP_RESHAPE,
        KARMA_OP_VIEW,
        KARMA_OP_PERMUTE,
        KARMA_OP_TRANSPOSE,
        KARMA_OP_GET_ROWS,
        KARMA_OP_GET_ROWS_BACK,
        KARMA_OP_SET_ROWS,
        KARMA_OP_DIAG,
        KARMA_OP_DIAG_MASK_INF,
        KARMA_OP_DIAG_MASK_ZERO,
        KARMA_OP_CLAMP,
        KARMA_OP_CONV_TRANSPOSE_1D,
        KARMA_OP_LEAKY_RELU,
        KARMA_OP_TRI,
        KARMA_OP_FILL,

        KARMA_OP_SOLVE_TRI,

        KARMA_OP_UNARY,

        KARMA_OP_MAP_CUSTOM1,
        KARMA_OP_MAP_CUSTOM2,
        KARMA_OP_MAP_CUSTOM3,

        KARMA_OP_CUSTOM,



        KARMA_OP_COUNT,
    };

    enum karma_unary_op {
        KARMA_UNARY_OP_ABS,
        KARMA_UNARY_OP_SGN,
        KARMA_UNARY_OP_NEG,
        KARMA_UNARY_OP_STEP,
        KARMA_UNARY_OP_TANH,
        KARMA_UNARY_OP_ELU,
        KARMA_UNARY_OP_RELU,
        KARMA_UNARY_OP_SIGMOID,
        KARMA_UNARY_OP_GELU,
        KARMA_UNARY_OP_GELU_QUICK,
        KARMA_UNARY_OP_SILU,
        KARMA_UNARY_OP_HARDSWISH,
        KARMA_UNARY_OP_HARDSIGMOID,
        KARMA_UNARY_OP_EXP,
        KARMA_UNARY_OP_EXPM1,
        KARMA_UNARY_OP_SOFTPLUS,
        KARMA_UNARY_OP_GELU_ERF,
        KARMA_UNARY_OP_XIELU,
        KARMA_UNARY_OP_FLOOR,
        KARMA_UNARY_OP_CEIL,
        KARMA_UNARY_OP_ROUND,
        KARMA_UNARY_OP_TRUNC,

        KARMA_UNARY_OP_COUNT,
    };

    enum karma_glu_op {
        KARMA_GLU_OP_REGLU,
        KARMA_GLU_OP_GEGLU,
        KARMA_GLU_OP_SWIGLU,
        KARMA_GLU_OP_SWIGLU_OAI,
        KARMA_GLU_OP_GEGLU_ERF,
        KARMA_GLU_OP_GEGLU_QUICK,

        KARMA_GLU_OP_COUNT,
    };

    enum karma_object_type {
        KARMA_OBJECT_TYPE_TENSOR,
        KARMA_OBJECT_TYPE_GRAPH,
        KARMA_OBJECT_TYPE_WORK_BUFFER
    };

    enum karma_log_level {
        KARMA_LOG_LEVEL_NONE  = 0,
        KARMA_LOG_LEVEL_DEBUG = 1,
        KARMA_LOG_LEVEL_INFO  = 2,
        KARMA_LOG_LEVEL_WARN  = 3,
        KARMA_LOG_LEVEL_ERROR = 4,
        KARMA_LOG_LEVEL_CONT  = 5, // append previous log
    };

    // this tensor...
    enum karma_tensor_flag {
        KARMA_TENSOR_FLAG_INPUT   =  1, // ...is an input for the KARMA compute graph
        KARMA_TENSOR_FLAG_OUTPUT  =  2, // ...is an output for the KARMA compute graph
        KARMA_TENSOR_FLAG_PARAM   =  4, // ...contains trainable parameters
        KARMA_TENSOR_FLAG_LOSS    =  8, // ...defines loss for numerical optimization (multiple loss tensors add up)
        KARMA_TENSOR_FLAG_COMPUTE = 16, // ...must be computed
    };

    enum karma_tri_type {
        KARMA_TRI_TYPE_UPPER_DIAG = 0,
        KARMA_TRI_TYPE_UPPER      = 1,
        KARMA_TRI_TYPE_LOWER_DIAG = 2,
        KARMA_TRI_TYPE_LOWER      = 3
    };

    struct karma_init_params {
        // memory pool
        size_t mem_size;   // bytes
        void * mem_buffer; // if NULL, memory will be allocated internally
        bool   no_alloc;   // don't allocate memory for the tensor data
    };

    // n-dimensional tensor
    struct karma_tensor {
        uint8_t type;

        struct karma_backend_buffer * buffer;

        int64_t ne[KARMA_MAX_DIMS]; // number of elements
        size_t  nb[KARMA_MAX_DIMS]; // stride in bytes:
                                   // nb[0] = karma_type_size(type)
                                   // nb[1] = nb[0]   * (ne[0] / karma_blck_size(type)) + padding
                                   // nb[i] = nb[i-1] * ne[i-1]

        // compute data
        uint8_t op;

        // op params - allocated as int32_t for alignment
        int32_t op_params[KARMA_MAX_OP_PARAMS / sizeof(int32_t)];

        int32_t flags;

        struct karma_tensor * src[KARMA_MAX_SRC];

        // source tensor and offset for views
        struct karma_tensor * view_src;
        size_t               view_offs;

        void * data;

        char name[KARMA_MAX_NAME];


        char padding[8];
    };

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

    // Abort callback
    // If not NULL, called before karma computation
    // If it returns true, the computation is aborted
    typedef bool (*karma_abort_callback)(void * data);


    //
    // GUID
    //

    // GUID types
    typedef uint8_t karma_guid[16];
    typedef karma_guid * karma_guid_t;

    bool karma_guid_matches(karma_guid_t guid_a, karma_guid_t guid_b);

    // misc

    const char * karma_version(void);
    const char * karma_commit(void);

    void    karma_time_init(void); // call this once at the beginning of the program
    int64_t karma_time_ms(void);
    int64_t karma_time_us(void);
    int64_t karma_cycles(void);
    int64_t karma_cycles_per_ms(void);

    // accepts a UTF-8 path, even on Windows
    FILE *  karma_fopen(const char * fname, const char * mode);

    void    karma_print_object (const struct karma_object * obj);
    void    karma_print_objects(const struct karma_context * ctx);

    int64_t karma_nelements (const struct karma_tensor * tensor);
    int64_t karma_nrows     (const struct karma_tensor * tensor);
    size_t  karma_nbytes    (const struct karma_tensor * tensor);
    size_t  karma_nbytes_pad(const struct karma_tensor * tensor); // same as karma_nbytes() but padded to KARMA_MEM_ALIGN

    int64_t karma_blck_size(enum karma_type type);
    size_t  karma_type_size(enum karma_type type);             // size in bytes for all elements in a block
    size_t  karma_row_size (enum karma_type type, int64_t ne); // size in bytes for all elements in a row

    KARMA_DEPRECATED(
    int64_t karma_type_sizef(enum karma_type type), // karma_type_size()/karma_blck_size() as int32_t
    "use karma_row_size() instead");

    const char * karma_type_name(enum karma_type type);
    const char * karma_op_name  (enum karma_op   op);
    const char * karma_op_symbol(enum karma_op   op);

    const char * karma_unary_op_name(enum karma_unary_op op);
    const char * karma_glu_op_name(enum karma_glu_op op);
    const char * karma_op_desc(const struct karma_tensor * t); // unary or op name

    size_t  karma_element_size(const struct karma_tensor * tensor);

    bool    karma_is_quantized(enum karma_type type);

    // TODO: temporary until model loading of karma examples is refactored
    enum karma_type karma_ftype_to_karma_type(enum karma_ftype ftype);

    bool karma_is_transposed(const struct karma_tensor * tensor);
    bool karma_is_permuted  (const struct karma_tensor * tensor);
    bool karma_is_empty     (const struct karma_tensor * tensor);
    bool karma_is_view      (const struct karma_tensor * tensor);
    bool karma_is_scalar    (const struct karma_tensor * tensor);
    bool karma_is_vector    (const struct karma_tensor * tensor);
    bool karma_is_matrix    (const struct karma_tensor * tensor);
    bool karma_is_3d        (const struct karma_tensor * tensor);
    int  karma_n_dims       (const struct karma_tensor * tensor); // returns 1 for scalars

    // returns whether the tensor elements can be iterated over with a flattened index (no gaps, no permutation)
    bool karma_is_contiguous  (const struct karma_tensor * tensor);
    bool karma_is_contiguous_0(const struct karma_tensor * tensor); // same as karma_is_contiguous()
    bool karma_is_contiguous_1(const struct karma_tensor * tensor); // contiguous for dims >= 1
    bool karma_is_contiguous_2(const struct karma_tensor * tensor); // contiguous for dims >= 2

    // returns whether the tensor elements are allocated as one contiguous block of memory (no gaps, but permutation ok)
    bool karma_is_contiguously_allocated(const struct karma_tensor * tensor);

    // true for tensor that is stored in memory as CxWxHxN and has been permuted to WxHxCxN
    bool karma_is_contiguous_channels(const struct karma_tensor * tensor);

    // true if the elements in dimension 0 are contiguous, or there is just 1 block of elements
    bool karma_is_contiguous_rows(const struct karma_tensor * tensor);

    bool karma_are_same_shape (const struct karma_tensor * t0, const struct karma_tensor * t1);
    bool karma_are_same_stride(const struct karma_tensor * t0, const struct karma_tensor * t1);

    bool karma_can_repeat(const struct karma_tensor * t0, const struct karma_tensor * t1);

    // use this to compute the memory overhead of a tensor
    size_t karma_tensor_overhead(void);

    bool karma_validate_row_data(enum karma_type type, const void * data, size_t nbytes);

    // main

    struct karma_context * karma_init (struct karma_init_params params);
    void                  karma_reset(struct karma_context * ctx);
    void                  karma_free (struct karma_context * ctx);

    size_t  karma_used_mem(const struct karma_context * ctx);

    bool    karma_get_no_alloc(struct karma_context * ctx);
    void    karma_set_no_alloc(struct karma_context * ctx, bool no_alloc);

    void *  karma_get_mem_buffer     (const struct karma_context * ctx);
    size_t  karma_get_mem_size       (const struct karma_context * ctx);
    size_t  karma_get_max_tensor_size(const struct karma_context * ctx);

    struct karma_tensor * karma_new_tensor(
            struct karma_context * ctx,
            enum   karma_type type,
            int    n_dims,
            const int64_t *ne);

    struct karma_tensor * karma_new_tensor_1d(
            struct karma_context * ctx,
            enum   karma_type type,
            int64_t ne0);

    struct karma_tensor * karma_new_tensor_2d(
            struct karma_context * ctx,
            enum   karma_type type,
            int64_t ne0,
            int64_t ne1);

    struct karma_tensor * karma_new_tensor_3d(
            struct karma_context * ctx,
            enum   karma_type type,
            int64_t ne0,
            int64_t ne1,
            int64_t ne2);

    struct karma_tensor * karma_new_tensor_4d(
            struct karma_context * ctx,
            enum   karma_type type,
            int64_t ne0,
            int64_t ne1,
            int64_t ne2,
            int64_t ne3);

    void * karma_new_buffer(struct karma_context * ctx, size_t nbytes);


#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif

