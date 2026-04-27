import os
import json

ROOT_DIR = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
MATRIX_PATH = os.path.join(ROOT_DIR, "docs", "ARCHITECTURE", "SAMSARA_MATRIX.json")
HPP_OUT = os.path.join(ROOT_DIR, "citta", "rupa_mandala.hpp")
JSON_OUT = os.path.join(ROOT_DIR, "membrane", "data", "citta_config.json")

def main():
    if not os.path.exists(MATRIX_PATH):
        print(f"❌ KHÔNG TÌM THẤY {MATRIX_PATH}")
        return

    with open(MATRIX_PATH, 'r', encoding='utf-8') as f:
        matrix = json.load(f)

    # Đùn ra Nhánh Trái (C++)
    hpp_content = "// KHÔNG CHỈNH SỬA TAY! File Tự Động Sinh Từ SAMSARA_MATRIX.json\n"
    hpp_content += "#pragma once\n\nnamespace zen::matrix {\n"
    for category, items in matrix.items():
        hpp_content += f"    namespace {category.lower()} {{\n"
        for key, val in items.items():
            hpp_content += f"        inline constexpr int {key} = {val};\n"
        hpp_content += "    }\n"
    hpp_content += "}\n"

    with open(HPP_OUT, 'w', encoding='utf-8') as f:
        f.write(hpp_content)

    # Đùn ra Nhánh Phải (JS)
    os.makedirs(os.path.dirname(JSON_OUT), exist_ok=True)
    with open(JSON_OUT, 'w', encoding='utf-8') as f:
        json.dump(matrix, f, indent=4)
        
    print(f"🌈 Sự Kiện Tensegrity Đối Xứng Đã Nổ: C++ và JS đều đã cúi đầu trước Ma Trận (Cấu trúc nở động ở Runtime).")

if __name__ == "__main__":
    main()
