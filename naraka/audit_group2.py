from dharma_stambha import AuditGate, Violation
import re
from typing import List

class Group2HeatAgitationGate(AuditGate):
    gate_id = "INV-EARTH-034"
    name = "Kích Động Nhiệt Năng (Heat Agitation)"
    priority = 40

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path == "kaya/indriya/cakkhu_nav.c":
            for i, line in enumerate(content_lines, 1):
                if line.strip().startswith("//"): continue
                if "citta_formula_ojas_excitement" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i, "TỘI CHẾT! Kiến đang hưng phấn vì bóng râm thay vì hoảng loạn vì phơi nắng. Bắt buộc phải thay bằng citta_formula_heat_agitation!"))
        if file_path == "citta/formula_registry.hpp":
            for i, line in enumerate(content_lines, 1):
                if line.strip().startswith("//"): continue
                if "citta_formula_movement_thrust" in line and "f_ojas_scent" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i, "TỘI CHẾT! Tham số mồ côi: f_ojas_scent vẫn còn trong signature. Phải đổi thành f_heat_agitation!"))
        if file_path == "docs/EVOLUTION/49_FORMULA_FORMALIZATION.md":
            for i, line in enumerate(content_lines, 1):
                if line.strip().startswith("//"): continue
                if "citta_formula_ojas_excitement" in line and "BỊ BÃI BỎ" not in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i, "TỘI CHẾT! Lỗi mồ côi tài liệu. Hàm ojas_excitement đã bị xóa nhưng chưa gắn WARNING BÃI BỎ trong 49_FORMULA!"))
        return v
