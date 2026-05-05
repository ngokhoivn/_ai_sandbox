import re

file_path = "naraka/ditthogha.py"
with open(file_path, "r") as f:
    content = f.read()

# Replace the old EpigeneticClockGate with the new one
old_class = """class EpigeneticClockGate(AuditGate):
    \"\"\"INV-CORE-127: Cấm thời gian tuyệt đối. Bắt buộc Mùi, Hoảng Loạn và Thức Ăn phải tác động tới Tuổi (Gen).\"\"\"
    gate_id = "INV-CORE-127"
    name = "Lưỡi Hái Thời Gian Ngoại Di Truyền (EVO-63)"
    priority = 23

    def check_file(self, file_path: str, content: str, content_lines: List[str] = None) -> List[Violation]:
        v = []
        if file_path == "samsara_matrix.json":
            if "SCENT_PANIC_SHIFT" not in content or "TENSION_AGING_SHIFT" not in content or "OJAS_YOUTH_SHIFT" not in content:
                v.append(Violation(self.gate_id, "TỬ HÌNH", file_path, 0,
                    "[EVO-63] CHƯA CHỈNH ĐỒNG HỒ! Thiếu các hệ số SCENT_PANIC_SHIFT, TENSION_AGING_SHIFT, OJAS_YOUTH_SHIFT."))
        elif file_path == "citta/formula_registry.hpp":
            if "citta_formula_scent_panic" not in content or "citta_formula_epigenetic_clock" not in content:
                v.append(Violation(self.gate_id, "TỬ HÌNH", file_path, 0,
                    "[EVO-63] THIẾU CÔNG THỨC LÕI! Chưa định nghĩa O(1) primitives cho SCENT_PANIC và EPIGENETIC_CLOCK."))
        elif file_path == "citta/samsara_metabolism.hpp":
            if "epigenetic_delta" not in content or "new_gen" not in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                    "[EVO-63] THỜI GIAN TUYỆT ĐỐI! Tuổi thọ (Gen) đang bị cố định. Tế bào phải bị Lão suy vì Hoảng loạn và Hồi xuân nhờ Tiên đan."))
        return v"""

new_class = """class EpigeneticClockGate(AuditGate):
    \"\"\"INV-CORE-127: Cấm thời gian tuyệt đối. Bắt buộc Hoảng Loạn và Thức Ăn phải tác động tới Tuổi (Gen).\"\"\"
    gate_id = "INV-CORE-127"
    name = "Lưỡi Hái Thời Gian Ngoại Di Truyền (EVO-63)"
    priority = 23

    def check_file(self, file_path: str, content: str, content_lines: List[str] = None) -> List[Violation]:
        v = []
        if file_path == "samsara_matrix.json":
            if "TENSION_AGING_SHIFT" not in content or "OJAS_YOUTH_SHIFT" not in content:
                v.append(Violation(self.gate_id, "TỬ HÌNH", file_path, 0,
                    "[EVO-63] CHƯA CHỈNH ĐỒNG HỒ! Thiếu các hệ số TENSION_AGING_SHIFT, OJAS_YOUTH_SHIFT."))
        elif file_path == "citta/formula_registry.hpp":
            if "citta_formula_epigenetic_clock" not in content:
                v.append(Violation(self.gate_id, "TỬ HÌNH", file_path, 0,
                    "[EVO-63] THIẾU CÔNG THỨC LÕI! Chưa định nghĩa O(1) primitives cho EPIGENETIC_CLOCK."))
        elif file_path == "citta/samsara_metabolism.hpp":
            if "epigenetic_delta" not in content or "nxt_gen" not in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                    "[EVO-63] THỜI GIAN TUYỆT ĐỐI! Tuổi thọ (Gen) đang bị cố định. Tế bào phải bị Lão suy vì Hoảng loạn và Hồi xuân nhờ Tiên đan."))
        return v"""

content = content.replace(old_class, new_class)

with open(file_path, "w") as f:
    f.write(content)
