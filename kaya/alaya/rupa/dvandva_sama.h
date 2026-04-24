// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#include "raksha_dharma.h"

#ifdef __cplusplus
extern "C" {
#endif

    struct karma_tensor * karma_acc(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            size_t                nb1,
            size_t                nb2,
            size_t                nb3,
            size_t                offset);

    struct karma_tensor * karma_acc_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            size_t                nb1,
            size_t                nb2,
            size_t                nb3,
            size_t                offset);

    struct karma_tensor * karma_sum(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_sum_rows(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_cumsum(
        struct karma_context * ctx,
        struct karma_tensor  * a);

    struct karma_tensor * karma_mean(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_argmax(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_count_equal(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_mul_mat(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    // change the precision of a matrix multiplication
    // set to KARMA_PREC_F32 for higher precision (useful for phi-2)
    void karma_mul_mat_set_prec(
            struct karma_tensor * a,
            enum karma_prec       prec);

    struct karma_tensor * karma_mul_mat_id(
            struct karma_context * ctx,
            struct karma_tensor  * as,
            struct karma_tensor  * b,
            struct karma_tensor  * ids);

    struct karma_tensor * karma_out_prod(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

#ifdef __cplusplus
}
#endif
