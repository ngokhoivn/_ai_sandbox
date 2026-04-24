// maya_parser.js
// Tuân thủ Đạo luật Kyosei G-F-R-h (Tầng 2: Filter)
// Nhiệm vụ: Biến Buffer thô thành DTO Hữu Thể bằng cấu trúc SAMSARA_MATRIX.
// CẤM: Toán học thương mại, so sánh logic, thay đổi state, in ra màn hình.

function Vikalpa_DTO_Peshana(packet, topology) {
    const AX_COUNT = topology.AXIS_COUNT || 10;
    const DR_COUNT = topology.DRAWER_COUNT || 6;
    const OFFSET_AX = topology.PACKET_OFFSET_AXIS || 2;
    const OFFSET_DR = OFFSET_AX + AX_COUNT;
    const OFFSET_NU = OFFSET_DR + DR_COUNT;

    // Bóc tách Lực căng
    const axes = [];
    for (let i = 0; i < AX_COUNT; i++) {
        const raw = packet[OFFSET_AX + i];
        axes.push(raw > 127 ? raw - 256 : raw); // Lực kéo (+/-)
    }

    // Bóc tách Lục Căn (Ký ức tĩnh)
    const drawers = [];
    for (let i = 0; i < DR_COUNT; i++) {
        drawers.push(packet[OFFSET_DR + i]);
    }

    // Tọa độ Hệ tộc
    const coordOffset = (topology.PILLAR_OFFSET || 25) + 2;
    const coords = {
        k: packet[coordOffset],
        t: packet[coordOffset + 1],
        j: packet[coordOffset + 2],
        a: packet[coordOffset + 3]
    };

    return {
        domain: packet[0],
        opcode: packet[1],
        coords: coords,
        dna: {
            axes,
            drawers,
            nuanceState: packet[OFFSET_NU]
        },
        raw: packet
    };
}

module.exports = { Vikalpa_DTO_Peshana };
