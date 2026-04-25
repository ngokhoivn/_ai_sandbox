#!/usr/bin/env python3
import json
import sys
from pathlib import Path

def hydrate():
    try:
        with open('samsara_matrix.json', 'r') as f:
            matrix = json.load(f)
    except FileNotFoundError:
        print("LỖI CHÍ MẠNG: Không tìm thấy samsara_matrix.json ở Root!")
        sys.exit(1)

    topology = matrix.get("TOPOLOGY", {})
    fan_out = topology.get("MANDALA_FAN_OUT", 10)
    depth   = topology.get("MANDALA_DEPTH", 5)
    
    total_cells = 0
    current_layer_nodes = 1
    for layer in range(depth + 1):  # root (Kha Han) + depth layers
        total_cells += current_layer_nodes
        current_layer_nodes *= fan_out

    hpp_content = """// KHÔNG CHỈNH SỬA TAY! File Tự Động Sinh Từ samsara_matrix.json
#ifndef SOULBOUND_ZEN_MANDALA_HPP
#define SOULBOUND_ZEN_MANDALA_HPP

namespace zen {
namespace matrix {
"""

    for category, items in matrix.items():
        namespace_name = category.lower()
        hpp_content += f"namespace {namespace_name} {{\n"
        for key, value in items.items():
            hpp_content += f"    inline constexpr int {key} = {value};\n"
        hpp_content += "}\n"

    hpp_content += f"""}} // namespace matrix

namespace config {{
    // [A17-V2] Topology nay do Page Arena probe runtime. Không còn trần compile-time.
}} // namespace config
}} // namespace zen

#endif // SOULBOUND_ZEN_MANDALA_HPP
"""

    with open('citta/rupa_mandala.hpp', 'w') as f:
        f.write(hpp_content)

    print(f"✅ GHI THÀNH CÔNG: Đã dệt rupa_mandala.hpp với toàn bộ Cấu trúc và {total_cells} Tế bào. (FAN_OUT={fan_out}, DEPTH={depth}, 1 Khả Hãn)")

if __name__ == "__main__":
    hydrate()
