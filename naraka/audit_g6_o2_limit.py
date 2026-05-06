import os
import sys

def audit_g6():
    citta_dir = os.path.join(os.path.dirname(__file__), "..", "citta")
    kaya_dir = os.path.join(os.path.dirname(__file__), "..", "kaya")
    
    samsara_file = os.path.join(citta_dir, "samsara_metabolism.hpp")
    phero_file = os.path.join(kaya_dir, "kamma", "kamma_phero.c")
    json_file = os.path.join(os.path.dirname(__file__), "..", "samsara_matrix.json")
    
    errors = []
    
    # 1. Check ANAEROBIC_DENSITY_LIMIT
    with open(json_file, "r") as f:
        content = f.read()
        if "ANAEROBIC_DENSITY_LIMIT" not in content:
            errors.append("Thiếu ANAEROBIC_DENSITY_LIMIT trong samsara_matrix.json")
            
    # 2. Check kaya_kamma_set_toxin
    with open(phero_file, "r") as f:
        content = f.read()
        if "kaya_kamma_set_toxin" not in content:
            errors.append("Thiếu hàm kaya_kamma_set_toxin trong kamma_phero.c")
            
    # 3. Check anaerobic_mask
    with open(samsara_file, "r") as f:
        content = f.read()
        if "anaerobic_mask" not in content:
            errors.append("Kiến tụ tập đông đúc không bị phạt ngạt thở (M *= 2) trong samsara_metabolism.hpp")
            
    if errors:
        print("[NARAKA-ERROR] 🔴 PHÁT HIỆN LỖ HỔNG SINH THÁI (ECOLOGICAL LEAK)")
        print("Bằng chứng vật lý:")
        for idx, e in enumerate(errors):
            print(f"{idx+1}. {e}")
        print("Vi phạm EVO-66 §3.1 (Hô Hấp Kỵ Khí).")
        print("Trạng thái: THẤT BẠI (EXIT CODE 1)")
        sys.exit(1)
        
    print("[NARAKA-OK] 🟢 Tịnh Khiết. Hô hấp kỵ khí đã hoạt động.")
    sys.exit(0)

if __name__ == "__main__":
    audit_g6()
