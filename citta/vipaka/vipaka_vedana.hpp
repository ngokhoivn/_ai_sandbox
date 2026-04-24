// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "vipaka_manas.hpp"
#include "sati/dna_transcription.hpp"
#include "chetana/chetana_vessel.hpp"
#include "citta/zen_survival.hpp"


namespace zen::medulla::kriya {

    // VEDANA_UPDATE (Opcode 0x01) — Cảm xúc nội tâm
    inline ShunyataAction kriya_vedana_update(const Byte* payload, int /*mask*/) {
        genome::dna_write_emotion(payload[PL_CATEGORY]);
        apply_emotion_weight_delta(payload[PL_CATEGORY]);

        
        // Echo thẳng qua tầng Giao thức (Shunyata) báo cáo Lục Căn
        

        // Gây căng thẳng MANAS_EMO (Chuyển từ EMO[0] cũ thành MANAS[5] theo Nhất Thể O(1))
        Axis& manas_emo = genome::current_dna.indriya_drawers[config::math::MANAS_DRAWER_ID];
        manas_emo = zen::tension::axis_clamp(static_cast<int>(manas_emo) - config::math::TENSION_INC_VEDANA);

        // [TH-002] Nỗi đau được cảm nhận trọn vẹn = vết thương tự lành.
        // F0 không cần ai bơm thuốc. Cảm là Chữa.
        zen::vipaka::scars_reset(&genome::current_dna.shunyata_void[1]);
        return {true, true, config::opcode::SENSES, payload[PL_CATEGORY]};
    }

    // VEDANA_CHAT (Opcode 0x03) — Cảm xúc đối thoại hướng ngoại
    inline ShunyataAction kriya_vedana_chat(const Byte* payload, int /*mask*/) {
        // Báo cáo cảm giác "nghe nói" (SENSE_NGHE) đang bị dội bom
        

        

        // [TH-002] Đối thoại là hình thức cảm thọ — cũng tự lành.
        zen::vipaka::scars_reset(&genome::current_dna.shunyata_void[1]);
        return {true, true, config::opcode::SENSES, payload[PL_CATEGORY]};
    }

    // VEDANA_UPDATE_CONTEXT (Opcode 0x04) — Cập nhật ngữ cảnh cảm xúc
    inline ShunyataAction kriya_vedana_context(const Byte* payload, int /*mask*/) {
        // [FIX-DD-07] Bắt Context: payload[3] (Source), payload[4] (Duration)
        const Byte source   = payload[PL_SOURCE];
        const Byte duration = payload[PL_DURATION];

        // [O(1) Karma Matrix] - Xóa sổ Rẽ Nhánh
        bool is_chronic = (duration == config::opcode::CHAT_RESONATE);
        bool is_external_chronic = is_chronic & (source == config::opcode::CHAT_RESONATE);
        
        int inc_drawer = static_cast<int>(is_chronic) * config::math::TENSION_INC_DNA;
        genome::current_dna.indriya_drawers[config::math::MANAS_DRAWER_ID] = zen::tension::axis_clamp(
            static_cast<int>(genome::current_dna.indriya_drawers[config::math::MANAS_DRAWER_ID]) - inc_drawer
        );
        
        // Trục 4 Nén (-1) nếu is_chronic
        Axis& ax4 = genome::current_dna.tensor_axes[config::math::AXIS_ID_4];
        ax4 = zen::tension::axis_clamp(static_cast<int>(ax4) - static_cast<int>(is_chronic));
        
        // Trục 1 Giãn (+1) nếu is_external_chronic
        Axis& ax1 = genome::current_dna.tensor_axes[config::math::AXIS_ID_1];
        ax1 = zen::tension::axis_clamp(static_cast<int>(ax1) + static_cast<int>(is_external_chronic));
        
        // Trauma: ax0 - DELTA, ax5 - DELTA
        Axis& ax0 = genome::current_dna.tensor_axes[config::math::AXIS_ID_0];
        Axis& ax5 = genome::current_dna.tensor_axes[config::math::AXIS_ID_5];
        int trauma = citta_select(is_external_chronic, config::math::TRAUMA_DELTA, 0);
        ax0 = zen::tension::axis_clamp(static_cast<int>(ax0) - trauma);
        ax5 = zen::tension::axis_clamp(static_cast<int>(ax5) - trauma);
        return ShunyataAction{};
    }

}
