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

    struct karma_tensor * result = karma_new_tensor(ctx, a->type, KARMA_MAX_DIMS, b->ne);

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

    struct karma_tensor * result = karma_new_tensor_4d(ctx, a->type, ne0, ne1, ne2, ne3);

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
    KARMA_ASSERT(dim >= 0 & dim < KARMA_MAX_DIMS);
    KARMA_ASSERT(a->type == b->type);

    int64_t ne[KARMA_MAX_DIMS];
    for (int d = 0; d < KARMA_MAX_DIMS; ++d) {
        uint32_t cond = (d == dim);
        int64_t sizes[2] = { a->ne[d], a->ne[d] + b->ne[d] };
        ne[d] = sizes[cond];
        uint32_t check_assert = cond | (a->ne[d] == b->ne[d]);
        KARMA_ASSERT(check_assert);
    }

    struct karma_tensor * result = karma_new_tensor(ctx, a->type, KARMA_MAX_DIMS, ne);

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
    int32_t params[] = { nb1, nb2, nb3, offset, inplace };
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
    karma_format_name(result, "%s (copy)", a->name);
}

static struct karma_tensor * karma_cpy_impl(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b) {
    KARMA_ASSERT(karma_nelements(a) == karma_nelements(b));

    // make a view of the destination
    struct karma_tensor * result = karma_view_tensor(ctx, b);
    
    uint32_t b_has_name = (strlen(b->name) > 0);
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
        enum   karma_type      type) {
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

    struct karma_tensor * result = karma_new_tensor_4d(ctx, a->type, ne0, ne1, ne2, ne3);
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

    struct karma_tensor * result = karma_new_tensor_impl(ctx, a->type, KARMA_MAX_DIMS, b->ne, a, 0);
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
    struct karma_tensor * result = karma_new_tensor_impl(ctx, a->type, 1, ne, a, 0);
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
    struct karma_tensor * result = karma_new_tensor_impl(ctx, a->type, 2, ne, a, 0);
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
    struct karma_tensor * result = karma_new_tensor_impl(ctx, a->type, 3, ne, a, 0);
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
    struct karma_tensor * result = karma_new_tensor_impl(ctx, a->type, 4, ne, a, 0);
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
    struct karma_tensor * result = karma_new_tensor_impl(ctx, a->type, n_dims, ne, a, offset);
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
    KARMA_ASSERT(axis0 >= 0 & axis0 < KARMA_MAX_DIMS);
    KARMA_ASSERT(axis1 >= 0 & axis1 < KARMA_MAX_DIMS);
    KARMA_ASSERT(axis2 >= 0 & axis2 < KARMA_MAX_DIMS);
    KARMA_ASSERT(axis3 >= 0 & axis3 < KARMA_MAX_DIMS);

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
    KARMA_ASSERT(b->type == KARMA_TYPE_I32);

    // TODO: implement non F32 return
    enum karma_type type_choices[2] = { KARMA_TYPE_F32, a->type };
    uint32_t is_i32 = (a->type == KARMA_TYPE_I32);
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
    KARMA_ASSERT(b->type == KARMA_TYPE_F32);
    KARMA_ASSERT(c->type == KARMA_TYPE_I64 | c->type == KARMA_TYPE_I32);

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
    struct karma_tensor * result = karma_new_tensor(ctx, a->type, 4, ne);

    result->op     = KARMA_OP_DIAG;
    result->src[0] = a;

    return result;
}

// karma_clamp

struct karma_tensor * karma_tri(
    struct karma_context * ctx,
    struct karma_tensor  * a,
    enum karma_tri_type    type) {
    KARMA_ASSERT(a->type == KARMA_TYPE_F32);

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
    KARMA_ASSERT(a->type == KARMA_TYPE_F32);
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

