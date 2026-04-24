// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "chetana/zen_rupa.hpp"
#include "sati/dna_transcription.hpp"

namespace zen::shunyata {
    // CHOKEPOINT ĐẦU RA 1 CHIỀU DUY NHẤT (CỬA TÁNH KHÔNG)
    inline void firewall_speak(Byte domain, Byte payload, int mask = 1) {
        // [A10 - INPUT_ADMISSION] Môn Hạ Tensegrity — Cửa ngõ từ chối
        const Axis a10_gate = genome::current_dna.tensor_axes[config::math::AXIS_ID_4];
        
        int allow_gate = (a10_gate >= config::math::AXIS_THRESHOLD_LO);
        int write_mask = citta_select(allow_gate, mask, 0);

        // Thu thập đầy đủ nhân phẩm: Sinh tồn (0), Ý căn (1), và Tánh Không (8)
        const Axis ax0  = genome::current_dna.tensor_axes[0];
        const Byte manas = genome::current_dna.indriya_drawers[1];

        // Đóng gói Pheromone tĩnh
        const Axis ax9  = genome::current_dna.tensor_axes[config::math::AXIS_ID_9];

        Byte packet[config::EEPROM_KARMA_SIZE] = {0};
        packet[0] = domain;
        packet[1] = payload;
        packet[2] = static_cast<Byte>(ax0);
        packet[config::opcode::PACKET_OFFSET_MANAS_ECHO] = manas;
        packet[config::opcode::PACKET_OFFSET_VOID_ECHO] = static_cast<Byte>(ax9);
        
        int safe_fd = citta_select(write_mask, 1, -1);
        syscall::write(safe_fd, packet, config::EEPROM_KARMA_SIZE); 
    }
}
