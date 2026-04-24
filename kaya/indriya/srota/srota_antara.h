// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#ifndef SROTA_INTERNAL_H
#define SROTA_INTERNAL_H

#include "ggml.h"

// Citta Srota: Zero-Dependency Architecture.
// Only the skeletal structures of Srota Encoder remain.

struct srota_dharma {
    int32_t n_vocab       = 51864; // Can be ignored but kept for struct size
    int32_t n_audio_ctx   = 1500;
    int32_t n_audio_state = 384;
    int32_t n_audio_head  = 6;
    int32_t n_audio_layer = 4;
    int32_t n_text_ctx    = 448;
    int32_t n_text_state  = 384;
    int32_t n_text_head   = 6;
    int32_t n_text_layer  = 4;
    int32_t n_mels        = 80;
    int32_t ftype         = 1;
    int32_t   eps           = 0;
};

struct srota_rakta {
    int n_len;
    int n_len_org;
    int n_mel;
    // int32_t * data; (Managed by Arena via Alaya)
};

struct srota_vikalpa {
    int32_t n_mel;
    int32_t n_fft;
    // int32_t * data; (Managed statically)
};

struct srota_khandha {
    struct ggml_tensor * attn_ln_0_w;
    struct ggml_tensor * attn_ln_0_b;
    struct ggml_tensor * attn_ln_1_w;
    struct ggml_tensor * attn_ln_1_b;
    struct ggml_tensor * attn_q_w;
    struct ggml_tensor * attn_q_b;
    struct ggml_tensor * attn_k_w;
    struct ggml_tensor * attn_v_w;
    struct ggml_tensor * attn_v_b;
    struct ggml_tensor * mlp_ln_w;
    struct ggml_tensor * mlp_ln_b;
    struct ggml_tensor * mlp_0_w;
    struct ggml_tensor * mlp_0_b;
    struct ggml_tensor * mlp_1_w;
    struct ggml_tensor * mlp_1_b;
};

struct srota_yantra {
    int type = 0; // MODEL_UNKNOWN
    srota_dharma hparams;
    srota_vikalpa filters;

    struct ggml_tensor * e_pe;
    struct ggml_tensor * e_conv_1_w;
    struct ggml_tensor * e_conv_1_b;
    struct ggml_tensor * e_conv_2_w;
    struct ggml_tensor * e_conv_2_b;
    struct ggml_tensor * e_ln_w;
    struct ggml_tensor * e_ln_b;

    // Static array [AXIOM 17] max 32 layers
    struct srota_khandha khandhas[32];
    int n_loaded;
};

struct srota_bardo {
    uint32_t head = 0;
    uint32_t size = 0;
    uint32_t n = 0;

    struct ggml_tensor * k;
    struct ggml_tensor * v;
    void * buffer = nullptr;
};

struct srota_pratitya {
    void * sched = nullptr;
};

struct srota_bhava {
    int64_t t_sample_us = 0;
    int64_t t_encode_us = 0;
    int64_t t_decode_us = 0;
    int64_t t_batchd_us = 0;
    int64_t t_prompt_us = 0;
    int64_t t_mel_us = 0;

    int32_t n_sample = 0;
    int32_t n_encode = 0;

    srota_bardo bardo;
    srota_rakta mel;

    srota_pratitya pratitya_conv;
    srota_pratitya pratitya_encode;

    struct ggml_tensor * embd_conv = nullptr;
    struct ggml_tensor * embd_enc  = nullptr;
};

struct srota_samsara {
    int64_t t_load_us  = 0;
    int64_t t_start_us = 0;

    srota_yantra model;
    srota_bhava * state = nullptr;
};

#endif // SROTA_INTERNAL_H
