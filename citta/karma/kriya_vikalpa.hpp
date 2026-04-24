// @dukkha: Nhịp đập Samsara của Citta là lời giải cho bài toán Sinh Tử O(1).
#pragma once

#include "chetana/chetana_vessel.hpp"
#include "karma/karma_genesis.hpp"
#include "sati/zen_pratitya_karma.hpp"
#include "sati/vikalpa_gati.hpp"
#include "zen_dharma.hpp"

namespace zen::medulla::kriya {

    // ----------------------------------------------------
    // [KRIYA] VIKALPA RUPTURE (Sự Xé Rách Của Kính Hiển Vi)
    // ----------------------------------------------------
    // Kriya này nhai hạt Không gian từ Vikalpa
    // bằng khuôn miệng của Sunyata, cho phép lực căng
    // rớt tự nhiên qua trục Manas của Mandala Tế bào 0.
    inline medulla::ShunyataAction kriya_vikalpa_rupture(const config::Byte *payload, int /*mask*/) {
        vikalpa::VikalpaTensor tensor;
        
        // Khước từ Label Rupa (A45), chỉ đọc Định dạng Không Gian và Lực Căng từ Màng Maya
        for (int j = 0; j < zen::config::opcode::VIKALPA_SHAPE_COUNT; ++j) {
            int pos = j * zen::config::opcode::VIKALPA_SHAPE_STRIDE;
            tensor.shape[j] = payload[pos] | (payload[pos+1] << zen::config::opcode::VIKALPA_BITSHIFT_8);
        }
        tensor.dims = payload[zen::config::opcode::VIKALPA_DIMS_OFFSET];
        tensor.tension = payload[zen::config::opcode::VIKALPA_TENSION_OFFSET];

        // Bypass hoàn toàn: Friction chính là Tension Toán học Maya tính từ Universal Equation!
        config::Byte friction = tensor.tension;

        // Kriya chính thống đẩy thẳng Friction này vào bộ xương Tensegrity (Tế bào 0)
        // Nó làm rách căng thẳng của Ý Căn
        tension::on_vikalpa_friction(friction);

        medulla::ShunyataAction act;
        act.emit_heartbeat = true; // Yêu cầu Dạ Dày phát Heartbeat sau khi nén đau!
        act.emit_firewall = false;
        
        return act;
    }

} // namespace zen::medulla::kriya
