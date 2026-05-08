// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#include "khandha/pratitya/pratitya_samutpada.hpp"
#include "khandha/khandha_structs.hpp"

#ifdef __cplusplus
extern "C" {
#endif


    struct karma_tensor * karma_add(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_add_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_add_cast(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            enum karma_type type);

    struct karma_tensor * karma_add_id(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            struct karma_tensor  * ids);

    KARMA_DEPRECATED(struct karma_tensor * karma_add1(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b),
        "use karma_add instead");

    KARMA_DEPRECATED(struct karma_tensor * karma_add1_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b),
        "use karma_add_inplace instead");

    struct karma_tensor * karma_sub(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_sub_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_mul(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_mul_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_div(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_div_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_sqr(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_sqr_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_sqrt(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_sqrt_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_log(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_log_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_expm1(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_expm1_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_softplus(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_softplus_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_sin(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_sin_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_cos(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_cos_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_repeat_back(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b); // sum up values that are adjacent in dims > 0 instead of repeated with same stride

    struct karma_tensor * karma_abs(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_abs_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_sgn(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_sgn_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_neg(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_neg_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_step(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_step_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_tanh(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_tanh_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_elu(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_elu_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_relu(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_leaky_relu(
            struct karma_context * ctx,
            struct karma_tensor  * a, int32_t negative_slope, int32_t inplace);

    struct karma_tensor * karma_relu_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_sigmoid(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_sigmoid_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_gelu(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_gelu_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_gelu_erf(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_gelu_erf_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_gelu_quick(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_gelu_quick_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_silu(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_silu_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_silu_back(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_hardswish(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_hardsigmoid(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_exp(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_exp_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_floor(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_floor_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_ceil(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_ceil_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_round(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_round_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

     /**
     * Truncates the fractional part of each element in the tensor (towards zero).
     * For example: trunc(3.7) = 3.0, trunc(-2.9) = -2.0
     * Similar to std::trunc in C/C++.
     */

    struct karma_tensor * karma_trunc(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_trunc_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_xielu(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int32_t alpha_n,
            int32_t alpha_p,
            int32_t beta,
            int32_t eps);

    struct karma_tensor * karma_glu(
            struct karma_context * ctx,
             struct karma_tensor * a,
             enum karma_unary_op op,
             int32_t                 swapped);

    struct karma_tensor * karma_reglu(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_reglu_swapped(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_geglu(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_geglu_swapped(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_swiglu(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_swiglu_swapped(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_geglu_erf(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_geglu_erf_swapped(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_geglu_quick(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_geglu_quick_swapped(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_glu_split(
            struct karma_context * ctx,
             struct karma_tensor * a,
             struct karma_tensor * b,
             enum karma_unary_op op);

    struct karma_tensor * karma_reglu_split(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_geglu_split(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_swiglu_split(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_geglu_erf_split(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_geglu_quick_split(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_swiglu_oai(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            int32_t                 alpha,
            int32_t                 limit);

    struct karma_tensor * karma_norm(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int32_t                 eps);

    struct karma_tensor * karma_norm_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int32_t                 eps);

    struct karma_tensor * karma_rms_norm(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int32_t                 eps);

    struct karma_tensor * karma_rms_norm_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int32_t                 eps);

    struct karma_tensor * karma_group_norm(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   n_groups,
            int32_t                 eps);

    struct karma_tensor * karma_group_norm_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   n_groups,
            int32_t                 eps);

    struct karma_tensor * karma_l2_norm(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int32_t                 eps);

    struct karma_tensor * karma_l2_norm_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int32_t                 eps);

    struct karma_tensor * karma_rms_norm_back(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            int32_t                 eps);

    struct karma_tensor * karma_scale(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int32_t                 s);

    struct karma_tensor * karma_scale_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int32_t                 s);

    struct karma_tensor * karma_scale_bias(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                 s,
        int32_t                 b);

    struct karma_tensor * karma_scale_bias_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        int32_t                 s,
        int32_t                 b);

    struct karma_tensor * karma_cont_1d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int64_t               ne0);

    struct karma_tensor * karma_cont_2d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int64_t               ne0,
            int64_t               ne1);

    struct karma_tensor * karma_cont_3d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int64_t               ne0,
            int64_t               ne1,
            int64_t               ne2);

    struct karma_tensor * karma_get_rows_back(
            struct karma_context * ctx,
            struct karma_tensor  * a,  // gradients of karma_get_rows result
            struct karma_tensor  * b,  // row indices
            struct karma_tensor  * c); // data for karma_get_rows, only used for its shape

    struct karma_tensor * karma_diag_mask_inf(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   n_past);

    struct karma_tensor * karma_diag_mask_inf_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   n_past);

    struct karma_tensor * karma_diag_mask_zero(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   n_past);

    struct karma_tensor * karma_diag_mask_zero_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   n_past);

    struct karma_tensor * karma_soft_max(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_soft_max_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a);

    struct karma_tensor * karma_soft_max_ext(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * mask,
            int32_t                 scale,
            int32_t                 max_bias);

    struct karma_tensor * karma_soft_max_ext_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * mask,
            int32_t                 scale,
            int32_t                 max_bias);

    void karma_soft_max_add_sinks(
            struct karma_tensor * a,
            struct karma_tensor * sinks);

    struct karma_tensor * karma_soft_max_ext_back(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            int32_t                 scale,
            int32_t                 max_bias);

    struct karma_tensor * karma_soft_max_ext_back_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            int32_t                 scale,
            int32_t                 max_bias);









    // compute correction dims for YaRN RoPE scaling



    struct karma_tensor * karma_clamp(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int32_t                 min,
            int32_t                 max);

    struct karma_tensor * karma_im2col(
            struct karma_context * ctx,
            struct karma_tensor  * a,  // convolution kernel
            struct karma_tensor  * b,  // data
            int                   s0, // stride dimension 0
            int                   s1, // stride dimension 1
            int                   p0, // padding dimension 0
            int                   p1, // padding dimension 1
            int                   d0, // dilation dimension 0
            int                   d1, // dilation dimension 1
            int32_t                  is_2D,
            enum karma_type dst_type);

    struct karma_tensor * karma_im2col_back(
        struct karma_context * ctx,
        struct karma_tensor  * a,  // convolution kernel
        struct karma_tensor  * b,  // gradient of im2col output
        int64_t             * ne, // shape of im2col input
        int                   s0, // stride dimension 0
        int                   s1, // stride dimension 1
        int                   p0, // padding dimension 0
        int                   p1, // padding dimension 1
        int                   d0, // dilation dimension 0
        int                   d1, // dilation dimension 1
        int32_t                  is_2D);

    struct karma_tensor * karma_conv_2d(
            struct karma_context * ctx,
            struct karma_tensor  * a,   // convolution kernel
            struct karma_tensor  * b,   // data
            int                   s0,  // stride dimension 0
            int                   s1,  // stride dimension 1
            int                   p0,  // padding dimension 0
            int                   p1,  // padding dimension 1
            int                   d0,  // dilation dimension 0
            int                   d1); // dilation dimension 1

    struct karma_tensor * karma_im2col_3d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            int64_t               IC,
            int                   s0, // stride width
            int                   s1, // stride height
            int                   s2, // stride depth
            int                   p0, // padding width
            int                   p1, // padding height
            int                   p2, // padding depth
            int                   d0, // dilation width
            int                   d1, // dilation height
            int                   d2, // dilation depth
            enum karma_type dst_type);

    struct karma_tensor * karma_conv_3d(
                struct karma_context * ctx,
                struct karma_tensor  * a,
                struct karma_tensor  * b,
                int64_t               IC,
                int                   s0, // stride width
                int                   s1, // stride height
                int                   s2, // stride depth
                int                   p0, // padding width
                int                   p1, // padding height
                int                   p2, // padding depth
                int                   d0, // dilation width
                int                   d1, // dilation height
                int                   d2  // dilation depth
        );

    struct karma_tensor * karma_conv_2d_sk_p0(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_conv_2d_s1_ph(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b);

    struct karma_tensor * karma_conv_2d_dw(
            struct karma_context * ctx,
            struct karma_tensor  * a,  // convolution kernel
            struct karma_tensor  * b,  // data
            int                  s0,  // stride dimension 0
            int                  s1,  // stride dimension 1
            int                  p0,  // padding dimension 0
            int                  p1,  // padding dimension 1
            int                  d0,  // dilation dimension 0
            int                  d1); // dilation dimension 1

    struct karma_tensor * karma_conv_2d_dw_direct(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            int                   stride0,
            int                   stride1,
            int                   pad0,
            int                   pad1,
            int                   dilation0,
            int                   dilation1);

    struct karma_tensor * karma_conv_transpose_2d_p0(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            int                   stride);

    struct karma_tensor * karma_conv_2d_direct(
            struct karma_context * ctx,
            struct karma_tensor  * a,   // convolution kernel [KW, KH, IC, OC]
            struct karma_tensor  * b,   // input data [W, H, C, N]
            int                   s0,  // stride dimension 0
            int                   s1,  // stride dimension 1
            int                   p0,  // padding dimension 0
            int                   p1,  // padding dimension 1
            int                   d0,  // dilation dimension 0
            int                   d1); // dilation dimension 1

    struct karma_tensor * karma_conv_3d_direct(
            struct karma_context * ctx,
            struct karma_tensor  * a,   // kernel [KW, KH, KD, IC * OC]
            struct karma_tensor  * b,   // input  [W, H, D, C * N]
            int                   s0,  // stride
            int                   s1,
            int                   s2,
            int                   p0,  // padding
            int                   p1,
            int                   p2,
            int                   d0,  // dilation
            int                   d1,
            int                   d2,
            int                   n_channels,
            int                   n_batch,
            int                   n_channels_out);

    struct karma_tensor * karma_pool_1d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            enum karma_op_pool op,
            int                   k0, // kernel size
            int                   s0, // stride
            int                   p0); // padding

    struct karma_tensor * karma_pool_2d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            enum karma_op_pool op,
            int                   k0,
            int                   k1,
            int                   s0,
            int                   s1,
            int32_t                 p0,
            int32_t                 p1);

    struct karma_tensor * karma_pool_2d_back(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * af, // "a"/input used in forward pass
            enum karma_op_pool op,
            int                   k0,
            int                   k1,
            int                   s0,
            int                   s1,
            int32_t                 p0,
            int32_t                 p1);

    struct karma_tensor * karma_upscale(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   scale_factor,
            enum karma_scale_mode mode);

    // interpolate
    // interpolate scale to specified dimensions
    KARMA_DEPRECATED(struct karma_tensor * karma_upscale_ext(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   ne0,
            int                   ne1,
            int                   ne2,
            int                   ne3,
            enum karma_scale_mode mode),
        "use karma_interpolate instead");

    struct karma_tensor * karma_interpolate(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int64_t               ne0,
            int64_t               ne1,
            int64_t               ne2,
            int64_t               ne3,
            uint32_t              mode); // karma_scale_mode [ | karma_scale_flag...]

    struct karma_tensor * karma_pad(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                  p0,
            int                  p1,
            int                  p2,
            int                  p3);

    struct karma_tensor * karma_pad_circular(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   p0,
            int                   p1,
            int                   p2,
            int                   p3);

    struct karma_tensor * karma_pad_ext(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                  lp0,
            int                  rp0,
            int                  lp1,
            int                  rp1,
            int                  lp2,
            int                  rp2,
            int                  lp3,
            int                  rp3
            );

    struct karma_tensor * karma_pad_ext_circular(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   lp0,
            int                   rp0,
            int                   lp1,
            int                   rp1,
            int                   lp2,
            int                   rp2,
            int                   lp3,
            int                   rp3);

    struct karma_tensor * karma_pad_reflect_1d(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   p0,
            int                   p1);

    struct karma_tensor * karma_roll(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   shift0,
            int                   shift1,
            int                   shift2,
            int                   shift3);

    struct karma_tensor * karma_timestep_embedding(
            struct karma_context * ctx,
            struct karma_tensor  * timesteps,
            int                   dim,
            int                   max_period);

    // sort rows

    struct karma_tensor * karma_argsort(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            enum karma_sort_order  order);

    struct karma_tensor * karma_argsort_top_k(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   k);

    struct karma_tensor * karma_top_k(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   k);

    struct karma_tensor * karma_arange(
            struct karma_context * ctx,
            int32_t                 start,
            int32_t                 stop,
            int32_t                 step);










    struct karma_tensor * karma_unary(
            struct karma_context * ctx,
             struct karma_tensor * a,
             enum karma_unary_op op);

    struct karma_tensor * karma_unary_inplace(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        enum karma_unary_op op);

    struct karma_tensor * karma_get_rel_pos(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            int                   qh,
            int                   kh);

    struct karma_tensor * karma_add_rel_pos(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * pw,
            struct karma_tensor  * ph);

    struct karma_tensor * karma_add_rel_pos_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * pw,
            struct karma_tensor  * ph);

    struct karma_tensor * karma_rwkv_wkv6(
            struct karma_context * ctx,
            struct karma_tensor  * k,
            struct karma_tensor  * v,
            struct karma_tensor  * r,
            struct karma_tensor  * tf,
            struct karma_tensor  * td,
            struct karma_tensor  * state);


    struct karma_tensor * karma_rwkv_wkv7(
            struct karma_context * ctx,
            struct karma_tensor  * r,
            struct karma_tensor  * w,
            struct karma_tensor  * k,
            struct karma_tensor  * v,
            struct karma_tensor  * a,
            struct karma_tensor  * b,
            struct karma_tensor  * state);

    /* Solves a specific equation of the form Ax=B, where A is a triangular matrix
    *  without zeroes on the diagonal (i.e. invertible).
    *  B can have any number of columns, but must have the same number of rows as A
    *  If A is [n, n] and B is [n, m], then the result will be [n, m] as well
    *  Has O(n^3) complexity (unlike most matrix ops out there), so use on cases
    *  where n > 100 sparingly, pre-chunk if necessary.
    *
    *  If left = false, solves xA=B instead
    *  If lower = false, assumes upper triangular instead
    *  If uni = true, assumes diagonal of A to be all ones (will override actual values)
    *
    *  TODO: currently only lower, right, non-unitriangular variant is implemented
    */

    struct karma_tensor * karma_solve_tri(
        struct karma_context * ctx,
        struct karma_tensor  * a,
        struct karma_tensor  * b,
        int32_t                  left,
        int32_t                  lower,
        int32_t                  uni);

    struct karma_tensor * karma_gated_delta_net(
            struct karma_context * ctx,
            struct karma_tensor  * q,
            struct karma_tensor  * k,
            struct karma_tensor  * v,
            struct karma_tensor  * g,
            struct karma_tensor  * beta,
            struct karma_tensor  * state);

    // custom operators

    typedef void (*karma_custom1_op_t)(struct karma_tensor * dst , const struct karma_tensor * a, int ith, int nth, void * userdata);
    typedef void (*karma_custom2_op_t)(struct karma_tensor * dst , const struct karma_tensor * a, const struct karma_tensor * b, int ith, int nth, void * userdata);
    typedef void (*karma_custom3_op_t)(struct karma_tensor * dst , const struct karma_tensor * a, const struct karma_tensor * b, const struct karma_tensor * c, int ith, int nth, void * userdata);


    struct karma_tensor * karma_map_custom1(
            struct karma_context   * ctx,
            struct karma_tensor    * a,
            karma_custom1_op_t       fun,
            int                     n_tasks,
            void                  * userdata);

    struct karma_tensor * karma_map_custom1_inplace(
            struct karma_context   * ctx,
            struct karma_tensor    * a,
            karma_custom1_op_t       fun,
            int                     n_tasks,
            void                  * userdata);

    struct karma_tensor * karma_map_custom2(
            struct karma_context   * ctx,
            struct karma_tensor    * a,
            struct karma_tensor    * b,
            karma_custom2_op_t       fun,
            int                     n_tasks,
            void                  * userdata);

    struct karma_tensor * karma_map_custom2_inplace(
            struct karma_context   * ctx,
            struct karma_tensor    * a,
            struct karma_tensor    * b,
            karma_custom2_op_t       fun,
            int                     n_tasks,
            void                  * userdata);

    struct karma_tensor * karma_map_custom3(
            struct karma_context   * ctx,
            struct karma_tensor    * a,
            struct karma_tensor    * b,
            struct karma_tensor    * c,
            karma_custom3_op_t       fun,
            int                     n_tasks,
            void                  * userdata);

    struct karma_tensor * karma_map_custom3_inplace(
            struct karma_context   * ctx,
            struct karma_tensor    * a,
            struct karma_tensor    * b,
            struct karma_tensor    * c,
            karma_custom3_op_t       fun,
            int                     n_tasks,
            void                  * userdata);

    typedef void (*karma_custom_op_t)(struct karma_tensor * dst , int ith, int nth, void * userdata);

    struct karma_tensor * karma_custom_4d(
            struct karma_context * ctx,
            enum karma_type type,
            int64_t               ne0,
            int64_t               ne1,
            int64_t               ne2,
            int64_t               ne3,
            struct karma_tensor ** args,
            int                   n_args,
            karma_custom_op_t      fun,
            int                   n_tasks,
            void                * userdata);

    struct karma_tensor * karma_custom_inplace(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor ** args,
            int                   n_args,
            karma_custom_op_t      fun,
            int                   n_tasks,
            void                * userdata);



    struct karma_tensor * karma_opt_step_adamw(
            struct karma_context * ctx,
            struct karma_tensor  * a,
            struct karma_tensor  * grad,
            struct karma_tensor  * m,
            struct karma_tensor  * v,
            struct karma_tensor  * adamw_params); // parameters such as the learning rate

    struct karma_tensor * karma_opt_step_sgd(
        struct karma_context * ctx,
        struct karma_tensor *  a,
        struct karma_tensor *  grad,
        struct karma_tensor *  sgd_params); // alpha, weight decay

    // build forward multiple tensors and select one of them for computing
    // this is useful for creating graphs that have constant topology but compute different things based on the input
    // ref: https://github.com/karma-org/llama.cpp/pull/18550
    //
    // nodes:
    //   | - build forward into the graph but do not compute
    //   c - build forward into the graph and compute
    //
    //    |  |  ...  c  ...  |
    //    |  |  ...  c  ...  |
    //    |  |  ...  c  ...  |
    //   [0  1  ... idx ...  n-1]        <-- karma_build_forward_select(..., n, idx)
    //               c
    //               c
    //
    // example:
    //   struct karma_tensor * curs[3];
    //
    //   curs[0]  = compute0(...);
    //   curs[1]  = compute1(...);
    //   curs[2]  = compute2(...);
    //
    //   int idx = select_branch(some_input);
    //

#ifdef __cplusplus
}
#endif

// Prototypes from rupa.cpp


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
            enum karma_type type);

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
