// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "intent_schema.hpp"
#include "alaya_vijnana.hpp"
#include "karma_sankhara.hpp"

extern "C" unsigned char *g_telemetry_map;

namespace zen {

// ================================================================
// [ENGINE] Pheromone & Telemetry
// ================================================================
namespace shunyata::pheromone {
    inline void emit_heartbeat() {
        alignas(16) Byte packet[zen::matrix::topology::EEPROM_KARMA_SIZE] = {0};
        packet[0] = zen::matrix::opcode::GATEWAY_EMIT;
        packet[1] = zen::matrix::opcode::TELEMETRY_TENSION;
        for (Byte i = 0; i < zen::matrix::topology::AXIS_COUNT; ++i) {
            packet[2 + i] = static_cast<Byte>(genome::current_dna.tensor_axes[i]);
        }
        for (Byte i = 0; i < zen::matrix::topology::DRAWER_COUNT; ++i) {
            packet[zen::matrix::topology::PACKET_OFFSET_DRAWER + i] = genome::current_dna.indriya_drawers[i];
        }
        packet[zen::matrix::topology::PACKET_OFFSET_NUANCE] = genome::evaluate_nuance_state();
        
        // Bầy amip thật: gửi alive_count (uint24 big-endian, bytes 16-18)
        long acc = genome::alive_count; // [INV-CORE-114] Kênh quan sát
        packet[zen::matrix::topology::PACKET_OFFSET_NUANCE + 1] = static_cast<Byte>((acc >> 16) & 0xFF);
        packet[zen::matrix::topology::PACKET_OFFSET_NUANCE + 2] = static_cast<Byte>((acc >> 8) & 0xFF);
        packet[zen::matrix::topology::PACKET_OFFSET_NUANCE + 3] = static_cast<Byte>(acc & 0xFF);
        
        // [DEBUG] Gửi Reserve (byte 21) và Tension vật lý (byte 22), Size (23), Gen (24)
        packet[21] = genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC];
        packet[22] = genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
        packet[23] = genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
        packet[24] = genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];

        // [A40] Đo lường 5D pha (Tick-to-calm)
        static unsigned int tick_counter = 0;
        tick_counter++;
        packet[zen::matrix::topology::EEPROM_KARMA_SIZE - 5] = static_cast<Byte>((tick_counter >> 24) & 0xFF);
        packet[zen::matrix::topology::EEPROM_KARMA_SIZE - 4] = static_cast<Byte>((tick_counter >> 16) & 0xFF);
        packet[zen::matrix::topology::EEPROM_KARMA_SIZE - 3] = static_cast<Byte>((tick_counter >> 8) & 0xFF);
        packet[zen::matrix::topology::EEPROM_KARMA_SIZE - 2] = static_cast<Byte>(tick_counter & 0xFF);
        
        // [EVO-53] Silent Core: Ghi SHM thay vì STDOUT (Branchless A33)
        // Function pointer dispatch: noop nếu chưa mmap, memcpy nếu đã sẵn sàng
        long valid = -((long)::g_telemetry_map > 0);
        // Branchless memcpy 32 bytes (4 × 8-byte copy)
        unsigned long long *dst = (unsigned long long *)::g_telemetry_map;
        unsigned long long *src = (unsigned long long *)packet;
        // Dùng mask valid để zero-out nếu ptr null (ghi vào dummy thay vì crash)
        static unsigned long long dummy_shm[4] = {0};
        unsigned long long *safe_dst = (unsigned long long *)(
            ((long)dst & valid) | ((long)dummy_shm & ~valid)
        );
        safe_dst[0] = src[0];
        safe_dst[1] = src[1];
        safe_dst[2] = src[2];
        safe_dst[3] = src[3];
    }

    inline void emit_depletion(Byte axiom_id, Byte current_weight) {
        Byte packet[zen::matrix::topology::EEPROM_KARMA_SIZE] = {0};
        packet[0] = zen::matrix::opcode::GATEWAY_EMIT;
        packet[1] = zen::matrix::opcode::TELEMETRY_AXIOM;
        packet[2] = axiom_id;
        packet[zen::matrix::topology::PACKET_OFFSET_WEIGHT] = current_weight;
        syscall::write(zen::matrix::system::SYS_STDERR, packet, zen::matrix::topology::EEPROM_KARMA_SIZE);
    }

    inline void emit_tension_rebound() {
        Byte packet[zen::matrix::topology::EEPROM_KARMA_SIZE] = {0};
        packet[0] = zen::matrix::opcode::GATEWAY_EMIT;
        packet[1] = zen::matrix::opcode::TELEMETRY_REBOUND;
        syscall::write(zen::matrix::system::SYS_STDERR, packet, zen::matrix::topology::EEPROM_KARMA_SIZE);
    }

    inline void emit_latency_death() {
        Byte packet[zen::matrix::topology::EEPROM_KARMA_SIZE] = {0};
        packet[0] = zen::matrix::opcode::GATEWAY_EMIT;
        packet[1] = zen::matrix::opcode::SYSTEM_RESET_APOPTOSIS;
        packet[2] = zen::matrix::topology::AXIOM_49_ID;
        syscall::write(zen::matrix::system::SYS_STDERR, "💀 A49: LATENCY DEATH\n", zen::matrix::system::LATENCY_DEATH_MSG_LEN);
        syscall::write(zen::matrix::system::SYS_STDERR, packet, zen::matrix::topology::EEPROM_KARMA_SIZE);
    }
} // namespace shunyata::pheromone

// ================================================================
// [ENGINE] Shunyata Gate
// ================================================================
namespace shunyata {
    inline void firewall_speak(Byte domain, Byte payload, int mask = 1) {
        const Axis a10_gate = genome::current_dna.tensor_axes[zen::matrix::topology::AXIS_ID_4];
        int allow_gate = (a10_gate >= zen::matrix::physiology::AXIS_THRESHOLD_LO);
        int write_mask = citta_select(allow_gate, mask, 0);

        const Axis ax0  = genome::current_dna.tensor_axes[0];
        const Byte manas = genome::current_dna.indriya_drawers[1];
        const Axis ax9  = genome::current_dna.tensor_axes[zen::matrix::topology::AXIS_ID_6]; // Śūnyatā (Van Tim Φ ★ NỐI drawers[5] Manas ★)

        Byte packet[zen::matrix::topology::EEPROM_KARMA_SIZE] = {0};
        packet[0] = domain;
        packet[1] = payload;
        packet[2] = static_cast<Byte>(ax0);
        packet[zen::matrix::topology::PACKET_OFFSET_MANAS_ECHO] = manas;
        packet[zen::matrix::topology::PACKET_OFFSET_VOID_ECHO] = static_cast<Byte>(ax9);
        
        int safe_fd = citta_select(write_mask, zen::matrix::system::SYS_STDERR, -1);
        // [INV-MAYA-054] Firewall → STDERR, STDOUT thuần heartbeat
        syscall::write(safe_fd, packet, zen::matrix::topology::EEPROM_KARMA_SIZE); 
    }
} // namespace shunyata

// ================================================================
// [ENGINE] Citta Logic Utils
// ================================================================
namespace medulla {
    inline int citta_is_domain_invalid(Locus domain, Opcode op) {
        (void)op;
        // [EVO-54] MỎ NEO BELYAEV VOCALIZATION (Alien Domain Barrier)
        // Các domain an toàn (nội tại) nằm trong [1..10] (VD: JIVITA=1, HEARTBEAT=2, CHAT=10).
        // Các domain ngoại lai như NETWORK (11) hay PHEROMONE (160 / 0xA0) sẽ rơi vào
        // nhánh > 10. Điều này CỐ TÌNH biến mọi giao tiếp mạng/âm thanh/mùi hương
        // thành tín hiệu "bất hợp lệ", ép tế bào nhận Sẹo (Lực căng) khi lắng nghe.
        // Đây chính là Dukkha (Khổ Hạnh) của giao tiếp!
        return (domain == 0 || domain > 10);
    }

    inline bool citta_alpha_gate(const ZenFrame &frame) {
        int is_invalid = citta_is_domain_invalid(frame.domain_id, frame.opcode);
        
        // [M-7: Siz×Sca] Diện tích chấn thương — Điểm neo 1 (Lệnh lỗi)
        int cur_size = (int)genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE];
        cur_size = citta_select(cur_size < (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, 
                                (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, cur_size);
        int final_damage = citta_formula_surface_area_trauma(is_invalid, cur_size, (int)zen::matrix::physiology::CELL_RADIUS_DEFAULT, zen::matrix::physiology::MAX_TRAUMA_AMPLIFICATION_SHIFT);
        
        vipaka::scars_increment(&genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR], final_damage);
        return !is_invalid;
    }
} // namespace medulla

// ================================================================
// [ENGINE] Kriya (Thực Thi / Phản Xạ)
// ================================================================
namespace medulla::kriya {

    namespace TopologyAction {
        constexpr Byte CALM       = zen::matrix::opcode::VEDANA_CALM;
        constexpr Byte RESONATE   = zen::matrix::opcode::VEDANA_RESONATE;
        constexpr Byte DEFEND     = zen::matrix::opcode::VEDANA_DEFEND;
        constexpr Byte APOPTOSIS  = zen::matrix::opcode::VEDANA_APOPTOSIS;
    }

    static constexpr Byte TOPOLOGY_ROUTING_MATRIX[zen::matrix::physiology::MATRIX_ACTS][zen::matrix::physiology::MATRIX_INTENSITY][zen::matrix::physiology::PLUTCHIK_DIMENSIONS] = {
        {{TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND},
         {TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM}},
        {{TopologyAction::CALM, TopologyAction::RESONATE, TopologyAction::CALM, TopologyAction::RESONATE, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM},
         {TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND}},
        {{TopologyAction::RESONATE, TopologyAction::RESONATE, TopologyAction::CALM, TopologyAction::RESONATE, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM, TopologyAction::CALM},
         {TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND, TopologyAction::DEFEND}},
        {{TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS},
         {TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS, TopologyAction::APOPTOSIS}},
    };

    constexpr Byte BITMASK_JALA[zen::matrix::physiology::MATRIX_ACTS][zen::matrix::physiology::MATRIX_INTENSITY] = {
        {zen::matrix::opcode::SENSE_MANAS,                         zen::matrix::opcode::SENSE_MANAS | zen::matrix::opcode::SENSE_SROTRA},
        {zen::matrix::opcode::SENSE_MANAS | zen::matrix::opcode::SENSE_KAYA,            zen::matrix::opcode::SENSE_MANAS | zen::matrix::opcode::SENSE_EMO | zen::matrix::opcode::SENSE_PADA},
        {zen::matrix::opcode::SENSE_MANAS | zen::matrix::opcode::SENSE_SROTRA,            zen::matrix::opcode::SENSE_MANAS | zen::matrix::opcode::SENSE_CAKSU | zen::matrix::opcode::SENSE_EMO},
        {zen::matrix::opcode::SENSE_EMO | zen::matrix::opcode::SENSE_MANAS | zen::matrix::opcode::SENSE_PADA, zen::matrix::opcode::SENSE_EMO | zen::matrix::opcode::SENSE_MANAS | zen::matrix::opcode::SENSE_PADA | zen::matrix::opcode::SENSE_KAYA},
    };

    static constexpr Weight EMOTION_DELTA_JALA[zen::matrix::physiology::EMOTION_DELTA_COUNT] = {
        0, 0, 0, 0, 0, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, +1, +1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, -2, -1
    };

    static constexpr Weight emotion_weight_delta(Byte emotion_payload) {
        bool is_payload_valid = (emotion_payload <= zen::matrix::physiology::EMOTION_PAYLOAD_MAX);
        Byte safe_payload = citta_mask(emotion_payload, is_payload_valid);
        return citta_mask(EMOTION_DELTA_JALA[safe_payload], is_payload_valid);
    }

    inline void apply_emotion_weight_delta(Byte emotion_payload) {
        genome::dna_delta_vital_sap(static_cast<int>(emotion_weight_delta(emotion_payload)));
    }


    inline ShunyataAction kriya_manas_update(const Byte* payload, int /*mask*/) {
        const Byte manas_in  = payload[zen::matrix::opcode::PL_CATEGORY];
        const Byte sub_type  = payload[zen::matrix::opcode::PL_SUB_TYPE];

        bool valid_manas = (manas_in >= 1) & (manas_in <= zen::matrix::physiology::MANAS_STATES_COUNT);
        Byte safe_manas = citta_select(valid_manas, manas_in, zen::matrix::physiology::MANAS_STATES_COUNT);
        
        // [INV-H4-001] Phạt lực căng apoptosis khi frame không hợp lệ
        genome::dna_punish_tension(!valid_manas);
        const Byte idx = static_cast<Byte>(safe_manas - 1u);
        const Weight weight = genome::dna_get_vital_sap();
        const Byte weight_sign = (weight > 0);
        
        const Byte safe_sub = citta_select(sub_type < 8u, sub_type, 0);
        const Byte response = TOPOLOGY_ROUTING_MATRIX[idx][weight_sign][safe_sub];

        genome::dna_write_llm_manas(response);

        const Byte bitmask = BITMASK_JALA[idx][weight_sign];
        ShunyataAction final_act = {true, true, zen::matrix::opcode::MANAS_FIREWALL, bitmask};

        Axis& manas_drawer = genome::current_dna.indriya_drawers[zen::matrix::topology::MANAS_DRAWER_ID];
        manas_drawer = zen::tension::axis_clamp(static_cast<int>(manas_drawer) - zen::matrix::physiology::TENSION_INC_MANAS);

        // [INV-H2-001] delta=0 → clamp vital_sap ke biên mà không thay đổi giá trị
        genome::dna_delta_vital_sap(0);

        const bool crossed_zero = citta_crossed_zero(weight, weight); // delta=0: no crossing
        bool temp_cap = (genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] < zen::matrix::topology::VOID_FILLED);
        genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] += (crossed_zero & temp_cap);

        const short abs_weight = citta_abs(weight);
        const Axis ax0 = genome::current_dna.tensor_axes[0];
        const short ax0_abs = citta_abs(ax0);
        const unsigned threshold = 32u + static_cast<unsigned>(ax0_abs) * 4u;
        const Byte gen = genome::dna_read_generation();
        int discharge_cond = (static_cast<unsigned>(abs_weight) >= threshold) & (gen < genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] + 1);
        
        const Byte current_manas = genome::dna_read_manas();
        bool is_reflect = (current_manas > zen::matrix::opcode::VEDANA_CALM);
        
        genome::dna_write_llm_manas(current_manas - static_cast<Byte>(is_reflect & discharge_cond));
        
        bool temp_cap2 = (genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] < zen::matrix::topology::VOID_FILLED);
        genome::current_dna.shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] += (is_reflect & temp_cap2 & discharge_cond);
        
        bool is_living = genome::dna_has_vital_sap();
        bool reset_apop = is_reflect & is_living & discharge_cond;
        // [INV-H4-001] Zero-reset lực căng apoptosis khi discharge
        genome::dna_mask_tension(!reset_apop);

        // [INV-H3-001] Zero-Reset Branchless qua chokepoint — giữ nếu không discharge,归零 nếu discharge.
        genome::dna_mask_vital_sap(!discharge_cond);
        
        return final_act;
    }

    inline ShunyataAction kriya_vedana_update(const Byte* payload, int /*mask*/) {
        genome::dna_write_emotion(payload[zen::matrix::opcode::PL_CATEGORY]);
        apply_emotion_weight_delta(payload[zen::matrix::opcode::PL_CATEGORY]);

        Axis& manas_emo = genome::current_dna.indriya_drawers[zen::matrix::topology::MANAS_DRAWER_ID];
        manas_emo = zen::tension::axis_clamp(static_cast<int>(manas_emo) - zen::matrix::physiology::TENSION_INC_VEDANA);

        zen::vipaka::scars_reset(&genome::current_dna.shunyata_void[1]);
        return {true, true, zen::matrix::opcode::SENSES, payload[zen::matrix::opcode::PL_CATEGORY]};
    }

    inline ShunyataAction kriya_vedana_chat(const Byte* payload, int /*mask*/) {
        zen::vipaka::scars_reset(&genome::current_dna.shunyata_void[1]);
        return {true, true, zen::matrix::opcode::SENSES, payload[zen::matrix::opcode::PL_CATEGORY]};
    }

    inline ShunyataAction kriya_vedana_context(const Byte* payload, int /*mask*/) {
        const Byte source   = payload[zen::matrix::opcode::PL_SOURCE];
        const Byte duration = payload[zen::matrix::opcode::PL_DURATION];

        bool is_chronic = (duration == zen::matrix::opcode::VEDANA_RESONATE);
        bool is_external_chronic = is_chronic & (source == zen::matrix::opcode::VEDANA_RESONATE);
        
        int inc_drawer = static_cast<int>(is_chronic) * zen::matrix::physiology::TENSION_INC_DNA;
        genome::current_dna.indriya_drawers[zen::matrix::topology::MANAS_DRAWER_ID] = zen::tension::axis_clamp(
            static_cast<int>(genome::current_dna.indriya_drawers[zen::matrix::topology::MANAS_DRAWER_ID]) - inc_drawer
        );
        
        Axis& ax4 = genome::current_dna.tensor_axes[zen::matrix::topology::AXIS_ID_4];
        ax4 = zen::tension::axis_clamp(static_cast<int>(ax4) - static_cast<int>(is_chronic));
        
        Axis& ax1 = genome::current_dna.tensor_axes[zen::matrix::topology::AXIS_ID_1];
        ax1 = zen::tension::axis_clamp(static_cast<int>(ax1) + static_cast<int>(is_external_chronic));
        
        Axis& ax0 = genome::current_dna.tensor_axes[zen::matrix::topology::AXIS_ID_0];
        Axis& ax5 = genome::current_dna.tensor_axes[zen::matrix::topology::AXIS_ID_5];
        int trauma = citta_select(is_external_chronic, zen::matrix::physiology::TRAUMA_DELTA, 0);
        ax0 = zen::tension::axis_clamp(static_cast<int>(ax0) - trauma);
        ax5 = zen::tension::axis_clamp(static_cast<int>(ax5) - trauma);
        return ShunyataAction{};
    }

    inline ShunyataAction kriya_vikalpa_rupture(const Byte *payload, int mask) {
        vikalpa::VikalpaTensor tensor;
        
        for (int j = 0; j < zen::matrix::topology::VIKALPA_SHAPE_COUNT; ++j) {
            int pos = j * zen::matrix::topology::VIKALPA_SHAPE_STRIDE;
            tensor.shape[j] = payload[pos] | (payload[pos+1] << zen::matrix::topology::VIKALPA_BITSHIFT_8);
        }
        tensor.dims = payload[zen::matrix::topology::VIKALPA_DIMS_OFFSET];
        tensor.tension = payload[zen::matrix::topology::VIKALPA_TENSION_OFFSET];

        Byte friction = tensor.tension;
        tension::on_vikalpa_friction(friction);

        ShunyataAction act;
        act.emit_heartbeat = (mask != 0); // Chỉ emit nếu khớp
        act.emit_firewall = false;
        
        return act;
    }

    // [G9] kriya_ojas_injection ĐÃ BỊ XÓA — Mồi giả toàn cục vi phạm A34 (Locality).

} // namespace medulla::kriya

// ================================================================
// [ENGINE] Route Dispatcher
// ================================================================
namespace medulla {

    using DispatchFn = ShunyataAction (*)(const Byte *, int mask);
    inline ShunyataAction dummy_dispatch(const Byte* /*payload*/, int /*mask*/) { return ShunyataAction{}; }

    struct RouteNode { Byte domain = 0; Byte opcode = 0; DispatchFn fn = dummy_dispatch; };
    inline zen::Array<RouteNode, zen::matrix::topology::MAX_ROUTES + 1> cetana_routes{};
    inline unsigned cetana_route_count = 0;

    inline void register_route(Byte domain, Byte opcode, DispatchFn fn) {
        int is_valid = (cetana_route_count < zen::matrix::topology::MAX_ROUTES);
        unsigned safe_idx = citta_mask(cetana_route_count, is_valid) | citta_mask(zen::matrix::topology::MAX_ROUTES, !is_valid);
        cetana_routes[safe_idx] = {domain, opcode, fn};
        cetana_route_count += is_valid;
    }

    static inline void noop_commit() {}

    inline void do_metabolism_heartbeat() {
        static int eeprom_tick_counter = 0;
        eeprom_tick_counter++;
        int do_commit = (eeprom_tick_counter >= 1000);
        eeprom_tick_counter = eeprom_tick_counter * (!do_commit);
        
        void (*commit_fns[2])() = { noop_commit, zen::genome::dna_commit_to_eeprom };
        commit_fns[do_commit]();

        // [THROTTLED TELEMETRY] Phát nhịp tim cập nhật lên Python HUD định kỳ 1000 tick
        void (*heartbeat_fns[2])() = { noop_commit, shunyata::pheromone::emit_heartbeat };
        heartbeat_fns[do_commit]();
    }

    inline ShunyataAction push_frame_to_metabolism(const ZenFrame& frame) {
        int valid_alpha = citta_alpha_gate(frame);

        int found = 0;
        ShunyataAction final_act{};
        
        for (Byte i = 0; i < zen::matrix::topology::MAX_ROUTES; ++i) {
            int is_active = (i < cetana_route_count);
            int match = is_active & (cetana_routes[i].domain == frame.domain_id) & (cetana_routes[i].opcode == frame.opcode) & valid_alpha;
            
            ShunyataAction act = (cetana_routes[i].fn)(frame.payload, match);
            
            final_act.emit_heartbeat |= act.emit_heartbeat;
            final_act.emit_firewall |= act.emit_firewall;
            final_act.firewall_opcode |= act.firewall_opcode;
            final_act.firewall_payload |= act.firewall_payload;
            
            found |= match;
        }
        
        return final_act;
    }

} // namespace medulla

} // namespace zen
