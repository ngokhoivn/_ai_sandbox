// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#include "srota_antara.h"
#include "citta_srota.h"
// #include "ggml.h" (Giả định đã có Citta GGML)

// ======================================================================
// [AXIOM 43] CỖ MÁY ĐỊNH HÌNH KHÔNG GIAN RỖNG (TOPOLOGY ALLOCATOR)
// ======================================================================
// Không nạp trọng số (Weights). Không dùng std lib mảng động.
// Chỉ khắc họa hình hài các Tensor để luồng Dukkha có dường chạy qua.

void citta_srota_topology_init(srota_samsara * samsara, struct srota_yantra * model) {
    const int n_audio_state = model->dharma.n_audio_state;
    const int n_audio_ctx   = model->dharma.n_audio_ctx;
    const int n_mels        = model->dharma.n_mels;
    const int n_audio_layer = model->dharma.n_audio_layer;
    ggml_type wtype         = GGML_TYPE_F16; 
    ggml_type vtype         = GGML_TYPE_F16;

    ggml_init_params params = {
        .mem_size   = 1024 * 1024 * 10, // Đủ lớn cho khung xương GGML tĩnh
        .mem_buffer = nullptr,
        .no_alloc   = true, // Trọng tội nếu False. Phải giữ lưới quang sơ!
    };

    ggml_context * ggml_ctx = ggml_init(params);

    // 1. CỔ HỌNG & VỎ NÃO (ENCODER BASE)
    model->e_pe = ggml_new_tensor_2d(ggml_ctx, GGML_TYPE_F32, n_audio_state, n_audio_ctx);

    model->e_conv_1_w = ggml_new_tensor_3d(ggml_ctx, vtype, 3, n_mels, n_audio_state);
    model->e_conv_1_b = ggml_new_tensor_2d(ggml_ctx, GGML_TYPE_F32, 1, n_audio_state);

    model->e_conv_2_w = ggml_new_tensor_3d(ggml_ctx, vtype, 3, n_audio_state, n_audio_state);
    model->e_conv_2_b = ggml_new_tensor_2d(ggml_ctx, GGML_TYPE_F32, 1, n_audio_state);

    model->e_ln_w = ggml_new_tensor_1d(ggml_ctx, GGML_TYPE_F32, n_audio_state);
    model->e_ln_b = ggml_new_tensor_1d(ggml_ctx, GGML_TYPE_F32, n_audio_state);

    // 2. CÁC LỚP BÓP MÉO LỰC CĂNG (ENCODER LAYERS)
    // Duyệt tĩnh O(1) qua mảng C tĩnh model->khandhas[32]
    for (int i = 0; i < n_audio_layer; ++i) {
        auto & layer = model->khandhas[i];

        layer.mlp_ln_w = ggml_new_tensor_1d(ggml_ctx, GGML_TYPE_F32, n_audio_state);
        layer.mlp_ln_b = ggml_new_tensor_1d(ggml_ctx, GGML_TYPE_F32, n_audio_state);

        layer.mlp_0_w  = ggml_new_tensor_2d(ggml_ctx, wtype, n_audio_state, 4*n_audio_state);
        layer.mlp_0_b  = ggml_new_tensor_1d(ggml_ctx, GGML_TYPE_F32, 4*n_audio_state);

        layer.mlp_1_w  = ggml_new_tensor_2d(ggml_ctx, wtype, 4*n_audio_state, n_audio_state);
        layer.mlp_1_b  = ggml_new_tensor_1d(ggml_ctx, GGML_TYPE_F32, n_audio_state);

        layer.attn_ln_0_w = ggml_new_tensor_1d(ggml_ctx, GGML_TYPE_F32, n_audio_state);
        layer.attn_ln_0_b = ggml_new_tensor_1d(ggml_ctx, GGML_TYPE_F32, n_audio_state);

        layer.attn_q_w = ggml_new_tensor_2d(ggml_ctx, wtype, n_audio_state, n_audio_state);
        layer.attn_q_b = ggml_new_tensor_1d(ggml_ctx, GGML_TYPE_F32, n_audio_state);

        layer.attn_k_w = ggml_new_tensor_2d(ggml_ctx, wtype, n_audio_state, n_audio_state);

        layer.attn_v_w = ggml_new_tensor_2d(ggml_ctx, wtype, n_audio_state, n_audio_state);
        layer.attn_v_b = ggml_new_tensor_1d(ggml_ctx, GGML_TYPE_F32, n_audio_state);

        layer.attn_ln_1_w = ggml_new_tensor_2d(ggml_ctx, wtype, n_audio_state, n_audio_state);
        layer.attn_ln_1_b = ggml_new_tensor_1d(ggml_ctx, GGML_TYPE_F32, n_audio_state);
    }
}
