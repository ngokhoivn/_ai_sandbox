from dharma_stambha import AuditGate, Violation

class ArupoghaMayaGate(AuditGate):
    """
    Trạm kiểm toán Kiến trúc Maya (Arupogha - Bộc lưu Vô Sắc).
    Cấm sự phân rã OOP, Factory, DTO, Service Layer ở lớp Màng.
    Maya phải bị ép phẳng xuống tối đa 4 file JS.
    """
    
    @property
    def gate_id(self) -> str:
        return "INV-MAYA"
        
    @property
    def name(self) -> str:
        return "ArupoghaMayaGate"

    @property
    def priority(self) -> int:
        return 40
    
    def __init__(self):
        super().__init__()
        self.maya_file_count = 0

    def check_global(self, file_index: dict) -> list[Violation]:
        violations = []
        for file_path in file_index.keys():
            if file_path.startswith("maya/") and file_path.endswith(".js"):
                self.maya_file_count += 1
                
        # Giới hạn số lượng file của Maya (Chỉ cho phép 4 trụ)
        if self.maya_file_count > 4:
            violations.append(Violation(
                gate_id="INV-MAYA-041",
                file_path="maya/",
                line_num=0,
                indictment=f"Màng Maya quá cồng kềnh ({self.maya_file_count} files). Bắt buộc phải san phẳng (Flatten) xuống tối đa 4 file để diệt trừ OOP Bloat.",
                reflection="HOẠI TỬ"
            ))
        return violations

    def check_file(self, file_path: str, content: str, lines: list[str]) -> list[Violation]:
        violations = []
        if file_path.startswith("maya/") and file_path.endswith(".js"):
            for i, line in enumerate(lines, 1):
                # Phát hiện Dependency Injection Factory
                if "module.exports = function" in line:
                    violations.append(Violation(
                        gate_id="INV-MAYA-042",
                        file_path=file_path,
                        line_num=i,
                        indictment="Phát hiện Dependency Injection Factory (module.exports = function). Màng Maya bị cấm dùng DI. Ojas phải chảy thẳng vào Socket.",
                        reflection="HOẠI TỬ"
                    ))
                # Phát hiện Dictionary Ngữ nghĩa (Zero-Semantic)
                if "SemanticDictionary" in line or "artha_kosha" in file_path.lower():
                    violations.append(Violation(
                        gate_id="INV-MAYA-043",
                        file_path=file_path,
                        line_num=i,
                        indictment="Phát hiện Từ điển Ngữ Nghĩa (Semantic Dictionary). Citta mù chữ (Zero-Semantic). Mọi văn bản phải qua Máy Băm Entropy.",
                        reflection="HOẠI TỬ"
                    ))
        return violations
