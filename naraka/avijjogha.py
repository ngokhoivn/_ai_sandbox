# @dukkha: Máy chém Audit là bài giải cho sự hỗn loạn và ảo giác của mã nguồn.
import re
from typing import List
from dharma_stambha import AuditGate, Violation

class Axiom45Config(AuditGate):
    gate_id = "INV-META-045"
    name = "Axiom 45 - Sinh Thái Bất Nhị & Hàm Thuần Túy"
    priority = 1
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        violations = []
        
        # 1. Các File JSON Lậu/Đạo Nhái
        if file_path == 'maya/bija/citta_config.json':
            violations.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                "Axiom 45 Bị Xé Nát: Lớp Maya chứa Config Đạo Nhái (citta_config.json). Phải dồn về Root!"))
                
        if file_path == 'docs/ARCHITECTURE/SAMSARA_MATRIX.json':
            violations.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                "Axiom 45 Bị Xé Nát: Tài liệu chứa Config Cũ (SAMSARA_MATRIX.json). Đẩy ra Root!"))
                
        # 2. Xóa Ký Ức Vọng Tưởng (Vi phạm Pure Function)
        if file_path == 'citta/sati/vikalpa_jala.hpp':
            violations.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                "Vi Phạm Pure Function Đỉnh Điểm: Lưu trữ 214 Rupa Ngôn ngữ (Ký Ức Magika). Phải bị Đốt Sạch!"))
                
        # 3. Trạm Gắt Màng Maya Không được gọi citta_config
        if file_path.endswith('.js'):
            for i, line in enumerate(content_lines):
                if 'citta_config.json' in line:
                    violations.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "Màng Maya đang cầu viện File Config Lậu (citta_config.json). Dị giáo!"))
        
        return violations

class MagicNumber(AuditGate):
    gate_id = "INV-CORE-035"
    name = "Lưỡi Hái Ma Số"
    priority = 10
    
    _pattern = re.compile(r'\b(0x[0-9A-Fa-f]+|[3-9]|[1-9][0-9]+)\b')
    _exempt_files = {"zen_dharma.hpp", "zen_mandala.hpp", "zen_rupa.hpp", "chetana_vessel.hpp", "zen_survival.hpp", "tract_locus.hpp", "zen_pratitya_rupa.hpp"}
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not (file_path.endswith('.hpp') or file_path.endswith('.cpp')) or not file_path.startswith('citta/'):
            return []
        if "CITTA CURSE SEAL" in content:
            return []
        if any(ignored in file_path for ignored in self._exempt_files):
            return []
            
        violations = []
        # Strip comments
        clean_content = re.sub(r'//.*', '', content)
        clean_content = re.sub(r'/\*.*?\*/', '', clean_content, flags=re.DOTALL)
        clean_content = re.sub(r'".*?"', '""', clean_content)
        
        for i, line in enumerate(clean_content.splitlines()):
            if "[BYPASS_MAGIC]" in content_lines[i]: continue
            if line.strip().startswith('#'): continue
            
            matches = self._pattern.findall(line)
            if matches:
                violations.append(Violation(
                    self.gate_id, "ẢO GIÁC", file_path, i + 1,
                    f"Lưỡi Hái Ma Số chém trúng: {matches}. Hãy định nghĩa Enum/Const tĩnh."
                ))
        return violations

class OghaMagicHex(AuditGate):
    gate_id = "INV-MAYA-014"
    name = "Tuyệt Diệt Ma Số Màng (Magic Hex)"
    priority = 10
    _pattern = re.compile(r'0x[0-9A-Fa-f]+')
    
    def check_file(self, file_path: str, content: str, lines: List[str]) -> List[Violation]:
        if not file_path.startswith('maya/'): return []
        if file_path.endswith('.json'): return [] # Cho phép text trong file json
        v = []
        for i, line in enumerate(lines):
            inline_clean = re.sub(r'//.*', '', line)
            if inline_clean.strip() and self._pattern.search(inline_clean):
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Phát hiện Ma Số Hex (0x..). Màng đang mất kết nối với Citta Config!"))
        return v

class CITTAIndexSync(AuditGate):
    gate_id = "INV-IRON-13"
    name = "Iron Rule 13: Đồng Bộ Bảng Chỉ Mục"
    priority = 1
    
    _link_pattern = re.compile(r'\[([^\]]+)\]\(([^)]+)\)')

    def check_global(self, file_index: dict[str, str]) -> List[Violation]:
        violations = []
        citta_inv_content = file_index.get("CITTA_INV.md", "")
        
        if not citta_inv_content:
            violations.append(Violation(self.gate_id, "HOẠI TỬ", "CITTA_INV.md", 0, "Không tìm thấy tệp cốt lõi CITTA_INV.md! Nguồn Sự Thật Chân Lý đã biến mất!"))
            return violations

        lines = citta_inv_content.splitlines()
        in_table = False
        
        for i, line in enumerate(lines):
            # Nhận diện khu vực bảng Master Index
            if line.startswith('## I. BẢNG CHỈ MỤC ĐẠO LUẬT'):
                in_table = True
            elif line.startswith('## II.'):
                in_table = False
                
            if in_table and '|' in line:
                for match in self._link_pattern.finditer(line):
                    link_text = match.group(1)
                    link_path = match.group(2)
                    
                    # Chuẩn hóa path: xoá './' ở đầu nếu có vì file_index không chứa './'
                    clean_path = link_path[2:] if link_path.startswith('./') else link_path
                    
                    # Nếu link path không phải là markdown hoặc cấu trúc vật lý, bỏ qua
                    if not clean_path.endswith('.md'):
                        continue
                        
                    if clean_path not in file_index:
                        violations.append(Violation(
                            self.gate_id, "HOẠI TỬ", "CITTA_INV.md", i+1,
                            f"Bảng Khai Khảo đang trỏ vào hư vô! Tệp được liệt kê '{link_path}' không tồn tại hoặc sai đường dẫn vật lý."
                        ))
                        
        return violations

class OghaMembraneDrift(AuditGate):
    gate_id = "INV-MAYA-037"
    name = "Màng Ký Sinh Ngoại Bang"
    priority = 10
    _pattern = re.compile(r'const\s*(DOMAIN|OPCODE|PHEROMONE_SIZE)\s*=\s*\{[^}]*0x[0-9A-Fa-f]+[^}]*\}')
    def check_file(self, file_path: str, content: str, lines: List[str]) -> List[Violation]:
        if 'membrane_protocol.js' not in file_path: return []
        if self._pattern.search(content):
            return [Violation(self.gate_id, "HOẠI TỬ", file_path, 0, "Lớp Màng tự định nghĩa Hex cho Config C++ gây gãy ống!")]
        return []
