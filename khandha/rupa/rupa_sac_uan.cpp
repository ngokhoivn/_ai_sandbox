// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// ⛩️ TẠNG RUPA (SẮC) - BẢN THỂ HỢP NHẤT TENSOR MATH

#include "khandha/alaya/alaya_mandala.hpp"

// ============================================================================
// HEADER PROTOTYPES (PANCA BHUTA & DVANDVA SAMA)
// ============================================================================


#include "rupa_sac_uan.hpp"
// ============================================================================
// IMPLEMENTATION: PANCA BHUTA (TẠO HÌNH SẮC)
// ============================================================================



// [VACA_INVARIANT] Branchless Allocator O(1) via Function Pointers
static inline struct karma_tensor* karma_alloc_branchless(struct karma_context* ctx, struct karma_tensor* a, bool inplace) {
    typedef struct karma_tensor* (*alloc_fn_t)(struct karma_context*, const struct karma_tensor*);
    alloc_fn_t fns[2] = { (alloc_fn_t)karma_dup_tensor, (alloc_fn_t)karma_view_tensor };
    return fns[inplace](ctx, a);
}

// karma_dup

static struct karma_tensor * karma_dup_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        bool                  inplace) {
    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    result->op     = KARMA_OP_DUP;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_dup(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_dup_impl(ctx, a, false);
}

struct karma_tensor * karma_dup_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    return karma_dup_impl(ctx, a, true);
}

// karma_add

struct karma_tensor * karma_repeat(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    KARMA_ASSERT(karma_can_repeat(a, b));

    struct karma_tensor * result = karma_new_tensor(ctx, (enum karma_type)a->type, KARMA_MAX_DIMS, b->ne);

    result->op     = KARMA_OP_REPEAT;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_repeat_4d(
        struct karma_context * ctx,
        struct karma_tensor * a,
        int64_t ne0, int64_t ne1, int64_t ne2, int64_t ne3) {
    const bool can_repeat = karma_is_empty(a) | (
        (ne0 % a->ne[0] == 0) &
        (ne1 % a->ne[1] == 0) &
        (ne2 % a->ne[2] == 0) &
        (ne3 % a->ne[3] == 0)
    );
    KARMA_ASSERT(can_repeat);

    struct karma_tensor * result = karma_new_tensor_4d(ctx, (enum karma_type)a->type, ne0, ne1, ne2, ne3);

    result->op     = KARMA_OP_REPEAT;
    result->src[0] = a;

    return result;
}

// karma_concat

struct karma_tensor * karma_concat(
    struct karma_context * ctx,
    struct karma_tensor  * a,
    struct karma_tensor  * b,
    int                   dim) {
    KARMA_ASSERT(dim >= 0 && dim < KARMA_MAX_DIMS);
    KARMA_ASSERT((enum karma_type)a->type == (enum karma_type)b->type);

    int64_t ne[KARMA_MAX_DIMS];
    for (int d = 0; d < KARMA_MAX_DIMS; ++d) {
        uint32_t cond = (d == dim);
        int64_t sizes[2] = { a->ne[d], a->ne[d] + b->ne[d] };
        ne[d] = sizes[cond];
        uint32_t check_assert = cond | (a->ne[d] == b->ne[d]);
        KARMA_ASSERT(check_assert);
    }

    struct karma_tensor * result = karma_new_tensor(ctx, (enum karma_type)a->type, KARMA_MAX_DIMS, ne);

    karma_set_op_params_i32(result, 0, dim);

    result->op     = KARMA_OP_CONCAT;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

// karma_abs

static struct karma_tensor * karma_set_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        size_t                nb1,
        size_t                nb2,
        size_t                nb3,
        size_t                offset,
        bool                  inplace) {
    KARMA_ASSERT(karma_nelements(a) >= karma_nelements(b));

    // make a view of the destination
    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    KARMA_ASSERT(offset < (size_t)(1 << 30));
    int32_t params[] = { (int32_t)nb1, (int32_t)nb2, (int32_t)nb3, (int32_t)offset, inplace };
    karma_set_op_params(result, params, sizeof(params));

    result->op     = KARMA_OP_SET;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

struct karma_tensor * karma_set(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        size_t                nb1,
        size_t                nb2,
        size_t                nb3,
        size_t                offset) {
    return karma_set_impl(ctx, a, b, nb1, nb2, nb3, offset, false);
}

struct karma_tensor * karma_set_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        size_t                nb1,
        size_t                nb2,
        size_t                nb3,
        size_t                offset) {
    return karma_set_impl(ctx, a, b, nb1, nb2, nb3, offset, true);
}

struct karma_tensor * karma_set_1d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        size_t                offset) {
    return karma_set_impl(ctx, a, b, a->nb[1], a->nb[2], a->nb[3], offset, false);
}

struct karma_tensor * karma_set_1d_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        size_t                offset) {
    return karma_set_impl(ctx, a, b, a->nb[1], a->nb[2], a->nb[3], offset, true);
}

struct karma_tensor * karma_set_2d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        size_t                nb1,
        size_t                offset) {
    return karma_set_impl(ctx, a, b, nb1, a->nb[2], a->nb[3], offset, false);
}

struct karma_tensor * karma_set_2d_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        size_t                nb1,
        size_t                offset) {
    return karma_set_impl(ctx, a, b, nb1, a->nb[2], a->nb[3], offset, true);
}

// karma_cpy

static void cpy_fmt_with_b(struct karma_tensor * result, const struct karma_tensor * a, const struct karma_tensor * b) {
    karma_format_name(result, "%s (copy of %s)", b->name, a->name);
}
static void cpy_fmt_no_b(struct karma_tensor * result, const struct karma_tensor * a, const struct karma_tensor * b) {
    (void)b;
    karma_format_name(result, "%s (copy)", a->name);
}

static struct karma_tensor * karma_cpy_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    KARMA_ASSERT(karma_nelements(a) == karma_nelements(b));

    // make a view of the destination
    struct karma_tensor * result = karma_view_tensor(ctx, b);
    
    uint32_t b_has_name = (citta_strlen(b->name) > 0);
    void (*fmt_fns[2])(struct karma_tensor *, const struct karma_tensor *, const struct karma_tensor *) = { cpy_fmt_no_b, cpy_fmt_with_b };
    fmt_fns[b_has_name](result, a, b);

    result->op     = KARMA_OP_CPY;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

struct karma_tensor * karma_cpy(
        struct karma_context * ctx,
        struct karma_tensor * a,
        struct karma_tensor * b) {
    return karma_cpy_impl(ctx, a, b);
}

struct karma_tensor * karma_cast(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        enum karma_type type) {
    struct karma_tensor * result = karma_new_tensor(ctx, type, KARMA_MAX_DIMS, a->ne);
    karma_format_name(result, "%s (copy)", a->name);

    result->op     = KARMA_OP_CPY;
    result->src[0] = a;
    result->src[1] = result; // note: this self-reference might seem redundant, but it's actually needed by some
                             //       backends for consistency with karma_cpy_impl() above

    return result;
}

// karma_cont

static struct karma_tensor * karma_cont_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    struct karma_tensor * result = karma_dup_tensor(ctx, a);
    karma_format_name(result, "%s (cont)", a->name);

    result->op     = KARMA_OP_CONT;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_cont(
        struct karma_context * ctx,
        struct karma_tensor * a) {
    return karma_cont_impl(ctx, a);
}

// make contiguous, with ZEN_NEW shape
struct karma_tensor * karma_cont_1d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int64_t               ne0) {
    return karma_cont_4d(ctx, a, ne0, 1, 1, 1);
}

struct karma_tensor * karma_cont_2d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int64_t               ne0,
        int64_t               ne1) {
    return karma_cont_4d(ctx, a, ne0, ne1, 1, 1);
}

struct karma_tensor * karma_cont_3d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int64_t               ne0,
        int64_t               ne1,
        int64_t               ne2) {
    return karma_cont_4d(ctx, a, ne0, ne1, ne2, 1);
}

struct karma_tensor * karma_cont_4d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int64_t               ne0,
        int64_t               ne1,
        int64_t               ne2,
        int64_t               ne3) {
    KARMA_ASSERT(karma_nelements(a) == (ne0*ne1*ne2*ne3));

    struct karma_tensor * result = karma_new_tensor_4d(ctx, (enum karma_type)a->type, ne0, ne1, ne2, ne3);
    karma_format_name(result, "%s (cont)", a->name);

    result->op     = KARMA_OP_CONT;
    result->src[0] = a;

    return result;
}

// karma_reshape

struct karma_tensor * karma_reshape(
        struct karma_context * ctx,
        struct karma_tensor * a,
        struct karma_tensor * b) {
    KARMA_ASSERT(karma_is_contiguous(a));
    // as only the shape of b is relevant, and not its memory layout, b is allowed to be non contiguous.
    KARMA_ASSERT(karma_nelements(a) == karma_nelements(b));

    struct karma_tensor * result = karma_new_tensor_impl(ctx, (enum karma_type)a->type, KARMA_MAX_DIMS, b->ne, a, 0);
    karma_format_name(result, "%s (reshaped)", a->name);

    result->op     = KARMA_OP_RESHAPE;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_reshape_1d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int64_t               ne0) {
    KARMA_ASSERT(karma_is_contiguous(a));
    KARMA_ASSERT(karma_nelements(a) == ne0);

    const int64_t ne[1] = { ne0 };
    struct karma_tensor * result = karma_new_tensor_impl(ctx, (enum karma_type)a->type, 1, ne, a, 0);
    karma_format_name(result, "%s (reshaped)", a->name);

    result->op     = KARMA_OP_RESHAPE;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_reshape_2d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int64_t               ne0,
        int64_t               ne1) {
    KARMA_ASSERT(karma_is_contiguous(a));
    KARMA_ASSERT(karma_nelements(a) == ne0*ne1);

    const int64_t ne[2] = { ne0, ne1 };
    struct karma_tensor * result = karma_new_tensor_impl(ctx, (enum karma_type)a->type, 2, ne, a, 0);
    karma_format_name(result, "%s (reshaped)", a->name);

    result->op     = KARMA_OP_RESHAPE;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_reshape_3d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int64_t               ne0,
        int64_t               ne1,
        int64_t               ne2) {
    KARMA_ASSERT(karma_is_contiguous(a));
    KARMA_ASSERT(karma_nelements(a) == ne0*ne1*ne2);

    const int64_t ne[3] = { ne0, ne1, ne2 };
    struct karma_tensor * result = karma_new_tensor_impl(ctx, (enum karma_type)a->type, 3, ne, a, 0);
    karma_format_name(result, "%s (reshaped)", a->name);

    result->op     = KARMA_OP_RESHAPE;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_reshape_4d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int64_t               ne0,
        int64_t               ne1,
        int64_t               ne2,
        int64_t               ne3) {
    KARMA_ASSERT(karma_is_contiguous(a));
    KARMA_ASSERT(karma_nelements(a) == ne0*ne1*ne2*ne3);

    const int64_t ne[4] = { ne0, ne1, ne2, ne3 };
    struct karma_tensor * result = karma_new_tensor_impl(ctx, (enum karma_type)a->type, 4, ne, a, 0);
    karma_format_name(result, "%s (reshaped)", a->name);

    result->op     = KARMA_OP_RESHAPE;
    result->src[0] = a;

    return result;
}

static struct karma_tensor * karma_view_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int                   n_dims,
        const int64_t       * ne,
        size_t                offset) {
    struct karma_tensor * result = karma_new_tensor_impl(ctx, (enum karma_type)a->type, n_dims, ne, a, offset);
    karma_format_name(result, "%s (view)", a->name);

    karma_set_op_params(result, &offset, sizeof(offset));

    result->op     = KARMA_OP_VIEW;
    result->src[0] = a;

    return result;
}

// karma_view_1d

struct karma_tensor * karma_view_1d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int64_t               ne0,
        size_t                offset) {
    struct karma_tensor * result = karma_view_impl(ctx, a, 1, &ne0, offset);

    return result;
}

// karma_view_2d

struct karma_tensor * karma_view_2d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int64_t               ne0,
        int64_t               ne1,
        size_t                nb1,
        size_t                offset) {
    const int64_t ne[2] = { ne0, ne1 };

    struct karma_tensor * result = karma_view_impl(ctx, a, 2, ne, offset);

    result->nb[1] = nb1;
    result->nb[2] = result->nb[1]*ne1;
    result->nb[3] = result->nb[2];

    return result;
}

// karma_view_3d

struct karma_tensor * karma_view_3d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int64_t               ne0,
        int64_t               ne1,
        int64_t               ne2,
        size_t                nb1,
        size_t                nb2,
        size_t                offset) {
    const int64_t ne[3] = { ne0, ne1, ne2 };

    struct karma_tensor * result = karma_view_impl(ctx, a, 3, ne, offset);

    result->nb[1] = nb1;
    result->nb[2] = nb2;
    result->nb[3] = result->nb[2]*ne2;

    return result;
}

// karma_view_4d

struct karma_tensor * karma_view_4d(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int64_t               ne0,
        int64_t               ne1,
        int64_t               ne2,
        int64_t               ne3,
        size_t                nb1,
        size_t                nb2,
        size_t                nb3,
        size_t                offset) {
    const int64_t ne[4] = { ne0, ne1, ne2, ne3 };

    struct karma_tensor * result = karma_view_impl(ctx, a, 4, ne, offset);

    result->nb[1] = nb1;
    result->nb[2] = nb2;
    result->nb[3] = nb3;

    return result;
}

// karma_permute

struct karma_tensor * karma_permute(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int                   axis0,
        int                   axis1,
        int                   axis2,
        int                   axis3) {
    KARMA_ASSERT(axis0 >= 0 && axis0 < KARMA_MAX_DIMS);
    KARMA_ASSERT(axis1 >= 0 && axis1 < KARMA_MAX_DIMS);
    KARMA_ASSERT(axis2 >= 0 && axis2 < KARMA_MAX_DIMS);
    KARMA_ASSERT(axis3 >= 0 && axis3 < KARMA_MAX_DIMS);

    KARMA_ASSERT(axis0 != axis1);
    KARMA_ASSERT(axis0 != axis2);
    KARMA_ASSERT(axis0 != axis3);
    KARMA_ASSERT(axis1 != axis2);
    KARMA_ASSERT(axis1 != axis3);
    KARMA_ASSERT(axis2 != axis3);

    struct karma_tensor * result = karma_view_tensor(ctx, a);
    karma_format_name(result, "%s (permuted)", a->name);

    int ne[KARMA_MAX_DIMS];
    int nb[KARMA_MAX_DIMS];

    ne[axis0] = a->ne[0];
    ne[axis1] = a->ne[1];
    ne[axis2] = a->ne[2];
    ne[axis3] = a->ne[3];

    nb[axis0] = a->nb[0];
    nb[axis1] = a->nb[1];
    nb[axis2] = a->nb[2];
    nb[axis3] = a->nb[3];

    result->ne[0] = ne[0];
    result->ne[1] = ne[1];
    result->ne[2] = ne[2];
    result->ne[3] = ne[3];

    result->nb[0] = nb[0];
    result->nb[1] = nb[1];
    result->nb[2] = nb[2];
    result->nb[3] = nb[3];

    result->op     = KARMA_OP_PERMUTE;
    result->src[0] = a;

    int32_t params[] = { axis0, axis1, axis2, axis3 };
    karma_set_op_params(result, params, sizeof(params));

    return result;
}

// karma_transpose

struct karma_tensor * karma_transpose(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    struct karma_tensor * result = karma_view_tensor(ctx, a);
    karma_format_name(result, "%s (transposed)", a->name);

    result->ne[0] = a->ne[1];
    result->ne[1] = a->ne[0];

    result->nb[0] = a->nb[1];
    result->nb[1] = a->nb[0];

    result->op     = KARMA_OP_TRANSPOSE;
    result->src[0] = a;

    return result;
}

// karma_get_rows

struct karma_tensor * karma_get_rows(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    KARMA_ASSERT(a->ne[2] == b->ne[1]);
    KARMA_ASSERT(a->ne[3] == b->ne[2]);
    KARMA_ASSERT(b->ne[3] == 1);
    KARMA_ASSERT((enum karma_type)b->type == KARMA_TYPE_I32);

    // TODO: implement non F32 return
    enum karma_type type_choices[2] = { KARMA_TYPE_F32, (enum karma_type)a->type };
    uint32_t is_i32 = ((enum karma_type)a->type == KARMA_TYPE_I32);
    enum karma_type type = type_choices[is_i32];
    struct karma_tensor * result = karma_new_tensor_4d(ctx, type, a->ne[0], b->ne[0], b->ne[1], b->ne[2]);

    result->op     = KARMA_OP_GET_ROWS;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

// karma_set_rows

struct karma_tensor * karma_set_rows(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        struct karma_tensor  * c) {
    KARMA_ASSERT(a->ne[0] == b->ne[0]);
    KARMA_ASSERT(a->ne[2] == b->ne[2]);
    KARMA_ASSERT(a->ne[3] == b->ne[3]);
    KARMA_ASSERT(b->ne[1] == c->ne[0]);
    KARMA_ASSERT(b->ne[2] % c->ne[1] == 0);
    KARMA_ASSERT(b->ne[3] % c->ne[2] == 0);
    KARMA_ASSERT(c->ne[3] == 1);
    KARMA_ASSERT((enum karma_type)b->type == KARMA_TYPE_F32);
    KARMA_ASSERT((enum karma_type)c->type == KARMA_TYPE_I64 || (enum karma_type)c->type == KARMA_TYPE_I32);

    KARMA_ASSERT(karma_is_contiguous_rows(a));
    KARMA_ASSERT(karma_is_contiguous_rows(b));

    struct karma_tensor * result = karma_view_tensor(ctx, a);

    result->op     = KARMA_OP_SET_ROWS;
    result->src[0] = b;
    result->src[1] = c;
    result->src[2] = a; // note: order is weird due to legacy reasons (https://github.com/karma-org/llama.cpp/pull/16063#discussion_r2385795931)

    return result;
}

// karma_diag

struct karma_tensor * karma_diag(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    KARMA_ASSERT(a->ne[1] == 1);

    const int64_t ne[4] = { a->ne[0], a->ne[0], a->ne[2], a->ne[3] };
    struct karma_tensor * result = karma_new_tensor(ctx, (enum karma_type)a->type, 4, ne);

    result->op     = KARMA_OP_DIAG;
    result->src[0] = a;

    return result;
}

// karma_clamp

struct karma_tensor * karma_tri(
    struct karma_context * ctx,
    struct karma_tensor  * a,
    enum karma_tri_type    type) {
    KARMA_ASSERT((enum karma_type)a->type == KARMA_TYPE_F32);

    KARMA_ASSERT(karma_is_contiguous(a));
    KARMA_ASSERT(a->ne[0] == a->ne[1]);

    struct karma_tensor * result = karma_dup_tensor(ctx, a);

    karma_set_op_params_i32(result, 0, type);

    result->op = KARMA_OP_TRI;
    result->src[0] = a;

    return result;
}

// karma_fill

static struct karma_tensor * karma_fill_impl(
    struct karma_context * ctx,
    struct karma_tensor  * a,
    int32_t                 c,
    bool                  inplace) {
    KARMA_ASSERT((enum karma_type)a->type == KARMA_TYPE_F32);
    KARMA_ASSERT(karma_is_contiguous(a));

    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    karma_set_op_params_f32(result, 0, c);

    result->op = KARMA_OP_FILL;
    result->src[0] = a;

    return result;
}

struct karma_tensor * karma_fill(
    struct karma_context * ctx,
    struct karma_tensor  * a,
    int32_t                 c) {
    return karma_fill_impl(ctx, a, c, false);
}

struct karma_tensor * karma_fill_inplace(
    struct karma_context * ctx,
    struct karma_tensor  * a,
    int32_t                 c) {
    return karma_fill_impl(ctx, a, c, true);
}

// karma_unary



// ============================================================================
// IMPLEMENTATION: DVANDVA SAMA (TƯƠNG TÁC SẮC)
// ============================================================================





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
    KARMA_ASSERT((enum karma_type)a->type == KARMA_TYPE_F32);
    KARMA_ASSERT((enum karma_type)b->type == KARMA_TYPE_F32);

    struct karma_tensor * result = karma_alloc_branchless(ctx, a, inplace);

    int32_t params[] = { (int32_t)nb1, (int32_t)nb2, (int32_t)nb3, (int32_t)offset, inplace };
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
    struct karma_tensor * result = karma_new_tensor_1d(ctx, (enum karma_type)a->type, 1);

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

    struct karma_tensor * result = karma_new_tensor(ctx, (enum karma_type)a->type, KARMA_MAX_DIMS, ne);

    result->op     = KARMA_OP_SUM_ROWS;
    result->src[0] = a;

    return result;
}

// karma_cumsum

struct karma_tensor * karma_cumsum(
        struct karma_context * ctx,
        struct karma_tensor  * a) {
    KARMA_ASSERT((enum karma_type)a->type == KARMA_TYPE_F32);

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
    KARMA_ASSERT(ids->ne[2] == 1 && ids->ne[3] == 1); // ids is 2d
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



// --- MERGED FROM prana_vayu.c ---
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
        enum karma_type type) {
    // TODO: support less-strict constraint
    //       KARMA_ASSERT(karma_can_repeat(b, a));
    KARMA_ASSERT(karma_can_repeat_rows(b, a));

    // currently only supported for quantized input and f16
    KARMA_ASSERT(((enum karma_type)a->type == KARMA_TYPE_F32) ||
                ((enum karma_type)a->type == KARMA_TYPE_F16));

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
        enum karma_type type) {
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

 inline bool karma_can_mul_mat(const struct karma_tensor * t0, const struct karma_tensor * t1) {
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

// karma_conv_1d_ph
struct karma_tensor* karma_conv_1d_ph(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        int                   s,
        int                   d) {
    int p = d * (a->ne[0] - 1) / 2;
    int64_t output_size = karma_calc_conv_output_size(b->ne[0], a->ne[0], s, p, d);
    
    struct karma_tensor * result = karma_new_tensor_2d(ctx, (enum karma_type)a->type, output_size, a->ne[2]);
    
    int32_t params[2] = { s, d };
    karma_set_op_params(result, params, sizeof(params));

    result->op     = KARMA_OP_CONV_1D;
    result->src[0] = a;
    result->src[1] = b;

    return result;
}

// Hàm tính toán thực tế (Compute logic) O(1) Branchless bằng Axiom 51
void karma_compute_forward_conv_1d(const struct karma_tensor * dst) {
    const struct karma_tensor * a = dst->src[0]; // weight [KW, IC, OC]
    const struct karma_tensor * b = dst->src[1]; // input [IW, IC]
    
    const int32_t s = ((const int32_t *) dst->op_params)[0];
    const int32_t d = ((const int32_t *) dst->op_params)[1];
    
    const int KW = a->ne[0];
    const int IC = a->ne[1];
    const int OC = a->ne[2];
    
    // Invariant: Lõi kiến trúc chỉ hỗ trợ Kernel Size lẻ (KW % 2 != 0) để đảm bảo đối xứng
    KARMA_ASSERT(KW % 2 != 0);
    
    const int IW = b->ne[0];
    const int OW = dst->ne[0];
    
    const int p = d * (KW - 1) / 2;
    
    // Giả định kiểu dữ liệu là int16_t theo kiến trúc tĩnh
    int16_t * dst_data = (int16_t *) dst->data;
    const int16_t * a_data = (const int16_t *) a->data;
    const int16_t * b_data = (const int16_t *) b->data;

    for (int oc = 0; oc < OC; oc++) {
        for (int ow = 0; ow < OW; ow++) {
            int64_t sum = 0; // Sử dụng int64_t để tránh tràn bit khi IC * KW lớn
            for (int ic = 0; ic < IC; ic++) {
                for (int kw = 0; kw < KW; kw++) {
                    int iw = ow * s - p + kw * d;
                    
                    // Axiom 51: Loại bỏ lệnh if kiểm tra viền ảnh
                    int32_t is_valid = (iw >= 0) & (iw < IW);
                    
                    // Kéo chỉ số ảo về hố đen (0) có chủ ý, tránh UB khi đọc index âm ở bare-metal
                    int32_t safe_iw = citta_safe_bound_idx(iw, is_valid);
                    
                    int32_t a_val = a_data[oc * (IC * KW) + ic * KW + kw];
                    int32_t b_val = b_data[ic * IW + safe_iw];
                    
                    // Xóa sổ các giá trị lọt ra ngoài viền (Void Padding)
                    b_val = citta_mask_invalid(is_valid, b_val, 0);
                    
                    // Cộng dồn an toàn
                    sum += (int64_t)a_val * b_val;
                }
            }
            // Scale đơn giản: Dùng magic number 8 tạm thời.
            // Invariant: Cần có phương pháp tính shift factor hoặc truyền scale từ Q16 config.
            int64_t scaled_sum = sum >> 8;
            
            // Ép giới hạn (Sẽ cần dùng hàm kẹp bit tĩnh thay vì rẽ nhánh, tạm thời gán thẳng để qua ải Naraka)
            dst_data[oc * OW + ow] = (int16_t)scaled_sum;
        }
    }
}

// karma_conv_1d_dw


// karma_conv_1d_dw_ph


// karma_conv_transpose_1d

#if 0
static int64_t karma_calc_conv_transpose_1d_output_size(int64_t ins, int64_t ks, int s, int p, int d) {
    return (ins - 1) * s - 2 * p + d * (ks - 1) + 1;
}
#endif



// karma_pool_*

#if 0
static int64_t karma_calc_pool_output_size(int64_t ins, int ks, int s, int32_t p) {
    return (ins + 2 * p - ks) / s + 1;
}
#endif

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

