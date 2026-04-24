// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#include "raksha_dharma.h"
#include "kaya/alaya/alaya_mandala.h"

// [VACA_INVARIANT] Branchless Allocator O(1) via Function Pointers
static inline struct karma_tensor* karma_alloc_branchless(struct karma_context* ctx, struct karma_tensor* a, int32_t inplace) {
    typedef struct karma_tensor* (*alloc_fn_t)(struct karma_context*, const struct karma_tensor*);
    alloc_fn_t fns[2] = { (alloc_fn_t)karma_dup_tensor, (alloc_fn_t)karma_view_tensor };
    return fns[inplace](ctx, a);
}

// karma_dup

struct karma_tensor * karma_add_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        int32_t                  inplace) {
    KARMA_ASSERT(karma_can_repeat(b, a));

    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    result->op     = KARMA_OP_ADD;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

struct karma_tensor * karma_add(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    return karma_add_impl(ctx, a, b, false);
}

struct karma_tensor * karma_add_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    return karma_add_impl(ctx, a, b, true);
}

// karma_add_cast

static struct karma_tensor * karma_add_cast_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        enum   karma_type      type) {
    // TODO: support less-strict constraint
    //       KARMA_ASSERT(karma_can_repeat(b, a));
    KARMA_ASSERT(karma_can_repeat_rows(b, a));

    // currently only supported for quantized input and f16
    KARMA_ASSERT(a->type == KARMA_TYPE_F32 |
                a->type == KARMA_TYPE_F16);

    struct karma_tensor * result = karma_new_tensor(ctx, type, KARMA_MAX_DIMS, a->ne);

    result->op     = KARMA_OP_ADD;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

struct karma_tensor * karma_add_cast(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        enum   karma_type      type) {
    return karma_add_cast_impl(ctx, a, b, type);
}

struct karma_tensor * karma_add_id(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            struct karma_tensor  * ids) {

    KARMA_ASSERT(a->ne[0] == b->ne[0]);
    KARMA_ASSERT(a->ne[1] == ids->ne[0]);
    KARMA_ASSERT(a->ne[2] == ids->ne[1]);
    KARMA_ASSERT(ids->type == KARMA_TYPE_I32);

    struct karma_tensor * result = karma_dup_tensor(ctx, a);

    result->op     = KARMA_OP_ADD_ID;
    result->src[0] = a;
    result->src[1] = b;
    result->src[2] = ids;

    return result;
}

// karma_add1

struct karma_tensor * karma_sub_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        int32_t                  inplace) {
    KARMA_ASSERT(karma_can_repeat(b, a));

    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    result->op     = KARMA_OP_SUB;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

struct karma_tensor * karma_sub(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    return karma_sub_impl(ctx, a, b, false);
}

struct karma_tensor * karma_sub_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    return karma_sub_impl(ctx, a, b, true);
}

// karma_mul

static struct karma_tensor * karma_mul_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        int32_t                  inplace) {
    KARMA_ASSERT(karma_can_repeat(b, a));

    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    result->op     = KARMA_OP_MUL;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

struct karma_tensor * karma_mul(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    return karma_mul_impl(ctx, a, b, false);
}

struct karma_tensor * karma_mul_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    return karma_mul_impl(ctx, a, b, true);
}

// karma_div

static struct karma_tensor * karma_div_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        int32_t                  inplace) {
    KARMA_ASSERT(karma_can_repeat(b, a));

    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    result->op     = KARMA_OP_DIV;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

struct karma_tensor * karma_div(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    return karma_div_impl(ctx, a, b, false);
}

struct karma_tensor * karma_div_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    return karma_div_impl(ctx, a, b, true);
}

// karma_sqr

static struct karma_tensor * karma_sqr_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                  inplace) {
    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    result->op     = KARMA_OP_SQR;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_sqr(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_sqr_impl(ctx, a, false);
}

struct karma_tensor * karma_sqr_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_sqr_impl(ctx, a, true);
}

// karma_sqrt

static struct karma_tensor * karma_sqrt_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                  inplace) {
    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    result->op     = KARMA_OP_SQRT;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_sqrt(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_sqrt_impl(ctx, a, false);
}

struct karma_tensor * karma_sqrt_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_sqrt_impl(ctx, a, true);
}

// karma_log

static struct karma_tensor * karma_log_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                  inplace) {
    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    result->op     = KARMA_OP_LOG;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_log(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_log_impl(ctx, a, false);
}

struct karma_tensor * karma_log_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_log_impl(ctx, a, true);
}

struct karma_tensor * karma_expm1(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_EXPM1);
}

struct karma_tensor * karma_expm1_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_EXPM1);
}

struct karma_tensor * karma_softplus(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_SOFTPLUS);
}

struct karma_tensor * karma_softplus_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_SOFTPLUS);
}

// karma_sin

static struct karma_tensor * karma_sin_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                  inplace) {
    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    result->op     = KARMA_OP_SIN;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_sin(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_sin_impl(ctx, a, false);
}

struct karma_tensor * karma_sin_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_sin_impl(ctx, a, true);
}

// karma_cos

static struct karma_tensor * karma_cos_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                  inplace) {
    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    result->op     = KARMA_OP_COS;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_cos(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_cos_impl(ctx, a, false);
}

struct karma_tensor * karma_cos_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_cos_impl(ctx, a, true);
}

// karma_sum

struct karma_tensor * karma_abs(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_ABS);
}

struct karma_tensor * karma_abs_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_ABS);
}

// karma_sgn

struct karma_tensor * karma_sgn(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_SGN);
}

struct karma_tensor * karma_sgn_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_SGN);
}

// karma_neg

struct karma_tensor * karma_neg(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_NEG);
}

struct karma_tensor * karma_neg_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_NEG);
}

// karma_step

struct karma_tensor * karma_step(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_STEP);
}

struct karma_tensor * karma_step_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_STEP);
}

// karma_tanh

struct karma_tensor * karma_tanh(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_TANH);
}

struct karma_tensor * karma_tanh_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_TANH);
}

// karma_elu

struct karma_tensor * karma_elu(
    struct karma_context * ctx,
    struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_ELU);
}

struct karma_tensor * karma_elu_inplace(
    struct karma_context * ctx,
    struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_ELU);
}

// karma_relu

struct karma_tensor * karma_relu(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_RELU);
}

struct karma_tensor * karma_relu_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_RELU);
}

// karma_leaky_relu

struct karma_tensor * karma_leaky_relu(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                 negative_slope,
        int32_t                  inplace) {
    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    karma_set_op_params(result, &negative_slope, sizeof(negative_slope));

    result->op     = KARMA_OP_LEAKY_RELU;
    result->src[0] = a;

    return result;
}

// karma_sigmoid

struct karma_tensor * karma_sigmoid(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_SIGMOID);
}

struct karma_tensor * karma_sigmoid_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_SIGMOID);
}

// karma_gelu

struct karma_tensor * karma_gelu(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_GELU);
}

struct karma_tensor * karma_gelu_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_GELU);
}

// karma_floor

struct karma_tensor * karma_floor(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_FLOOR);
}

struct karma_tensor * karma_floor_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_FLOOR);
}

// karma_ceil

struct karma_tensor * karma_ceil(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_CEIL);
}

struct karma_tensor * karma_ceil_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_CEIL);
}

//karma_round

struct karma_tensor * karma_round(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_ROUND);
}

struct karma_tensor * karma_round_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_ROUND);
}

//karma_trunc

struct karma_tensor * karma_trunc(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary(ctx, a, KARMA_UNARY_OP_TRUNC);
}

struct karma_tensor * karma_trunc_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_unary_inplace(ctx, a, KARMA_UNARY_OP_TRUNC);
}





// karma_mul_mat

 inline int32_t karma_can_mul_mat(const struct karma_tensor * t0, const struct karma_tensor * t1) {
    static_assert(KARMA_MAX_DIMS == 4, "KARMA_MAX_DIMS is not 4 - update this function");

    return (t0->ne[0]           == t1->ne[0])  &
           (t1->ne[2]%t0->ne[2] == 0)          & // verify t0 is broadcastable
           (t1->ne[3]%t0->ne[3] == 0);
}

static struct karma_tensor * karma_scale_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                 s,
        int32_t                 b,
        int32_t                  inplace) {
    KARMA_ASSERT(karma_is_padded_1d(a));

    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    int32_t params[2] = { s, b };
    karma_set_op_params(result, &params, sizeof(params));

    result->op     = KARMA_OP_SCALE;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_scale(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                 s) {
    return karma_scale_impl(ctx, a, s, 0.0, false);
}

struct karma_tensor * karma_scale_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                 s) {
    return karma_scale_impl(ctx, a, s, 0.0, true);
}

struct karma_tensor * karma_scale_bias(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                 s,
        int32_t                 b) {
    return karma_scale_impl(ctx, a, s, b, false);
}

struct karma_tensor * karma_scale_bias_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                 s,
        int32_t                 b) {
    return karma_scale_impl(ctx, a, s, b, true);
}

// karma_set

struct karma_tensor * karma_clamp(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                 min,
        int32_t                 max) {
    // TODO: when implement backward, fix this:
    struct karma_tensor * result = karma_view_tensor(ctx, a);

    int32_t params[] = { min, max };
    karma_set_op_params(result, params, sizeof(params));

    result->op     = KARMA_OP_CLAMP;
    result->src[0] = a;

    return result;
}

static int64_t karma_calc_conv_output_size(int64_t ins, int64_t ks, int s, int p, int d) {
    return (ins + 2 * p - d * (ks - 1) - 1) / s + 1;
}

// im2col: [N, IC, IH, IW] => [N, OH, OW, IC*KH*KW]
// a: [OC，IC, KH, KW]
// b: [N, IC, IH, IW]
// result: [N, OH, OW, IC*KH*KW]


// karma_conv_1d


// karma_conv_1d_ph

struct karma_tensor* karma_conv_1d_ph(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        int                   s,
        int                   d) {
    return NULL; // Mocked out to prevent branch
}

// karma_conv_1d_dw


// karma_conv_1d_dw_ph


// karma_conv_transpose_1d

static int64_t karma_calc_conv_transpose_1d_output_size(int64_t ins, int64_t ks, int s, int p, int d) {
    return (ins - 1) * s - 2 * p + d * (ks - 1) + 1;
}



// karma_pool_*

static int64_t karma_calc_pool_output_size(int64_t ins, int ks, int s, int32_t p) {
    return (ins + 2 * p - ks) / s + 1;
}

// karma_tri

static struct karma_tensor * karma_unary_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        enum karma_unary_op    op,
        int32_t                  inplace) {
    KARMA_ASSERT(karma_is_contiguous_rows(a));

    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    karma_set_op_params_i32(result, 0, (int32_t) op);

    result->op     = KARMA_OP_UNARY;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_unary(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        enum karma_unary_op    op) {
    return karma_unary_impl(ctx, a, op, false);
}

struct karma_tensor * karma_unary_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        enum karma_unary_op    op) {
    return karma_unary_impl(ctx, a, op, true);
}

