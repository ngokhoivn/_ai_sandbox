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
        if file_path.endswith('zen_dharma.hpp') or file_path.endswith('zen_survival.hpp') or file_path.endswith('zen_rupa.hpp') or file_path.endswith('zen_config.hpp'):
            return []
        
        # Bỏ qua tệp mandala_grid và zen_mandala vì chúng là sinh phẩm máy (generated)
        if "rupa_mandala" in file_path or "mandala_grid" in file_path:
            return []
        # Bỏ qua file rỗng (0 bytes) — bóng ma bị kẹt OS không thể xóa
        if not content.strip():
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

