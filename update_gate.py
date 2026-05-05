import re

file_path = "naraka/ditthogha.py"
with open(file_path, "r") as f:
    content = f.read()

# Replace the old SomaticAtrophyGate with the new one
old_class = """class SomaticAtrophyGate(AuditGate):
    \"\"\"INV-CORE-128: Nhục thể phải chịu hậu quả vật lý. Đói làm teo nhỏ, sẹo cản trở di chuyển, lết chậm thì bốc mùi nồng nặc.\"\"\"
    gate_id = "INV-CORE-128"
    name = "Lưỡi Hái Teo Tóp Nhục Thể (EVO-64)"
    priority = 24

    def check_file(self, file_path: str, content: str, content_lines: List[str] = None) -> List[Violation]:
        v = []
        if file_path == "samsara_matrix.json":
            if "RESERVE_ATROPHY_SHIFT" not in content or "SCAR_CRIPPLE_SHIFT" not in content or "VELOCITY_WIND_SHIFT" not in content:
                v.append(Violation(self.gate_id, "TỬ HÌNH", file_path, 0,
                    "[EVO-64] THIẾU HỆ SỐ SUY TÀN! Chưa định nghĩa các Shift mỏ neo cho Teo Tóp, Què Quặt và Gió Động Năng."))
        elif file_path == "citta/formula_registry.hpp":
            if "citta_formula_somatic_atrophy" not in content or "citta_formula_scar_cripple" not in content or "citta_formula_velocity_wind" not in content:
                v.append(Violation(self.gate_id, "TỬ HÌNH", file_path, 0,
                    "[EVO-64] THIẾU PHẪU THUẬT! Chưa có O(1) primitives cho Sự Teo Tóp (Atrophy), Què Quặt (Cripple) và Gió (Wind)."))
        elif file_path == "citta/samsara_metabolism.hpp":
            if "citta_formula_somatic_atrophy" not in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                    "[EVO-64] VỎ BỌC BẤT TỬ! Khi Máu (Reserve) cạn kiệt, Kích thước (Size) vẫn không đổi. Nó phải teo nhỏ lại để giảm thuế tiêu hao!"))
        return v"""

new_class = """class SomaticAtrophyGate(AuditGate):
    \"\"\"INV-CORE-128: Nhục thể phải chịu hậu quả vật lý. Đói làm teo nhỏ, sẹo cản trở di chuyển, lết chậm thì bốc mùi nồng nặc, già thì chạy chậm bốc mùi, khí độc rách da.\"\"\"
    gate_id = "INV-CORE-128"
    name = "Lưỡi Hái Hoại Tử Toàn Diện (EVO-64)"
    priority = 24

    def check_file(self, file_path: str, content: str, content_lines: List[str] = None) -> List[Violation]:
        v = []
        if file_path == "samsara_matrix.json":
            required_shifts = ["RESERVE_ATROPHY_SHIFT", "SCAR_CRIPPLE_SHIFT", "VELOCITY_WIND_SHIFT", "SENILITY_DRAG_SHIFT", "OLD_AGE_SCENT_SHIFT", "ACID_BURN_SHIFT"]
            if not all(shift in content for shift in required_shifts):
                v.append(Violation(self.gate_id, "TỬ HÌNH", file_path, 0,
                    "[EVO-64] THIẾU HỆ SỐ HOẠI TỬ! Cần 6 Shift mỏ neo cho Teo Tóp, Què Quặt, Gió, Lão Suy, Mùi Già, và Bỏng Axit."))
        elif file_path == "citta/formula_registry.hpp":
            required_formulas = ["citta_formula_somatic_atrophy", "citta_formula_scar_cripple", "citta_formula_velocity_wind", "citta_formula_senility_drag", "citta_formula_old_age_scent", "citta_formula_acid_burn"]
            if not all(f in content for f in required_formulas):
                v.append(Violation(self.gate_id, "TỬ HÌNH", file_path, 0,
                    "[EVO-64] THIẾU PHẪU THUẬT! Chưa định nghĩa đủ 6 O(1) primitives cho Combo Hoại Tử Toàn Diện."))
        elif file_path == "citta/samsara_metabolism.hpp":
            if "citta_formula_somatic_atrophy" not in content or "citta_formula_senility_drag" not in content or "citta_formula_acid_burn" not in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                    "[EVO-64] CHƯA NHÚNG CÁP TENSEGRITY! Vòng lặp chuyển hóa phải chứa đầy đủ sự Hoại Tử vật lý."))
        return v"""

content = content.replace(old_class, new_class)

with open(file_path, "w") as f:
    f.write(content)
