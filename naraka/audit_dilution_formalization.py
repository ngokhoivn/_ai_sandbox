import os
import re
import sys

def audit_dilution():
    citta_dir = os.path.join(os.path.dirname(__file__), "..", "citta")
    samsara_file = os.path.join(citta_dir, "samsara_metabolism.hpp")
    
    if not os.path.exists(samsara_file):
        print(f"[NARAKA] Không tìm thấy {samsara_file}")
        sys.exit(1)
        
    with open(samsara_file, "r") as f:
        content = f.read()
        
    # Tìm sự xuất hiện của phép chia trực tiếp cho local_quorum
    if "raw_food / local_quorum" in content or "citta_select(quorum_grid[q_idx]" in content:
        print("[NARAKA-ERROR] 🔴 PHÁT HIỆN LỖ HỔNG NHIỆT ĐỘNG HỌC (THERMODYNAMIC LEAK)")
        print("Bằng chứng vật lý: Logic pha loãng (Physical Dilution) đang bị hardcode trực tiếp")
        print("trong samsara_metabolism.hpp bằng phép toán số học thô thiển:")
        print("  int local_quorum = citta_select(quorum_grid[q_idx] > 0, quorum_grid[q_idx], 1);")
        print("  int food_only = raw_food / local_quorum;")
        print("----------------------------------------------------------------------")
        print("Vi phạm EVO-49 (SSOT Formula Formalization): Mọi hiện tượng vật lý")
        print("đều bắt buộc phải được chuẩn hóa thành hàm citta_formula_* trong prajna_ganita.hpp")
        print("Trạng thái: THẤT BẠI (EXIT CODE 1)")
        sys.exit(1)
        
    print("[NARAKA-OK] 🟢 Tịnh Khiết. Logic pha loãng đã được chuẩn hóa vào ganita.hpp.")
    sys.exit(0)

if __name__ == "__main__":
    audit_dilution()
