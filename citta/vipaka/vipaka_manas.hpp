// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "zen_dharma.hpp"
#include "chetana/chetana_vessel.hpp"
#include "sati/dna_transcription.hpp"
#include "citta/zen_algebra.hpp"
// zen_pratitya.hpp intentionally excluded — Phase 8: Axiom đã nằm trong zen_axiom_tension.hpp
#include "sati/zen_pratitya_karma.hpp"



namespace zen::medulla::kriya {

    // ================================================================
    // RESPONSE JALA — F0 chọn alias nội tâm dựa trên emotional_weight
    // ================================================================
    namespace TopologyAction {
        constexpr Byte CALM       = config::opcode::CHAT_UPDATE;
        constexpr Byte RESONATE   = config::opcode::CHAT_RESONATE;
        constexpr Byte DEFEND     = config::opcode::CHAT_DEFEND;
        constexpr Byte APOPTOSIS  = config::opcode::CHAT_APOPTOSIS;
    }

    // (Plutchik: 8, Intensity: 2 (Low/High), Actions: 4)
    // (Dimensions: 8, Intensity: 2 (Low/High), Actions: 4)
    static constexpr Byte TOPOLOGY_ROUTING_MATRIX[config::math::MATRIX_ACTS][config::math::MATRIX_INTENSITY][config::math::PLUTCHIK_DIMENSIONS] = {
        {{TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND},
         {TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM}},
        {{TopologyAction::CALM, TopologyAction::RESONATE, TopologyAction::CALM, TopologyAction::RESONATE, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM},
         {TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND}},
        {{TopologyAction::RESONATE, TopologyAction::RESONATE, TopologyAction::CALM, TopologyAction::RESONATE, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM},
         {TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND}},
        {{TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS},
         {TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS}},
    };

#if PROTOCOL_VERSION >= 3
    // ================================================================
    // BITMASK JALA — Pattern giác quan F0 kích hoạt (CP-09 R2)
    // Mask lưới để Firewall biết mức độ căng thẳng (Dùng cho Shunyata)
    constexpr Byte BITMASK_JALA[config::math::MATRIX_ACTS][config::math::MATRIX_INTENSITY] = {
        {SENSE_MANAS,                         SENSE_MANAS | SENSE_NGHE},
        {SENSE_MANAS | SENSE_GIAC,            SENSE_MANAS | SENSE_EMO | SENSE_CHAN},
        {SENSE_MANAS | SENSE_NGHE,            SENSE_MANAS | SENSE_NHIN | SENSE_EMO},
        {SENSE_EMO | SENSE_MANAS | SENSE_CHAN, SENSE_EMO | SENSE_MANAS | SENSE_CHAN | SENSE_GIAC},
    };
#endif

    // ================================================================
    // WEIGHT DELTA TABLE (A19 COMPLIANT MAPPING)
    // ================================================================
    // ── Kriya: Cập nhật Sinh Lý (Manas Delta) ──
    static constexpr Weight EMOTION_DELTA_JALA[config::math::EMOTION_DELTA_COUNT] = {
        0, 0, 0, 0, 0, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, +1, +1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, -2, -1
    };

    static constexpr Weight emotion_weight_delta(Byte emotion_payload) {
        bool is_payload_valid = (emotion_payload <= config::math::EMOTION_PAYLOAD_MAX);
        Byte safe_payload = emotion_payload * is_payload_valid;
        return EMOTION_DELTA_JALA[safe_payload] * is_payload_valid;
    }

    // ════════════════════════════════════════════════════════════════
    // VEDANA WEIGHT UPDATE (chia sẻ giữa manas và vedana handlers)
    // ════════════════════════════════════════════════════════════════
    inline void apply_emotion_weight_delta(Byte emotion_payload) {
        const Weight current_weight = genome::dna_get_vital_sap();
        const Weight delta = emotion_weight_delta(emotion_payload);
        
        // [TH-003] Kẹp biên ngăn tràn số. Chuyển tạm sang 16-bit (short) để cộng.
        int candidate = static_cast<int>(current_weight) + static_cast<int>(delta);
        candidate = citta_clamp(candidate, config::math::EMOTION_MIN, config::math::EMOTION_MAX);

        genome::dna_set_vital_sap(static_cast<Weight>(candidate));
    }

    // ================================================================
    // MANAS_UPDATE Handler (Opcode 0x01)
    // ================================================================
    inline ShunyataAction kriya_manas_update(const Byte* payload, int /*mask*/) {
        const Byte manas_in  = payload[PL_CATEGORY];
        const Byte sub_type  = payload[PL_SUB_TYPE];

        // Clamp Manas Range O(1)
        bool valid_manas = (manas_in >= 1) & (manas_in <= config::math::MANAS_STATES_COUNT);
        Byte safe_manas = citta_select(valid_manas, manas_in, config::math::MANAS_STATES_COUNT);
        
        // Cắn bit Apoptosis thay cho if
        genome::current_dna.shunyata_void[config::math::VOID_OFFSET_TENSION] += (!valid_manas);

        const Byte idx         = static_cast<Byte>(safe_manas - 1u);
        const Weight weight = genome::dna_get_vital_sap();
        const Byte weight_sign = (weight > 0);
        
        const Byte safe_sub = citta_select(sub_type < 8u, sub_type, 0);
        const Byte response_enum = TOPOLOGY_ROUTING_MATRIX[idx][weight_sign][safe_sub];
        const Byte response = response_enum;

        genome::dna_write_manas(response);

#if PROTOCOL_VERSION >= 3
        const Byte bitmask = BITMASK_JALA[idx][weight_sign];
        ShunyataAction final_act = {true, true, config::opcode::MANAS_FIREWALL, bitmask};
        
        
#else
        
        
#endif

        // [Phase 9.1] MANAS → drawers[5] — Ý Căn Nhất Thể kích hoạt
        Axis& manas_drawer = genome::current_dna.indriya_drawers[config::math::MANAS_DRAWER_ID];
        manas_drawer = zen::tension::axis_clamp(static_cast<int>(manas_drawer) - config::math::TENSION_INC_MANAS);

        // [TH-003] Cắt biên (-127..127) cho tính ổn định Determinism
        short candidate = static_cast<short>(weight);
        candidate = citta_clamp_s16(candidate, config::math::EMOTION_MIN, config::math::EMOTION_MAX);

        genome::dna_set_vital_sap(static_cast<Weight>(candidate));

        // ================================================================
        // DAO ĐỘNG QUA 0 (Zero-Crossing Detection)
        // A18: không phán xét giá trị, chỉ quan sát DÒNG CHẢY.
        // ================================================================
        // Bão đã qua = weight đổi dấu qua 0.
        //   before=-80, after=+3 → crossed! (bão âm tan, vọt sang dương)
        //   before=+60, after=-10 → crossed! (sóng dương sụp, rơi sang âm)
        //   before=-80, after=-10 → KHÔNG. Vẫn đang trong bão.
        //
        // Phép kiểm: (trước < 0 && sau > 0) || (trước > 0 && sau < 0)
        // Đây là quan sát thuần túy — không phán xét giá trị "đúng/sai" (A18).
        // ================================================================
        const bool crossed_zero = citta_crossed_zero(weight, candidate);

        // Crossed Zero O(1)
        bool temp_cap = (genome::current_dna.shunyata_void[config::math::VOID_OFFSET_GEN] < config::math::VOID_FILLED);
        genome::current_dna.shunyata_void[config::math::VOID_OFFSET_GEN] += (crossed_zero & temp_cap);

        // ================================================================
        // [PHẢN VỆ 2 BIÊN] Cơ chế xả cảm xúc — Emotional Discharge.
        // ================================================================
        // [Phase 8 Fix] Ngưỡng xả dựa trên axes[0] (Sinh Tồn ↔ Buông Bỏ)
        // và generational_gravity (shunyata_void[4]).
        // Trục 0 < 0 (nghiêng về A21/Buông Bỏ) → dễ xả hơn
        // Trục 0 > 0 (nghiêng về A0/Bám Víu)   → khó xả hơn
        // ================================================================
        const short abs_weight = citta_abs(candidate);

        const Axis ax0 = genome::current_dna.tensor_axes[0];
        const short ax0_abs = citta_abs(ax0);
        const unsigned threshold = 32u + static_cast<unsigned>(ax0_abs) * 4u;

        const Byte gen = genome::dna_read_generation();
        int discharge_cond = (static_cast<unsigned>(abs_weight) >= threshold) & (gen < genome::current_dna.shunyata_void[config::math::VOID_OFFSET_GEN] + 1);
        
        // Cần truyền mask vào hàm này ở Phase 8
        // zen::tension::on_emotional_storm_passed(discharge_cond); -> Hiện tại tạm bỏ vì chưa update hàm gốc
        
        const Byte current_manas = genome::dna_read_manas();
        bool is_reflect = (current_manas > config::opcode::CHAT_UPDATE);
        
        genome::dna_write_manas(current_manas - static_cast<Byte>(is_reflect & discharge_cond));
        
        bool temp_cap2 = (genome::current_dna.shunyata_void[config::math::VOID_OFFSET_GEN] < config::math::VOID_FILLED);
        genome::current_dna.shunyata_void[config::math::VOID_OFFSET_GEN] += (is_reflect & temp_cap2 & discharge_cond);
        
        bool is_living = genome::dna_has_vital_sap();
        bool reset_apop = is_reflect & is_living & discharge_cond;
        genome::current_dna.shunyata_void[config::math::VOID_OFFSET_TENSION] *= (!reset_apop);

        int nxt_vital_sap = candidate * (!discharge_cond); // Xả về 0 nếu discharge_cond = 1
        genome::dna_set_vital_sap(nxt_vital_sap);
        
        // Cần Mask vào dna_temper_gravity ở Phase sau. Tạm cho nó chạy liên tục:
        // genome::dna_temper_gravity(discharge_cond);
        return final_act;
    }

}
