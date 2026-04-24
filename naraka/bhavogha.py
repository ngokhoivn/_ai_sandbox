# @dukkha: Máy chém Audit là bài giải cho sự hỗn loạn và ảo giác của mã nguồn.
import re
from typing import List
from dharma_stambha import AuditGate, Violation

class Dukkha(AuditGate):
    gate_id = "A48"
    name = "Dukkha Gate (Audit Nỗi Đau)"
    priority = 10
    
    _pattern = re.compile(r'@dukkha:\s*(.+)')
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not (file_path.endswith('.hpp') or file_path.endswith('.cpp') or file_path.endswith('.c') or file_path.endswith('.h')):
            return []
        if not (file_path.startswith('citta/') or file_path.startswith('kaya/')):
            return []
        
        # Bỏ qua tệp mandala_grid và zen_mandala vì chúng là sinh phẩm máy (generated)
        if "zen_mandala" in file_path or "mandala_grid" in file_path:
            return []
            
        # Check if the file contains @dukkha tag
        match = self._pattern.search(content)
        if not match:
            return [Violation(
                self.gate_id, "HOẠI TỬ", file_path, 1,
                "A48 Violation! Mã nguồn không có Nỗi Đau (@dukkha). Thực thể này không xứng đáng tồn tại."
            )]
        
        # Check if description is too short
        description = match.group(1).strip()
        if len(description) < 10:
             return [Violation(
                self.gate_id, "HOẠI TỬ", file_path, 1,
                "A48 Violation! Nỗi đau quá hời hợt. Hãy khai báo trung thực lực ma sát đã sinh ra đoạn code này."
            )]
            
        return []

class MembranePurity(AuditGate):
    gate_id = "INV-MAYA-006"
    name = "Bảo Lãnh Đạo Luật G-F-R-h (Fanatical Purity)"
    priority = 50
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path == "maya/veil/vijnana_sutratma.js":
            if "if (domainByte" in content or "switch (domainByte" in content or "switch (opcode" in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0, "CẤM dùng rẽ nhánh Logic tĩnh (if/switch) để điều phối Màng."))
            if "for (" in content and "packet[" in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0, "Màng chính cấm tuyệt đối chứa vòng lặp Parse Buffer."))
        
        if file_path == "maya/veil/karma_router.js":
            if "if (" in content and ".opcode" in content and "=== " in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0, "Tầng Router cấm rẽ nhánh if/else. Chỉ được return từ ROUTING_MATRIX."))
        return v

class PureFunctionTelemetryMembrane(AuditGate):
    gate_id = "INV-MAYA-052"
    name = "Chống Hardcode Offset Telemetry (Maya)"
    priority = 50
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path == "maya/core/membrane.js":
            for i, line in enumerate(content_lines):
                if re.search(r'for\s*\(\s*let\s+i\s*=\s*0;\s*i\s*<\s*9\s*;\s*i\+\+\s*\)', line):
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Hủy vòng lặp Parse cưng ép mức 9. Gọi từ CITTA.TOPOLOGY.AXIS_COUNT!"))
                if re.search(r'packet\[11\s*\+\s*i\]', line):
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Cấm Parse Drawer Offset gán cứng 11!"))
        return v
