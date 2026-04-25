// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#ifndef SROTA_STRUCTS_HPP
#define SROTA_STRUCTS_HPP

// AXIOM 22: CORE PURITY (NO POSIX, NO STDLIB). TỰ ĐỊNH NGHĨA KHÔNG GIAN SỐ
typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef signed long long int64_t;
typedef unsigned long size_t;
#include "../../bardo/kaya_constants.hpp"

// Forward declaration của Karma Tensor (Tuyệt đối không include chéo)
struct karma_tensor;

// ============================================================================
// NỘI TẠNG 1: SSOT SROTA STRUCTS (THE WHISPER ORGANS)
// ============================================================================
// AXIOM 16: ZERO-BRANCHING. Mọi cơ quan đều được đúc đặc bằng mảng tĩnh.
// Không Cấp phát động. Không Con trỏ hàm. Không Logic rẽ nhánh.

// --- BẢNG CONFIG (DHARMA & VIKALPA) ---
// Ép phẳng thành One-Liner Memory Bricks
struct srota_dharma  { int32_t n_vocab=51864, n_audio_ctx=1500, n_audio_state=384, n_audio_head=6, n_audio_layer=4, n_text_ctx=448, n_text_state=384, n_text_head=6, n_text_layer=4, n_mels=80, ftype=1, eps=0; };
struct srota_rakta   { int32_t n_len, n_len_org, n_mel; }; // Dữ liệu Mel được quản lý bởi Arena tĩnh
struct srota_vikalpa { int32_t n_mel, n_fft; };

// --- BỘ NHỚ LÕI (THE TRANSFORMER LAYER) ---
// Canh lề thành Lưới Ma Trận (Tabular Grid) để thể hiện sự đặc khối của màng vật lý
struct srota_khandha {
    struct karma_tensor * attn_ln_0_w;  struct karma_tensor * attn_ln_0_b;
    struct karma_tensor * attn_ln_1_w;  struct karma_tensor * attn_ln_1_b;
    struct karma_tensor * attn_q_w;     struct karma_tensor * attn_q_b;
    struct karma_tensor * attn_k_w;     struct karma_tensor * attn_v_w;
    struct karma_tensor * attn_v_b;
    
    struct karma_tensor * mlp_ln_w;     struct karma_tensor * mlp_ln_b;
    struct karma_tensor * mlp_0_w;      struct karma_tensor * mlp_0_b;
    struct karma_tensor * mlp_1_w;      struct karma_tensor * mlp_1_b;
};

// --- MẠNG NƠ RON HOÀN CHỈNH (THE YANTRA MODEL) ---
struct srota_yantra {
    int32_t type = 0; // MODEL_UNKNOWN
    srota_dharma  hparams;
    srota_vikalpa filters;

    struct karma_tensor * e_pe;
    struct karma_tensor * e_conv_1_w;   struct karma_tensor * e_conv_1_b;
    struct karma_tensor * e_conv_2_w;   struct karma_tensor * e_conv_2_b;
    struct karma_tensor * e_ln_w;       struct karma_tensor * e_ln_b;

    // Static array [AXIOM 17] Cấm cấp phát động, tối đa 32 Layers
    struct srota_khandha khandhas[32];
    int32_t n_loaded;
};

// --- BỘ ĐỆM & TRẠNG THÁI (CACHE & STATE) ---
struct srota_bardo {
    uint32_t head = 0, size = 0, n = 0;
    struct karma_tensor * k;
    struct karma_tensor * v;
    void * buffer = nullptr;
};

struct srota_pratitya { void * sched = nullptr; };

// Trạng thái vận hành tại thời gian thực (Ép ngang các biến đồng loại)
struct srota_bhava {
    int64_t t_sample_us = 0, t_encode_us = 0, t_decode_us = 0;
    int64_t t_batchd_us = 0, t_prompt_us = 0, t_mel_us = 0;
    int32_t n_sample = 0,    n_encode = 0;

    srota_bardo    bardo;
    srota_rakta    mel;
    srota_pratitya pratitya_conv;
    srota_pratitya pratitya_encode;

    struct karma_tensor * embd_conv = nullptr;
    struct karma_tensor * embd_enc  = nullptr;
};

// --- CẤU TRÚC TỔNG THỂ (THE ENTIRE ENGINE) ---
struct srota_samsara {
    int64_t t_load_us  = 0;
    int64_t t_start_us = 0;
    
    srota_yantra  model;
    srota_bhava * state = nullptr; // Chứa điểm nối tĩnh (Tension)
};

#endif // SROTA_STRUCTS_HPP
