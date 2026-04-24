// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once
#include "chetana/chetana_vessel.hpp"
#include "sati/zen_pratitya_karma.hpp"

namespace zen::medulla {

    // ================================================================
    // IGNITE_MEDULLA — Trạm trung chuyển Routing
    // Phần thực thi đã được tách ra main.cpp
    // Tuyến đường nội tại được đóng gói ở Karma
    // ================================================================
    using DispatchFn = ShunyataAction (*)(const Byte *, int mask);
    inline ShunyataAction dummy_dispatch(const Byte* /*payload*/, int /*mask*/) { return ShunyataAction{}; }

    struct RouteNode { Byte domain = 0; Byte opcode = 0; DispatchFn fn = dummy_dispatch; };
    inline zen::Array<RouteNode, config::math::MAX_ROUTES + 1> cetana_routes{};
    inline unsigned cetana_route_count = 0;

    inline void register_route(Byte domain, Byte opcode, DispatchFn fn) {
        int is_valid = (cetana_route_count < config::math::MAX_ROUTES);
        unsigned safe_idx = cetana_route_count * is_valid + config::math::MAX_ROUTES * (!is_valid);
        cetana_routes[safe_idx] = {domain, opcode, fn};
        cetana_route_count += is_valid;
    }

    // Hàm chạy không điều kiện mỗi vòng lặp để duy trì Heartbeat Sống
    inline void do_metabolism_heartbeat() {
        // Khắc ghi bộ nhớ 32-Bytes tĩnh xuống đĩa (Chống Alzheimer)
        zen::genome::dna_commit_to_eeprom();
    }

    // Hàm O(N) mồi tín hiệu thẳng từ Pipe (Không qua Buffer)
    inline ShunyataAction push_frame_to_metabolism(const ZenFrame& frame) {
        int valid_alpha = citta_alpha_gate(frame);

        // on_frame_admitted now takes a mask to not increment tension if invalid
        // zen::tension::on_frame_admitted(valid_alpha); 
        // [FIXME] Phải cập nhật nguyên mẫu on_frame_admitted ở Phase 8
        // Hiện tại Tạm bỏ qua gọi nếu valid_alpha=0 (bằng cách cho nó làm dummy action, nhưng hàm này là void)
        // Bắt buộc gọi nhưng phải mask. Tạm thời pass vô:
        // zen::tension::on_frame_admitted(valid_alpha);

        int found = 0;
        ShunyataAction final_act{};
        
        for (Byte i = 0; i < config::math::MAX_ROUTES; ++i) {
            int is_active = (i < cetana_route_count);
            int match = is_active & (cetana_routes[i].domain == frame.domain_id) & (cetana_routes[i].opcode == frame.opcode) & valid_alpha;
            
            ShunyataAction act = (cetana_routes[i].fn)(frame.payload, match);
            
            final_act.emit_heartbeat |= act.emit_heartbeat;
            final_act.emit_firewall |= act.emit_firewall;
            final_act.firewall_opcode |= act.firewall_opcode;
            final_act.firewall_payload |= act.firewall_payload;
            
            found |= match;
        }
        
        // int not_found = (!found) & valid_alpha;
        // zen::tension::on_orphan_intent((!found) & valid_alpha); // [FIXME] Phase 8
        
        return final_act;
    }

}
