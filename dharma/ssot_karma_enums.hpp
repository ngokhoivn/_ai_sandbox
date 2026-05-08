// @dukkha: Từ Điển Khái Niệm (Tầng Ý Niệm) - Data Layout Decoupling
// Tệp này chỉ chứa định nghĩa trạng thái tĩnh (Enums) để tái sử dụng toàn cục
// mà không mang theo bất kỳ phụ thuộc nào vào không gian nhớ (Structs).
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

enum karma_status {
        KARMA_STATUS_ALLOC_FAILED = -2,
        KARMA_STATUS_FAILED = -1,
        KARMA_STATUS_SUCCESS = 0,
        KARMA_STATUS_ABORTED = 1,
    };

    enum karma_type {        KARMA_TYPE_F32     = 0,
        KARMA_TYPE_F16     = 1,
        KARMA_TYPE_I8      = 24,
        KARMA_TYPE_I16     = 25,
        KARMA_TYPE_I32     = 26,
        KARMA_TYPE_I64     = 27,
        KARMA_TYPE_F64     = 28,
        KARMA_TYPE_COUNT   = 42,
    };

    enum karma_prec {
        KARMA_PREC_DEFAULT =  0, // stored as karma_tensor.op_params, 0 by default
        KARMA_PREC_F32     = 10,
    };

    enum karma_ftype {        KARMA_FTYPE_UNKNOWN        = -1,
        KARMA_FTYPE_ALL_F32        = 0,
        KARMA_FTYPE_MOSTLY_F16     = 1,  // except 1d tensors
    };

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
        KARMA_OP_CONV_1D,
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


    enum karma_op_pool {
        KARMA_OP_POOL_MAX,
        KARMA_OP_POOL_AVG,
        KARMA_OP_POOL_COUNT,
    };


    enum karma_scale_mode {
        KARMA_SCALE_MODE_NEAREST  = 0,
        KARMA_SCALE_MODE_BILINEAR = 1,
        KARMA_SCALE_MODE_BICUBIC  = 2,

        KARMA_SCALE_MODE_COUNT
    };


    enum karma_scale_flag {
        KARMA_SCALE_FLAG_ALIGN_CORNERS = (1 << 8),
        KARMA_SCALE_FLAG_ANTIALIAS     = (1 << 9),
    };

    enum karma_sort_order {
        KARMA_SORT_ORDER_ASC,
        KARMA_SORT_ORDER_DESC,
    };


enum karma_cgraph_eval_order {
  KARMA_CGRAPH_EVAL_ORDER_LEFT_TO_RIGHT = 0,
  KARMA_CGRAPH_EVAL_ORDER_RIGHT_TO_LEFT,
  KARMA_CGRAPH_EVAL_ORDER_COUNT
};

// --- 2. THUỘC TÍNH KÍCH HOẠT VÀ LỚP NƠ RON (NETWORK ENUMS) ---
enum Paccaya {
    LOGISTIC, RELU, RELIE, LINEAR, RAMP, TANH, PLSE, LEAKY, ELU, LOGGY, STAIR, HARDTAN, LHTAN, SELU
};

enum Dhatu_Type {
    CONVOLUTIONAL, DECONVOLUTIONAL, CONNECTED, MAXPOOL, SOFTMAX, DETECTION, DROPOUT, CROP, ROUTE, COST, NORMALIZATION, AVGPOOL, LOCAL, SHORTCUT, ACTIVE, RNN, GRU, LSTM, CRNN, BATCHNORM, NETWORK, XNOR, REGION, YOLO, ISEG, REORG, UPSAMPLE, LOGXENT, L2NORM, BLANK
};

// scheduling priorities
enum karma_sched_priority {
    KARMA_SCHED_PRIO_LOW = -1,
    KARMA_SCHED_PRIO_NORMAL,
    KARMA_SCHED_PRIO_MEDIUM,
    KARMA_SCHED_PRIO_HIGH,
    KARMA_SCHED_PRIO_REALTIME
};

// Thiết chế Bardo chỉ thừa nhận 1 Luồng CPU cốt tủy
enum karma_backend_dev_type {
    KARMA_BACKEND_DEVICE_TYPE_CPU,
    // ĐÃ LÓC THỊT: GPU, IGPU, META
};

#ifdef __cplusplus
}
#endif
