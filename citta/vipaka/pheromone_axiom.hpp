// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "chetana/zen_rupa.hpp"
#include "sati/zen_pratitya_karma.hpp"

#include "citta/zen_survival.hpp"

namespace zen::shunyata::pheromone {

    // ================================================================
    // AXIOM HEARTBEAT PHEROMONE (DD-08 / INV-EARTH-025)
    // ================================================================
    // Đóng mạch Tensegrity phản chiếu: Báo cáo chỉ số căng võng
    // của hệ thống Axiom ra vòng lặp ngoài (Node Membrane).
    // [Phase 8.3] Kích thước chuẩn: Domain 0x0A, size = 17 bytes.
    // ================================================================

    // [Phase 8.3] ĐỊNH KỲ HEARTBEAT — [Phase 8.3] Phát 9 Trục + 6 Lục Căn + Nuance State
    // Kích thước 0x0A pheromone = 18 bytes:
    // [0]=0x0A [1]=0xA1 [2..10]=tensor_axes[0..8] [11..16]=indriya_drawers[0..5] [17]=nuance_state
    // Quy ước Node.js: 0=neutral, 1..127=Expansion, 129..255(=-127..-1)=Compression
    inline void emit_heartbeat() {
        Byte packet[config::EEPROM_KARMA_SIZE] = {0}; // Đạo luật SAMSARA: Mọi hạt bụi 32-Bytes
        packet[0] = config::opcode::GATEWAY_EMIT; // Tín hiệu Gateway
        packet[1] = config::opcode::TELEMETRY_TENSION; // Pheromone: Tension axes & drawers

        for (Byte i = 0; i < config::math::AXIS_COUNT; ++i) {
            packet[2 + i] = static_cast<Byte>(genome::current_dna.tensor_axes[i]);
        }
        for (Byte i = 0; i < config::math::DRAWER_COUNT; ++i) {
            packet[config::opcode::PACKET_OFFSET_DRAWER + i] = genome::current_dna.indriya_drawers[i];
        }
        packet[config::opcode::PACKET_OFFSET_NUANCE] = genome::evaluate_nuance_state(); // Truyền nuance tổng hợp
        
        zen::syscall::write(1, packet, config::EEPROM_KARMA_SIZE);
    }

    // [0xA2] CẢNH BÁO SUY KIỆT (DEPLETION)
    inline void emit_depletion(Byte axiom_id, Byte current_weight) {
        Byte packet[config::EEPROM_KARMA_SIZE] = {0};
        packet[0] = config::opcode::GATEWAY_EMIT;
        packet[1] = config::opcode::TELEMETRY_AXIOM;
        packet[2] = axiom_id;
        packet[config::opcode::PACKET_OFFSET_WEIGHT] = current_weight;
        zen::syscall::write(1, packet, config::EEPROM_KARMA_SIZE);
    }

    // [0xA3] BÃO ĐI QUA - TENSION REBOUND
    inline void emit_tension_rebound() {
        // Telemetry khi giông bão qua đi, tension hồi quy
        Byte packet[config::EEPROM_KARMA_SIZE] = {0};
        packet[0] = config::opcode::GATEWAY_EMIT;
        packet[1] = config::opcode::TELEMETRY_REBOUND;
        zen::syscall::write(1, packet, config::EEPROM_KARMA_SIZE);
    }

    // [0xEE] A49: MÁY CHÉM TỬ TRỄ (LATENCY DEATH)
    inline void emit_latency_death() {
        Byte packet[config::EEPROM_KARMA_SIZE] = {0};
        packet[0] = config::opcode::GATEWAY_EMIT;
        packet[1] = config::opcode::SYSTEM_RESET_APOPTOSIS; // 0x13
        packet[2] = config::math::AXIOM_49_ID; // Mã định danh A49
        zen::syscall::write(config::math::SYS_STDERR, "💀 A49: LATENCY DEATH\n", config::math::LATENCY_DEATH_MSG_LEN);
        zen::syscall::write(1, packet, config::EEPROM_KARMA_SIZE);
    }

} // namespace zen::shunyata::pheromone
