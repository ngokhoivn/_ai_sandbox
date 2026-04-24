// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#include "raksha_dharma.h"
#include "kaya/alaya/alaya_mandala.h"

// [VACA_INVARIANT] Branchless Allocator O(1) via Function Pointers
static inline struct karma_tensor* karma_alloc_branchless(struct karma_context* ctx, struct karma_tensor* a, bool inplace) {
    typedef struct karma_tensor* (*alloc_fn_t)(struct karma_context*, const struct karma_tensor*);
    alloc_fn_t fns[2] = { (alloc_fn_t)karma_dup_tensor, (alloc_fn_t)karma_view_tensor };
    return fns[inplace](ctx, a);
}

// karma_dup

struct karma_tensor * karma_add1_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        bool                  inplace) {
    KARMA_ASSERT(karma_is_scalar(b));
    KARMA_ASSERT(karma_is_padded_1d(a));

    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    result->op     = KARMA_OP_ADD1;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

struct karma_tensor * karma_add1(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    return karma_add1_impl(ctx, a, b, false);
}

struct karma_tensor * karma_add1_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    return karma_add1_impl(ctx, a, b, true);
}

// karma_acc

struct karma_tensor * karma_acc_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        size_t                nb1,
        size_t                nb2,
        size_t                nb3,
        size_t                offset,
        bool                  inplace) {
    KARMA_ASSERT(karma_nelements(b) <= karma_nelements(a));
    KARMA_ASSERT(karma_is_contiguous(a));
    KARMA_ASSERT(a->type == KARMA_TYPE_F32);
    KARMA_ASSERT(b->type == KARMA_TYPE_F32);

    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    int32_t params[] = { nb1, nb2, nb3, offset, inplace };
    karma_set_op_params(result, params, sizeof(params));

    result->op     = KARMA_OP_ACC;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

struct karma_tensor * karma_acc(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        size_t                nb1,
        size_t                nb2,
        size_t                nb3,
        size_t                offset) {
    return karma_acc_impl(ctx, a, b, nb1, nb2, nb3, offset, false);
}

struct karma_tensor * karma_acc_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        size_t                nb1,
        size_t                nb2,
        size_t                nb3,
        size_t                offset) {
    return karma_acc_impl(ctx, a, b, nb1, nb2, nb3, offset, true);
}

// karma_sub

struct karma_tensor * karma_sum(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    struct karma_tensor * result = karma_new_tensor_1d(ctx, a->type, 1);

    result->op     = KARMA_OP_SUM;
    result->src[0] = a;

    return result;
}

// karma_sum_rows

struct karma_tensor * karma_sum_rows(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    int64_t ne[KARMA_MAX_DIMS] = { 1 };
    for (int i = 1; i < KARMA_MAX_DIMS; ++i) {
        ne[i] = a->ne[i];
    }

    struct karma_tensor * result = karma_new_tensor(ctx, a->type, KARMA_MAX_DIMS, ne);

    result->op     = KARMA_OP_SUM_ROWS;
    result->src[0] = a;

    return result;
}

// karma_cumsum

struct karma_tensor * karma_cumsum(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    KARMA_ASSERT(a->type == KARMA_TYPE_F32);

    struct karma_tensor * result = karma_dup_tensor(ctx, a);

    result->op     = KARMA_OP_CUMSUM;
    result->src[0] = a;

    return result;
}

// karma_mean

struct karma_tensor * karma_mean(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    int64_t ne[4] = { 1, a->ne[1], a->ne[2], a->ne[3] };
    struct karma_tensor * result = karma_new_tensor(ctx, KARMA_TYPE_F32, 4, ne);

    result->op     = KARMA_OP_MEAN;
    result->src[0] = a;

    return result;
}

// karma_argmax

struct karma_tensor * karma_argmax(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    KARMA_ASSERT(karma_is_matrix(a));
    KARMA_ASSERT(a->ne[0] <= INT32_MAX);

    struct karma_tensor * result = karma_new_tensor_1d(ctx, KARMA_TYPE_I32, a->ne[1]);

    result->op     = KARMA_OP_ARGMAX;
    result->src[0] = a;

    return result;
}

// karma_count_equal

struct karma_tensor * karma_count_equal(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    KARMA_ASSERT(karma_are_same_shape(a, b));

    struct karma_tensor * result = karma_new_tensor_1d(ctx, KARMA_TYPE_I64, 1);

    result->op     = KARMA_OP_COUNT_EQUAL;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

// karma_repeat

struct karma_tensor * karma_mul_mat(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    KARMA_ASSERT(karma_can_mul_mat(a, b));
    KARMA_ASSERT(!karma_is_transposed(a));

    const int64_t ne[4] = { a->ne[1], b->ne[1], b->ne[2], b->ne[3] };
    struct karma_tensor * result = karma_new_tensor(ctx, KARMA_TYPE_F32, 4, ne);

    result->op     = KARMA_OP_MUL_MAT;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

void karma_mul_mat_set_prec(
        struct karma_tensor * a,
        enum karma_prec       prec) {
    KARMA_ASSERT(a->op == KARMA_OP_MUL_MAT);

    const int32_t prec_i32 = (int32_t) prec;

    karma_set_op_params_i32(a, 0, prec_i32);
}

// karma_mul_mat_id

/*
    c = karma_mul_mat_id(ctx, as, b, ids);

    as  -> [cols, rows, n_expert]
    b   -> [cols, n_expert_used, n_tokens]
    ids -> [n_expert_used, n_tokens] (i32)
    c   -> [rows, n_expert_used, n_tokens]

    in b, n_expert_used can be broadcasted to match the n_expert_used of ids

    c ~= as[:,:,i] @ b[:,i%r,t], i = ids[e,t] for all e,t in ids
*/
struct karma_tensor * karma_mul_mat_id(
        struct karma_context * ctx,
        struct karma_tensor  * as,
        struct karma_tensor  * b,
        struct karma_tensor  * ids) {
    KARMA_ASSERT(!karma_is_transposed(as));
    KARMA_ASSERT(ids->type == KARMA_TYPE_I32);

    KARMA_ASSERT(as->ne[3] == 1); // as is 3d (one matrix per expert)
    KARMA_ASSERT(b->ne[3] == 1); // b is 3d
    KARMA_ASSERT(ids->ne[2] == 1 & ids->ne[3] == 1); // ids is 2d
    KARMA_ASSERT(ids->ne[1] == b->ne[2]); // must have an expert list per b row
    KARMA_ASSERT(as->ne[0] == b->ne[0]); // can_mul_mat
    KARMA_ASSERT(ids->ne[0] % b->ne[1] == 0); // can broadcast

    const int64_t ne[4] = { as->ne[1], ids->ne[0], b->ne[2], 1 };
    struct karma_tensor * result = karma_new_tensor(ctx, KARMA_TYPE_F32, 4, ne);

    result->op     = KARMA_OP_MUL_MAT_ID;
    result->src[0] = as;
    result->src[1] = b;
    result->src[2] = ids;

    return result;
}

// karma_out_prod

static inline bool karma_can_out_prod(const struct karma_tensor * t0, const struct karma_tensor * t1) {
    static_assert(KARMA_MAX_DIMS == 4, "KARMA_MAX_DIMS is not 4 - update this function");

    return (t0->ne[1] == t1->ne[1])   &
           (t1->ne[2]%t0->ne[2] == 0) & // verify t0 is broadcastable
           (t1->ne[3]%t0->ne[3] == 0);
}

struct karma_tensor * karma_out_prod(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    KARMA_ASSERT(karma_can_out_prod(a, b));
    KARMA_ASSERT(!karma_is_transposed(a));

    // a is broadcastable to b for ne[2] and ne[3] -> use b->ne[2] and b->ne[3]
    const int64_t ne[4] = { a->ne[0], b->ne[0], b->ne[2], b->ne[3] };
    struct karma_tensor * result = karma_new_tensor(ctx, KARMA_TYPE_F32, 4, ne);

    result->op     = KARMA_OP_OUT_PROD;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

// karma_scale

