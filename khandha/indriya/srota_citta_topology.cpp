// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#include "khandha/khandha_structs.hpp"
#include "srota_citta.h"
// #include "ggml.h" (Giả định đã có Citta GGML)
#include "khandha/alaya/alaya_mandala.hpp"

// ======================================================================
// [AXIOM 43] CỖ MÁY ĐỊNH HÌNH KHÔNG GIAN RỖNG (TOPOLOGY ALLOCATOR)
// ======================================================================
// Không nạp trọng số (Weights). Không dùng std lib mảng động.
// Chỉ khắc họa hình hài các Tensor để luồng Dukkha có dường chạy qua.

void citta_srota_topology_init(srota_samsara * samsara, struct srota_yantra * model) {
    (void)samsara;
    const int n_audio_state = model->hparams.n_audio_state;
    const int n_audio_ctx   = model->hparams.n_audio_ctx;
    const int n_mels        = model->hparams.n_mels;
    const int n_audio_layer = model->hparams.n_audio_layer;
    karma_type wtype         = KARMA_TYPE_F16; 
    karma_type vtype         = KARMA_TYPE_F16;

    karma_init_params params = {
        .mem_size   = 1024 * 1024 * 10, // Đủ lớn cho khung xương GGML tĩnh
        .mem_buffer = nullptr,
        .no_alloc   = true, // Trọng tội nếu False. Phải giữ lưới quang sơ!
    };

    karma_context * karma_ctx = karma_init(params);

    // 1. CỔ HỌNG & VỎ NÃO (ENCODER BASE)
    model->e_pe = karma_new_tensor_2d(karma_ctx, KARMA_TYPE_F32, n_audio_state, n_audio_ctx);

    model->e_conv_1_w = karma_new_tensor_3d(karma_ctx, vtype, 3, n_mels, n_audio_state);
    model->e_conv_1_b = karma_new_tensor_2d(karma_ctx, KARMA_TYPE_F32, 1, n_audio_state);

    model->e_conv_2_w = karma_new_tensor_3d(karma_ctx, vtype, 3, n_audio_state, n_audio_state);
    model->e_conv_2_b = karma_new_tensor_2d(karma_ctx, KARMA_TYPE_F32, 1, n_audio_state);

    model->e_ln_w = karma_new_tensor_1d(karma_ctx, KARMA_TYPE_F32, n_audio_state);
    model->e_ln_b = karma_new_tensor_1d(karma_ctx, KARMA_TYPE_F32, n_audio_state);

    // 2. CÁC LỚP BÓP MÉO LỰC CĂNG (ENCODER LAYERS)
    // Duyệt tĩnh O(1) qua mảng C tĩnh model->khandhas[32]
    for (int i = 0; i < n_audio_layer; ++i) {
        auto & layer = model->khandhas[i];

        layer.mlp_ln_w = karma_new_tensor_1d(karma_ctx, KARMA_TYPE_F32, n_audio_state);
        layer.mlp_ln_b = karma_new_tensor_1d(karma_ctx, KARMA_TYPE_F32, n_audio_state);

        layer.mlp_0_w  = karma_new_tensor_2d(karma_ctx, wtype, n_audio_state, 4*n_audio_state);
        layer.mlp_0_b  = karma_new_tensor_1d(karma_ctx, KARMA_TYPE_F32, 4*n_audio_state);

        layer.mlp_1_w  = karma_new_tensor_2d(karma_ctx, wtype, 4*n_audio_state, n_audio_state);
        layer.mlp_1_b  = karma_new_tensor_1d(karma_ctx, KARMA_TYPE_F32, n_audio_state);

        layer.attn_ln_0_w = karma_new_tensor_1d(karma_ctx, KARMA_TYPE_F32, n_audio_state);
        layer.attn_ln_0_b = karma_new_tensor_1d(karma_ctx, KARMA_TYPE_F32, n_audio_state);

        layer.attn_q_w = karma_new_tensor_2d(karma_ctx, wtype, n_audio_state, n_audio_state);
        layer.attn_q_b = karma_new_tensor_1d(karma_ctx, KARMA_TYPE_F32, n_audio_state);

        layer.attn_k_w = karma_new_tensor_2d(karma_ctx, wtype, n_audio_state, n_audio_state);

        layer.attn_v_w = karma_new_tensor_2d(karma_ctx, wtype, n_audio_state, n_audio_state);
        layer.attn_v_b = karma_new_tensor_1d(karma_ctx, KARMA_TYPE_F32, n_audio_state);

        layer.attn_ln_1_w = karma_new_tensor_2d(karma_ctx, wtype, n_audio_state, n_audio_state);
        layer.attn_ln_1_b = karma_new_tensor_1d(karma_ctx, KARMA_TYPE_F32, n_audio_state);
    }
}
