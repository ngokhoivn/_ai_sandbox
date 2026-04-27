// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế
// giới vật lý.
#include "kaya/kaya_structs.hpp"
#include "kaya/alaya/kaya_alaya_prana.hpp"
#include "kaya/alaya/kaya_alaya_rupa.hpp"
#include "kaya/alaya/kaya_alaya_mandala.hpp"
#include "bardo/zen_math_bridge.h"

// Bổ sung khai báo API Karma bị khuyết từ header
extern struct karma_tensor *karma_conv_1d_ph(struct karma_context * ctx, struct karma_tensor * a, struct karma_tensor * b, int s, int d);

// Khai báo Arena tĩnh từ BSS (Tránh dùng malloc/vector)
// Definition thật: unsigned char tại kaya_alaya_bija.cpp:373
extern "C" unsigned char alaya_s_rakta_arena[80 * 3000];

#define SROTA_ASSERT KARMA_ASSERT

namespace { // CỘNG ĐỒNG HÀM ẨN THÂN
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"

struct karma_cgraph *srota_build_graph_conv(srota_samsara &samsara,
                                           srota_bhava &bhava) {
  const auto &model = samsara.model;
  const auto &hparams = model.hparams;

  int is_exp_ctx = (bhava.exp_n_audio_ctx > 0);
  const int n_ctx = (int)citta_select_ull(is_exp_ctx, bhava.exp_n_audio_ctx,
                                          hparams.n_audio_ctx);

  const int n_mels = hparams.n_mels;

  struct karma_init_params params = {
      /*.mem_size   =*/bhava.pratitya_conv.meta_size,
      /*.mem_buffer =*/bhava.pratitya_conv.meta_buffer,
      /*.no_alloc   =*/true,
  };

  struct karma_context *samsara0 = karma_init(params);

  karma_cgraph *gf = karma_new_graph(samsara0);

  struct karma_tensor *mel =
      karma_new_tensor_2d(samsara0, KARMA_TYPE_I16, 2 * n_ctx, n_mels);
  karma_set_input(mel);

  struct karma_tensor *cur = nullptr;

  // convolution + gelu
  {
    cur = karma_conv_1d_ph(samsara0, model.e_conv_1_w, mel, 1, 1);
    cur = karma_add(samsara0, cur, model.e_conv_1_b);

    cur = karma_gelu(samsara0, cur);

    cur = karma_conv_1d_ph(samsara0, model.e_conv_2_w, cur, 2, 1);
    cur = karma_add(samsara0, cur, model.e_conv_2_b);

    cur = karma_gelu(samsara0, cur);
  }
  bhava.embd_conv = cur;

  karma_set_output(cur);

  karma_build_forward_expand(gf, cur);

  karma_free(samsara0);

  return gf;
}

struct karma_cgraph *srota_build_graph_encoder(srota_samsara &samsara,
                                              srota_bhava &bhava) {
  const auto &model = samsara.model;
  const auto &hparams = model.hparams;

  int is_exp_ctx = (bhava.exp_n_audio_ctx > 0);
  const int n_ctx = (int)citta_select_ull(is_exp_ctx, bhava.exp_n_audio_ctx,
                                          hparams.n_audio_ctx);

  const int n_state = hparams.n_audio_state;
  const int n_head = hparams.n_audio_head;
  const int n_layer = hparams.n_audio_layer;

  const int n_state_head = n_state / n_head;

  auto &bardo = bhava.bardo;

  SROTA_ASSERT(!!bardo.buffer);

  const int n_ctx_pad = KARMA_PAD(n_ctx, 256);
  (void)n_ctx_pad;

  struct karma_init_params params = {
      /*.mem_size   =*/bhava.pratitya_encode.meta_size,
      /*.mem_buffer =*/bhava.pratitya_encode.meta_buffer,
      /*.no_alloc   =*/true,
  };

  struct karma_context *samsara0 = karma_init(params);

  karma_cgraph *gf = karma_new_graph_custom(samsara0, KARMA_MAX_NODES, false);

  struct karma_tensor *cur = karma_view_tensor(samsara0, bhava.embd_conv);

  const int KQscale = 1; // Pure Integer Tension

  const int iter = 0;

  const size_t e_pe_stride = model.e_pe->ne[0] * karma_element_size(model.e_pe);
  const size_t e_pe_offset =
      model.e_pe->ne[0] * karma_element_size(model.e_pe) * n_ctx * iter;

  struct karma_tensor *e_pe = karma_view_2d(
      samsara0, model.e_pe, model.e_pe->ne[0], n_ctx, e_pe_stride, e_pe_offset);
  cur = karma_add(samsara0, e_pe,
                 karma_cont(samsara0, karma_transpose(samsara0, cur)));

  struct karma_tensor *inpL = cur;

  for (int il = 0; il < n_layer; ++il) {
    const auto &layer = model.khandhas[il];

    {
      cur = karma_norm(samsara0, inpL, hparams.eps);

      cur = karma_add(samsara0, karma_mul(samsara0, cur, layer.attn_ln_0_w),
                     layer.attn_ln_0_b);
    }

    {
      struct karma_tensor *Qcur = karma_mul_mat(samsara0, layer.attn_q_w, cur);

      Qcur = karma_add(samsara0, Qcur, layer.attn_q_b);

      struct karma_tensor *Kcur = karma_mul_mat(samsara0, layer.attn_k_w, cur);

      struct karma_tensor *Vcur = karma_mul_mat(samsara0, layer.attn_v_w, cur);

      Vcur = karma_add(samsara0, Vcur, layer.attn_v_b);

      struct karma_tensor *Q = karma_permute(
          samsara0,
          karma_reshape_3d(samsara0, Qcur, n_state_head, n_head, n_ctx), 0, 2, 1,
          3);

      {
        struct karma_tensor *K =
            karma_permute(samsara0,
                         karma_cast(samsara0,
                                   karma_reshape_3d(samsara0, Kcur, n_state_head,
                                                   n_head, n_ctx),
                                   KARMA_TYPE_F32),
                         0, 2, 1, 3);

        struct karma_tensor *KQ = karma_mul_mat(samsara0, K, Q);

        struct karma_tensor *KQ_soft_max =
            karma_soft_max_ext(samsara0, KQ, nullptr, KQscale, 0);

        struct karma_tensor *V =
            karma_cast(samsara0,
                      karma_permute(samsara0,
                                   karma_reshape_3d(samsara0, Vcur, n_state_head,
                                                   n_head, n_ctx),
                                   1, 2, 0, 3),
                      KARMA_TYPE_F32);

        struct karma_tensor *KQV = karma_mul_mat(samsara0, V, KQ_soft_max);

        struct karma_tensor *KQV_merged =
            karma_permute(samsara0, KQV, 0, 2, 1, 3);

        cur = karma_cont_2d(samsara0, KQV_merged, n_state, n_ctx);
      }
    }

    {
      cur = karma_mul_mat(samsara0, layer.attn_ln_1_w, cur);

      cur = karma_add(samsara0, cur, layer.attn_ln_1_b);
    }

    cur = karma_add(samsara0, cur, inpL);

    struct karma_tensor *inpFF = cur;

    {
      {
        cur = karma_norm(samsara0, inpFF, hparams.eps);

        cur = karma_add(samsara0, karma_mul(samsara0, cur, layer.mlp_ln_w),
                       layer.mlp_ln_b);
      }

      cur = karma_mul_mat(samsara0, layer.mlp_0_w, cur);

      cur = karma_add(samsara0, cur, layer.mlp_0_b);

      cur = karma_gelu(samsara0, cur);

      cur = karma_mul_mat(samsara0, layer.mlp_1_w, cur);

      cur = karma_add(samsara0, cur, layer.mlp_1_b);
    }

    inpL = karma_add(samsara0, cur, inpFF);
  }

  cur = inpL;

  {
    cur = karma_norm(samsara0, cur, hparams.eps);

    cur =
        karma_add(samsara0, karma_mul(samsara0, cur, model.e_ln_w), model.e_ln_b);
  }

  karma_build_forward_expand(gf, cur);

  bhava.embd_enc = cur;

  karma_free(samsara0);

  return gf;
}

#if 0
bool srota_encode_internal(srota_samsara &samsara, srota_bhava &bhava,
                           const int mel_offset, const int n_threads,
                           karma_abort_callback abort_callback,
                           void *abort_callback_data) {
  const int64_t t_start_us = karma_time_us();

  {
    auto &sched = bhava.pratitya_conv.sched;

    karma_cgraph *gf = srota_build_graph_conv(samsara, bhava);

    // removed sched

    struct karma_tensor *mel = karma_graph_get_tensor(gf, "mel");

    {
      const auto &mel_inp = bhava.mel;
      int is_exp_ctx = (bhava.exp_n_audio_ctx > 0);
      const int n_ctx = (int)citta_select_ull(
          is_exp_ctx, bhava.exp_n_audio_ctx, samsara.model.hparams.n_audio_ctx);

      int16_t *dst = alaya_s_rakta_arena;

      for (int k = 0; k < 80 * 3000; k++) {
        dst[k] = 0;
      }

      const int i0 = citta_min(mel_offset, mel_inp.n_len);
      const int i1 = citta_min(mel_offset + 2 * n_ctx, mel_inp.n_len);

      for (int j = 0; j < mel_inp.n_mel; ++j) {
        for (int i = i0; i < i1; ++i) {
          dst[j * 2 * n_ctx + (i - i0)] = alaya_s_rakta_arena[j * mel_inp.n_len + i];
        }
      }

      karma_backend_tensor_set(mel, alaya_s_rakta_arena, 0,
                              karma_nelements(mel) * sizeof(int16_t));
    }

    // removed compute helper
  }

  {
    auto &sched = bhava.pratitya_encode.sched;
    karma_cgraph *gf = srota_build_graph_encoder(samsara, bhava);

    // removed sched
    // removed compute helper
  }

  bhava.t_encode_us += karma_time_us() - t_start_us;
  bhava.n_encode++;

  return true;
}
#endif

#pragma GCC diagnostic pop
} // namespace

// ============================================================================
// // [AXIOM 10] HÀM VẮT ÁP SUẤT DUKKHA TỪ YANTRA ĐỒ ĐÁ (UINT8_T TENSION)
// ============================================================================
// //

// [BUILD-ONCE CACHE] Đồ thị và context tĩnh, dựng 1 lần trong srota_init_state
static karma_cgraph *g_srota_gf_conv = nullptr;
static karma_cgraph *g_srota_gf_encode = nullptr;

// HÀM FORWARD CHẠY O(1) TĨNH LẶNG — Chỉ compute, không build, không alloc
extern "C" void citta_srota_encoder_forward() {
    // Zero-Branching, Zero-Heap, Zero-Free.
    // Đồ thị đã được đúc tĩnh trong srota_init_state.
    // ctx = nullptr vì karma_graph_compute_with_ctx hiện ignore ctx.
    karma_graph_compute_with_ctx(nullptr, g_srota_gf_conv, 1);
    karma_graph_compute_with_ctx(nullptr, g_srota_gf_encode, 1);
}

extern int log_rakta_spectrogram(srota_bhava &bhava, const int16_t *samples,
                          const int n_samples, const int sample_rate,
                          const int frame_size, const int frame_step,
                          const int n_mel, const int n_threads,
                          const srota_vikalpa &vikalpa, const int debug,
                          srota_rakta &rakta);
extern srota_bhava alaya_s_global_bhava;

extern "C" void citta_srota_mel_compute(const int16_t *pcm, int samples) {
  srota_vikalpa dummy_vikalpa;
  dummy_vikalpa.n_fft = 400; // SROTA_N_FFT
  dummy_vikalpa.n_mel = 80;
  log_rakta_spectrogram(alaya_s_global_bhava, pcm, samples, 16000,
                        400, 160, 80, 1, dummy_vikalpa, 0,
                        alaya_s_global_bhava.mel);
}

extern "C" void citta_srota_extract_dukkha(const int16_t *pcm, int samples,
                                           uint8_t *out_dukkha) {
  citta_srota_mel_compute(pcm, samples);
  citta_srota_encoder_forward();

  // Đọc từ BSS tĩnh (đã khai báo extern ở dòng 302)
  struct karma_tensor *enc_tensor = alaya_s_global_bhava.embd_enc;

  // Đọc tĩnh dữ liệu Embeddings (Đã ép kiểu Integer qua Q15)
  int16_t *data = (int16_t *)enc_tensor->data;
  int n_elems = karma_nelements(enc_tensor);

  int32_t mean = 0;
  for (int i = 0; i < n_elems; i++) {
    mean += data[i];
  }
  int n_elems_safe = n_elems + (int)citta_select_ull(n_elems <= 0, 1, 0);
  mean = mean / n_elems_safe;

  int32_t tension_sum = 0;
  for (int i = 0; i < n_elems; i++) {
    int32_t diff = data[i] - mean;
    // Lấy trị tuyệt đối làm Lực Ma sát tĩnh
    tension_sum += (int32_t)citta_select_ull(diff > 0, diff, -diff);
  }

  // Nén Tensegrity (Tension sum -> Dukkha 0-255)
  uint32_t avg_tension = tension_sum / n_elems_safe;
  uint8_t final_dukkha =
      (uint8_t)citta_select_ull(avg_tension <= 255, avg_tension, 255);

  *out_dukkha = final_dukkha;
}

// [BUILD-ONCE] Lưu con trỏ samsara tĩnh (gán 1 lần trong init, dùng mãi mãi)
static srota_samsara *g_srota_samsara_ptr = nullptr;

struct srota_bhava * srota_init_state(srota_samsara * samsara) {
    // AXIOM 51 & AXIOM 17 & AXIOM 16
    // Toàn bộ trạng thái động đã BỊ TRẢM.
    // Trạng thái khóa chặt vào BSS (alaya_s_global_bhava).

    // Lưu con trỏ samsara để dùng khi build graph
    g_srota_samsara_ptr = samsara;

    // BUILD-ONCE: Dựng đồ thị Conv + Encoder 1 lần duy nhất
    // Các hàm build nội bộ tự tạo karma_context tạm từ meta_buffer.
    // Graph nodes trỏ vào meta_buffer (BSS tĩnh) nên tồn tại vĩnh viễn.
    g_srota_gf_conv = srota_build_graph_conv(*samsara, alaya_s_global_bhava);
    g_srota_gf_encode = srota_build_graph_encoder(*samsara, alaya_s_global_bhava);

    return &alaya_s_global_bhava;
}
