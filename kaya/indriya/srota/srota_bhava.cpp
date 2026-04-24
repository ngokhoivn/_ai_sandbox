// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#include "srota_antara.h"

extern srota_bhava alaya_s_global_bhava;

struct srota_bhava * srota_init_state(srota_samsara * samsara) {
    srota_bhava * state = &alaya_s_global_bhava;

    state->backends = srota_backend_init(samsara->params);

    // Bardo self-attention
    state->k_v_self_n_dec = 1;
    srota_bardo_init(state->k_v_self, state->backends[0], samsara->itype,
                samsara->yantra.dharma.n_text_state,
                samsara->yantra.dharma.n_text_layer,
                GGML_PAD(samsara->yantra.dharma.n_text_ctx, 256));

    {
        const size_t memory_size = ggml_nbytes(state->k_v_self.k) + ggml_nbytes(state->k_v_self.v);
        SROTA_LOG_INFO("%s: kv self size  = %7.2f MB\n", __func__, memory_size / 1e6);
    }

    // Bardo cross-attention
    srota_bardo_init(state->k_v_cross, state->backends[0], samsara->itype,
                samsara->yantra.dharma.n_text_state,
                samsara->yantra.dharma.n_text_layer,
                GGML_PAD(samsara->yantra.dharma.n_audio_ctx, 256));

    {
        const size_t memory_size = ggml_nbytes(state->k_v_cross.k) + ggml_nbytes(state->k_v_cross.v);
        SROTA_LOG_INFO("%s: kv cross size = %7.2f MB\n", __func__, memory_size / 1e6);
    }

    // Bardo padding
    srota_bardo_init(state->bardo, state->backends[0], samsara->itype,
                samsara->yantra.dharma.n_audio_state,
                1,
                GGML_PAD(samsara->yantra.dharma.n_audio_ctx, 256));

    {
        const size_t memory_size = ggml_nbytes(state->bardo.k) + ggml_nbytes(state->bardo.v);
        SROTA_LOG_INFO("%s: kv pad  size  = %7.2f MB\n", __func__, memory_size / 1e6);
    }

    // No DTW array or ahead masks allocation in Bare-Metal (Dukkha Extraction Only)

    state->logits.reserve(samsara->vocab.n_vocab * samsara->yantra.dharma.n_text_ctx);
    state->batch = srota_batch_init(samsara->yantra.dharma.n_text_ctx, SROTA_MAX_DECODERS);

    state->decoders[0].sequence.tokens.reserve(samsara->yantra.dharma.n_text_ctx);
    state->decoders[0].probs.reserve    (samsara->vocab.n_vocab);
    state->decoders[0].logits.reserve   (samsara->vocab.n_vocab);
    state->decoders[0].logprobs.reserve (samsara->vocab.n_vocab);
    state->decoders[0].logits_id.reserve(samsara->yantra.dharma.n_vocab);

    state->decoders[0].rng = std::mt19937(0);

    // conv allocator
    {
        srota_pratitya_graph_init(state->pratitya_conv, state->backends,
                [&]() {
                    return srota_build_graph_conv(*samsara, *state);
                });

        SROTA_LOG_INFO("%s: compute buffer (conv)   = %7.2f MB\n", __func__, srota_pratitya_size(state->pratitya_conv) / 1e6);
    }

    // encoder allocator
    {
        srota_pratitya_graph_init(state->pratitya_encode, state->backends,
                [&]() {
                    return srota_build_graph_encoder(*samsara, *state);
                });

        SROTA_LOG_INFO("%s: compute buffer (encode) = %7.2f MB\n", __func__, srota_pratitya_size(state->pratitya_encode) / 1e6);
    }

    // Decoder and Cross Allocator Removed for Bare-Metal

    return state;
}

