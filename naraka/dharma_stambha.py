# @dukkha: Máy chém Audit là bài giải cho sự hỗn loạn và ảo giác của mã nguồn.
from dataclasses import dataclass
from typing import List, Optional

@dataclass
class Violation:
    gate_id: str
    reflection: str  # "HOẠI TỬ" | "VẤY BẨN" | "ẢO GIÁC"
    file_path: str
    line_num: int
    indictment: str # Bản luận tội

class AuditGate:
    """
    Tiên Đề A22 Bounded Impurity: PURE LOGIC LAYER
    Tuyệt đối không chứa System Calls (print, fs).
    Chỉ được nhận đầu vào dạng Text và sinh đầu ra dạng Violation List.
    """
    
    @property
    def gate_id(self) -> str:
        raise NotImplementedError()
        
    @property
    def name(self) -> str:
        raise NotImplementedError()

    @property
    def priority(self) -> int:
        """
        Thứ bậc phán xét:
        0-9: Meta (SSOT, INV existence)
        10-29: Syntax/Crime (Stdlib, Syscall, Dukkha)
        30-49: Architecture (Backflow, Layers)
        50+: Logic/Performance (Branchless, A49)
        """
        return 100
        
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        """Hook for file-level scanning (C++, JS)."""
        return []
        
    def check_global(self, file_index: dict[str, str]) -> List[Violation]:
        """Hook for multi-file cross-referencing."""
        return []
