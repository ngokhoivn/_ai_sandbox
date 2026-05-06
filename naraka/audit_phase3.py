#!/usr/bin/env python3
import os
import sys

def check_phase3_membrane():
    errors = []
    
    # Check 1: samsara_matrix.json for SPORE_SHIFT and Q10_SHIFT
    with open('samsara_matrix.json', 'r') as f:
        content = f.read()
        if '"SPORE_SHIFT"' not in content:
            errors.append("[INV-EARTH-035|ẢO GIÁC] samsara_matrix.json: Thiếu hằng số SPORE_SHIFT cho Bào Tử.")
        if '"Q10_SHIFT"' not in content:
            errors.append("[INV-EARTH-035|ẢO GIÁC] samsara_matrix.json: Thiếu hằng số Q10_SHIFT cho Nhiệt Sinh.")

    # Check 2: samsara_metabolism.hpp for heat_val
    with open('citta/samsara_metabolism.hpp', 'r') as f:
        meta_content = f.read()
        if "heat_val = citta_select(water_val == 0" in meta_content:
            errors.append("[INV-EARTH-036|HOẠI TỬ] citta/samsara_metabolism.hpp: Lỗi định nghĩa Heat. Mặt trời không sinh ra từ việc thiếu nước!")
        if "citta_formula_sporulation" not in meta_content:
            errors.append("[INV-EARTH-037|HOẠI TỬ] citta/samsara_metabolism.hpp: Thiếu cơ chế Sporulation. M(Metabolism) không được phép chạy khi Reserve cạn.")
        if "citta_formula_q10_metabolism" not in meta_content:
            errors.append("[INV-EARTH-038|HOẠI TỬ] citta/samsara_metabolism.hpp: Thiếu Q10 Temperature. Heat không tác động lên quá trình trao đổi chất.")

    if errors:
        print("🔥 NARAKA TRỖI DẬY! PHÁN QUYẾT TỪ TỨ BỘC LƯU:")
        for err in errors:
            print(f"  💀 {err}")
        print("❌ Máy chém Naraka đã hạ. Ngừng đúc nhục thể.")
        sys.exit(1)
    else:
        print("✅ Tịnh Khiết 100%. Đứa trẻ an toàn.")
        sys.exit(0)

if __name__ == "__main__":
    check_phase3_membrane()
