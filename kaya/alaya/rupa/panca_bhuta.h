// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#include "raksha_dharma.h"

#ifdef __cplusplus
extern "C" {
#endif

    struct karma_tensor * karma_dup_tensor (struct karma_context * ctx, const struct karma_tensor * src);

    struct karma_tensor * karma_view_tensor(struct karma_context * ctx, struct karma_tensor * src);

    struct karma_tensor * karma_set_name   (      struct karma_tensor * tensor, const char * name);

    struct karma_tensor * karma_dup(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_dup_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_repeat(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_repeat_4d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
                       int64_t    ne0,
                       int64_t    ne1,
                       int64_t    ne2,
                       int64_t    ne3);

    struct karma_tensor * karma_concat(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            int                   dim);

    struct karma_tensor * karma_set(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            size_t                nb1,
            size_t                nb2,
            size_t                nb3,
            size_t                offset); // in bytes

    struct karma_tensor * karma_set_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            size_t                nb1,
            size_t                nb2,
            size_t                nb3,
            size_t                offset); // in bytes

    struct karma_tensor * karma_set_1d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            size_t                offset); // in bytes

    struct karma_tensor * karma_set_1d_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            size_t                offset); // in bytes

    struct karma_tensor * karma_set_2d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            size_t                nb1,
            size_t                offset); // in bytes

    struct karma_tensor * karma_set_2d_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            size_t                nb1,
            size_t                offset); // in bytes

    struct karma_tensor * karma_cpy(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_cast(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            enum   karma_type      type);

    struct karma_tensor * karma_cont(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_cont_4d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int64_t               ne0,
            int64_t               ne1,
            int64_t               ne2,
            int64_t               ne3);

    struct karma_tensor * karma_reshape(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_reshape_1d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int64_t               ne0);

    struct karma_tensor * karma_reshape_2d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int64_t               ne0,
            int64_t               ne1);

    struct karma_tensor * karma_reshape_3d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int64_t               ne0,
            int64_t               ne1,
            int64_t               ne2);

    struct karma_tensor * karma_reshape_4d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int64_t               ne0,
            int64_t               ne1,
            int64_t               ne2,
            int64_t               ne3);

    struct karma_tensor * karma_view_1d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int64_t               ne0,
            size_t                offset);

    struct karma_tensor * karma_view_2d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int64_t               ne0,
            int64_t               ne1,
            size_t                nb1, // row stride in bytes
            size_t                offset);

    struct karma_tensor * karma_view_3d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int64_t               ne0,
            int64_t               ne1,
            int64_t               ne2,
            size_t                nb1, // row   stride in bytes
            size_t                nb2, // slice stride in bytes
            size_t                offset);

    struct karma_tensor * karma_view_4d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int64_t               ne0,
            int64_t               ne1,
            int64_t               ne2,
            int64_t               ne3,
            size_t                nb1, // row   stride in bytes
            size_t                nb2, // slice stride in bytes
            size_t                nb3,
            size_t                offset);

    struct karma_tensor * karma_permute(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   axis0,
            int                   axis1,
            int                   axis2,
            int                   axis3);

    struct karma_tensor * karma_transpose(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_get_rows(
            struct karma_context * ctx,
            struct karma_tensor  * a,  // data
            struct karma_tensor  * b); // row indices

    struct karma_tensor * karma_set_rows(
            struct karma_context * ctx,
            struct karma_tensor  * a,  // destination
            struct karma_tensor  * b,  // source
            struct karma_tensor  * c); // row indices

    struct karma_tensor * karma_diag(
        struct karma_context     * ctx,
        struct karma_tensor      * a);

    struct karma_tensor * karma_tri(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            enum karma_tri_type    type);

    struct karma_tensor * karma_fill(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int32_t                 c);

    struct karma_tensor * karma_fill_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int32_t                 c);

#ifdef __cplusplus
}
#endif
