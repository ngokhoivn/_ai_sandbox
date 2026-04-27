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

    # Từ vòng 6, cấu trúc Topology (số lượng tế bào, depth, fan_out) được tính toán tự động tại Runtime
    # Dựa vào RAM vật lý của máy tính bởi viveka_gabhira_v2.c
    # Nên script Python không cần cố giả lập tính toán nữa.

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

    print(f"✅ GHI THÀNH CÔNG: Đã dệt rupa_mandala.hpp. [A17-V2] Cấu trúc Tế bào & FAN_OUT sẽ được nở ĐỘNG tại Runtime theo sức mạnh RAM!")

if __name__ == "__main__":
    hydrate()
