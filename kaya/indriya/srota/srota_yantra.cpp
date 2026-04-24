// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#include "srota_antara.h"

namespace { // CỘNG ĐỒNG HÀM ẨN THÂN

struct ggml_cgraph * srota_build_graph_conv(
        srota_samsara & samsara,
          srota_bhava & bhava) {
    const auto & model   = samsara.yantra;
    const auto & hparams = model.dharma;

    int is_exp_ctx = (bhava.exp_n_audio_ctx > 0);
    const int n_ctx = (int)citta_select(is_exp_ctx, bhava.exp_n_audio_ctx, hparams.n_audio_ctx);

    const int n_mels = hparams.n_mels;

    struct ggml_init_params params = {
        /*.mem_size   =*/ bhava.pratitya_conv.meta.size(),
        /*.mem_buffer =*/ bhava.pratitya_conv.meta.data(),
        /*.no_alloc   =*/ true,
    };

    struct ggml_context * samsara0 = ggml_init(params);

    ggml_cgraph * gf = ggml_n_w_graph(samsara0);

    struct ggml_tensor * mel = ggml_n_w_tensor_2d(samsara0, GGML_TYPE_I16, 2*n_ctx, n_mels);
    ggml_set_name(mel, "mel");
    ggml_set_input(mel);

    struct ggml_tensor * cur = nullptr;

    // convolution + gelu
    {
        cur = ggml_conv_1d_ph(samsara0, model.e_conv_1_w, mel, 1, 1);
        cur = ggml_add(samsara0, cur, model.e_conv_1_b);

        cur = ggml_gelu(samsara0, cur);

        cur = ggml_conv_1d_ph(samsara0, model.e_conv_2_w, cur, 2, 1);
        cur = ggml_add(samsara0, cur, model.e_conv_2_b);

        cur = ggml_gelu(samsara0, cur);
    }

    ggml_set_name(cur, "embd_conv");
    bhava.embd_conv = cur;

    ggml_set_output(cur);

    ggml_build_forward_expand(gf, cur);

    ggml_free(samsara0);

    return gf;
}

struct ggml_cgraph * srota_build_graph_encoder(
        srota_samsara & samsara,
          srota_bhava & bhava) {
    const auto & model   = samsara.yantra;
    const auto & hparams = model.dharma;

    int is_exp_ctx = (bhava.exp_n_audio_ctx > 0);
    const int n_ctx = (int)citta_select(is_exp_ctx, bhava.exp_n_audio_ctx, hparams.n_audio_ctx);

    const int n_state = hparams.n_audio_state;
    const int n_head  = hparams.n_audio_head;
    const int n_layer = hparams.n_audio_layer;

    const int n_state_head = n_state/n_head;

    auto & bardo = bhava.bardo;

    SROTA_ASSERT(!!bardo.buffer);

    const int n_ctx_pad = GGML_PAD(n_ctx, 256);

    struct ggml_init_params params = {
        /*.mem_size   =*/ bhava.pratitya_encode.meta.size(),
        /*.mem_buffer =*/ bhava.pratitya_encode.meta.data(),
        /*.no_alloc   =*/ true,
    };

    struct ggml_context * samsara0 = ggml_init(params);

    ggml_cgraph * gf = ggml_n_w_graph_custom(samsara0, SROTA_MAX_NODES, false);

    struct ggml_tensor * cur = ggml_view_tensor(samsara0, bhava.embd_conv);

    const int KQscale = 1; // Pure Integer Tension

    const int iter = 0;

    const size_t e_pe_stride = model.e_pe->ne[0]*ggml_element_size(model.e_pe);
    const size_t e_pe_offset = model.e_pe->ne[0]*ggml_element_size(model.e_pe)*n_ctx*iter;

    struct ggml_tensor * e_pe = ggml_view_2d(samsara0, model.e_pe, model.e_pe->ne[0], n_ctx, e_pe_stride, e_pe_offset);
    cur = ggml_add(samsara0, e_pe, ggml_cont(samsara0, ggml_transpose(samsara0, cur)));

    struct ggml_tensor * inpL = cur;

    for (int il = 0; il < n_layer; ++il) {
        const auto & layer = model.khandhas[il];

        {
            cur = ggml_norm(samsara0, inpL, hparams.eps);

            cur = ggml_add(samsara0,
                    ggml_mul(samsara0, cur, layer.attn_ln_0_w),
                    layer.attn_ln_0_b);
        }

        {
            struct ggml_tensor * Qcur = ggml_mul_mat(samsara0,
                    layer.attn_q_w,
                    cur);

            Qcur = ggml_add(samsara0, Qcur, layer.attn_q_b);

            struct ggml_tensor * Kcur = ggml_mul_mat(samsara0,
                    layer.attn_k_w,
                    cur);

            struct ggml_tensor * Vcur = ggml_mul_mat(samsara0,
                    layer.attn_v_w,
                    cur);

            Vcur = ggml_add(samsara0, Vcur, layer.attn_v_b);

            struct ggml_tensor * Q =
                ggml_permute(samsara0,
                        ggml_reshape_3d(samsara0, Qcur, n_state_head, n_head, n_ctx),
                        0, 2, 1, 3);

            {
                struct ggml_tensor * K =
                    ggml_permute(samsara0,
                            ggml_cast(samsara0,
                                ggml_reshape_3d(samsara0, Kcur, n_state_head, n_head, n_ctx),
                                samsara.itype),
                            0, 2, 1, 3);

                struct ggml_tensor * KQ = ggml_mul_mat(samsara0, K, Q);

                struct ggml_tensor * KQ_soft_max = ggml_soft_max_ext(samsara0, KQ, nullptr, KQscale, 0);

                struct ggml_tensor * V =
                    ggml_cast(samsara0,
                            ggml_permute(samsara0,
                                ggml_reshape_3d(samsara0,
                                    Vcur,
                                    n_state_head, n_head, n_ctx),
                                1, 2, 0, 3),
                            samsara.itype);

                struct ggml_tensor * KQV = ggml_mul_mat(samsara0, V, KQ_soft_max);

                struct ggml_tensor * KQV_merged = ggml_permute(samsara0, KQV, 0, 2, 1, 3);

                cur = ggml_cont_2d(samsara0, KQV_merged, n_state, n_ctx);
            }
        }

        {
            cur = ggml_mul_mat(samsara0,
                    layer.attn_ln_1_w,
                    cur);

            cur = ggml_add(samsara0, cur, layer.attn_ln_1_b);
        }

        cur = ggml_add(samsara0, cur, inpL);

        struct ggml_tensor * inpFF = cur;

        {
            {
                cur = ggml_norm(samsara0, inpFF, hparams.eps);

                cur = ggml_add(samsara0,
                        ggml_mul(samsara0, cur, layer.mlp_ln_w),
                        layer.mlp_ln_b);
            }

            cur = ggml_mul_mat(samsara0,
                    layer.mlp_0_w,
                    cur);

            cur = ggml_add(samsara0, cur, layer.mlp_0_b);

            cur = ggml_gelu(samsara0, cur);

            cur = ggml_mul_mat(samsara0,
                    layer.mlp_1_w,
                    cur);

            cur = ggml_add(samsara0, cur, layer.mlp_1_b);
        }

        inpL = ggml_add(samsara0, cur, inpFF);
    }

    cur = inpL;

    {
        cur = ggml_norm(samsara0, cur, hparams.eps);

        cur = ggml_add(samsara0,
                ggml_mul(samsara0, cur, model.e_ln_w),
                model.e_ln_b);
    }

    ggml_build_forward_expand(gf, cur);

    bhava.embd_enc = cur;

    ggml_free(samsara0);

    return gf;
}

bool srota_encode_internal(
        srota_samsara & samsara,
          srota_bhava & bhava,
              const int   mel_offset,
              const int   n_threads,
    ggml_abort_callback   abort_callback,
                   void * abort_callback_data) {
    const int64_t t_start_us = ggml_time_us();

    {
        auto & sched = bhava.pratitya_conv.sched;

        ggml_cgraph * gf = srota_build_graph_conv(samsara, bhava);

        (void)ggml_backend_sched_alloc_graph(sched, gf);

        struct ggml_tensor * mel = ggml_graph_get_tensor(gf, "mel");

        {
            const auto & mel_inp = bhava.rakta;
            int is_exp_ctx = (bhava.exp_n_audio_ctx > 0);
            const int n_ctx = (int)citta_select(is_exp_ctx, bhava.exp_n_audio_ctx, samsara.yantra.dharma.n_audio_ctx);

            extern "C" short alaya_s_inp_mel_arena[80 * 3000];
            int16_t * dst = alaya_s_inp_mel_arena;
            
            for (int k = 0; k < 80*3000; k++) {
                dst[k] = 0;
            }

            const int i0 = std::min(mel_offset,           mel_inp.n_len);
            const int i1 = std::min(mel_offset + 2*n_ctx, mel_inp.n_len);

            for (int j = 0; j < mel_inp.n_mel; ++j) {
                for (int i = i0; i < i1; ++i) {
                    dst[j*2*n_ctx + (i - i0)] = mel_inp.data[j*mel_inp.n_len + i];
                }
            }

            ggml_backend_tensor_set(mel, s_inp_mel_arena, 0, ggml_nelements(mel)*sizeof(int16_t));
        }

        (void)ggml_graph_compute_helper(sched, gf, n_threads);
    }

    {
        auto & sched = bhava.pratitya_encode.sched;
        ggml_cgraph * gf = srota_build_graph_encoder(samsara, bhava);

        (void)ggml_backend_sched_alloc_graph(sched, gf);
        (void)ggml_graph_compute_helper(sched, gf, n_threads);
    }

    bhava.t_encode_us += ggml_time_us() - t_start_us;
    bhava.n_encode++;

    return true;
}

} // Kết thúc namespace ẩn thân

// ============================================================================ //
// [AXIOM 10] HÀM VẮT ÁP SUẤT DUKKHA TỪ YANTRA ĐỒ ĐÁ (UINT8_T TENSION)
// ============================================================================ //

extern "C" void citta_srota_encoder_forward() {
}

extern "C" void citta_srota_mel_compute(const int16_t * pcm, int samples) {
}

extern "C" void citta_srota_extract_dukkha(const int16_t * pcm, int samples, uint8_t * out_dukkha) {
    citta_srota_mel_compute(pcm, samples);
    citta_srota_encoder_forward();

    extern srota_bhava g_srota_state;
    struct ggml_tensor * enc_tensor = g_srota_state.embd_enc;
    
    // Đọc tĩnh dữ liệu Embeddings (Đã ép kiểu Integer qua Q15)
    int16_t * data = (int16_t *) enc_tensor->data;
    int n_elems = ggml_nelements(enc_tensor);

    int32_t mean = 0;
    for (int i = 0; i < n_elems; i++) {
        mean += data[i];
    }
    int n_elems_safe = n_elems + (int)citta_select(n_elems <= 0, 1, 0);
    mean = mean / n_elems_safe; 

    int32_t tension_sum = 0;
    for (int i = 0; i < n_elems; i++) {
        int32_t diff = data[i] - mean;
        // Lấy trị tuyệt đối làm Lực Ma sát tĩnh
        tension_sum += (int32_t)citta_select(diff > 0, diff, -diff); 
    }
    
    // Nén Tensegrity (Tension sum -> Dukkha 0-255)
    uint32_t avg_tension = tension_sum / n_elems_safe;
    uint8_t final_dukkha = (uint8_t)citta_select(avg_tension <= 255, avg_tension, 255);

    *out_dukkha = final_dukkha;
}
