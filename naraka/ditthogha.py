# @dukkha: Máy chém Audit là bài giải cho sự hỗn loạn và ảo giác của mã nguồn.
import re
from typing import List
from dharma_stambha import AuditGate, Violation


class OrphanSweeper(AuditGate):
    gate_id = "INV-CORE-099"
    name = "Lưới Quét Bóng Ma (Ghost/Orphan Sweeper)"
    priority = 50
    
    _include_pattern = re.compile(r'^\s*#include\s*["<]([^">]+)[">]', re.MULTILINE)
    
    def check_global(self, file_index: dict[str, str]) -> List[Violation]:
        violations = []
        referenced_full_paths = set()
        
        # 1. Thu thập và chuẩn hóa đường dẫn include
        # AGNI.sh biên dịch với `-I citta`, nên các include sẽ ngầm định gốc là citta/
        # Đồng thời C++ cũng ưu tiên file trong cùng thư mục (Relative)
        for file_path, content in file_index.items():
            dir_path = "/".join(file_path.split('/')[:-1])
            for match in self._include_pattern.finditer(content):
                inc_path = match.group(1)
                
                if inc_path.startswith("citta/"):
                    referenced_full_paths.add(inc_path)
                else:
                    # Khả năng 1: File nằm ở root citta/ (do có -I citta)
                    referenced_full_paths.add("citta/" + inc_path)
                    # Khả năng 2: File nằm cùng thư mục với file hiện tại
                    if dir_path:
                        referenced_full_paths.add(dir_path + "/" + inc_path)
                
        # 2. Quét các file trong citta/
        roots = ["citta/samsara_yantra.cpp"] # Gốc không bị include
        for file_path in file_index.keys():
            if not file_path.startswith('citta/'): continue
            if 'chetana' in file_path or 'sati' in file_path or 'karma' in file_path or 'vipaka' in file_path: continue
            if file_path.endswith('zen_dharma.hpp') or file_path.endswith('zen_survival.hpp') or file_path.endswith('zen_rupa.hpp') or file_path.endswith('zen_config.hpp'): continue
            if not file_path.endswith(('.hpp', '.cpp', '.h', '.c')): continue
            if file_path in roots: continue
            
            if file_path not in referenced_full_paths:
                violations.append(Violation(
                    self.gate_id, "HOẠI TỬ", file_path, 0, 
                    f"BÓNG MA VẬT LÝ: File mồ côi không hề được ai #include. Lãng phí tài nguyên, vi phạm Axiom 21!"
                ))
                
        return violations

class AntiMagicNumberStaticAssert(AuditGate):
    gate_id = "INV-CORE-098"
    name = "Cấm Magic Number Trong Static Assert"
    priority = 30
    _pattern = re.compile(r'\bstatic_assert\b.*\s*(?:==|!=|>|<|>=|<=)\s*(0x[0-9a-fA-F]+|\d+)')
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not file_path.startswith('citta/') or not file_path.endswith(('.hpp', '.h', '.cpp')): return []
        v = []
        for i, line in enumerate(content_lines):
            if line.strip().startswith('//'): continue
            # Bỏ qua dòng so sánh size, vì array size vẫn có thể so sánh trực tiếp
            if ('.size()' in line or 'sizeof' in line) and self._pattern.search(line): continue
            
            if self._pattern.search(line):
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Lén lút dùng Magic Number (số nguyên/hex) trong static_assert. Hãy dùng hàm constexpr để tính toán kích thước động thay vì hardcode!"))
        return v

class BardoSymmetryDual(AuditGate):
    gate_id = "INV-BARDO-001"
    name = "Audit Kép Dải Phân Cách Đối Xứng (Symmetric Tension)"
    
    _citta_include_pattern = re.compile(r'^\s*#include\s*["<](.*(?:bardo/|_ai_sandbox/).*)[">]', re.MULTILINE)
    _bardo_include_cpp = re.compile(r'^\s*#include\s*"(.*)\.h"', re.MULTILINE)

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        violations = []
        
        # [CHIỀU A] CHIỀU THUẦN KHIẾT: Lõi Citta tuyệt đối mù trước Cầu và AI
        if file_path.startswith('citta/') and file_path.endswith(('.cpp', '.hpp', '.h')):
            for i, line in enumerate(content_lines):
                if line.strip().startswith('//'): continue
                if self._citta_include_pattern.search(line):
                    violations.append(Violation(
                        self.gate_id, "HOẠI TỬ", file_path, i+1, 
                        "Cấm lây nhiễm chéo! Lõi Citta không được chạm mắt đến bardo/ hay _ai_sandbox/."
                    ))
                    
        # [CHIỀU B] CHIỀU KẾT NỐI: Cầu nối (Bardo) phải làm đúng chức phận (phải bám vào Citta)
        # vaca.cpp: Engine âm thanh standalone - Zero-Include theo thiết kế (Catmull-Clark 1D kernel)
        if file_path.startswith('bardo/') and file_path.endswith('.cpp') and 'vaca.cpp' not in file_path:
            has_citta_header = False
            for match in self._bardo_include_cpp.finditer(content):
                included_file = match.group(1)
                if 'bardo' in included_file or 'citta' in included_file or '/' not in included_file: 
                    # Tạm chấp nhận mốc Citta
                    has_citta_header = True
            
            if not has_citta_header:
                violations.append(Violation(
                    "INV-BARDO-002", "HOẠI TỬ", file_path, 0, 
                    "Kẻ Mất Gốc! File nằm trong Vành đai Bardo nhưng không thèm #include Citta Header. Mày kết nối đi đâu?"
                ))

        # [CHIỀU C] LUẬT QUY TỤ (OMNI-BARDO): Mọi ổ cắm vào F0 (FIFO) hay Network (Socket) đều PHẢI nằm trong bardo/
        if not file_path.startswith('bardo/') and not file_path.startswith('audit/'):
            pipe_match = re.search(r'(zen_in\.fifo|zen_out\.fifo|zen\.sock)', content)
            if pipe_match:
                violations.append(Violation(
                    "INV-BARDO-003", "HOẠI TỬ", file_path, 0, 
                    f"Kinh Tởm! Phát hiện Cầu Nối Lậu ({pipe_match.group(1)}) cắm ngoài Vành đai. Mọi Cổng nối vật lý phải dời về bardo/."
                ))

        # [CHIỀU D] ĐỘC QUYỀN BARDO (BARDO MONOPOLY): Không kẻ nào ngoài citta và bardo được phép gọi citta
        if not file_path.startswith('citta/') and not file_path.startswith('bardo/') and not file_path.startswith('audit/'):
            if file_path.endswith(('.cpp', '.h', '.hpp', '.c', '.js', '.py')):
                illegal_citta_access = re.search(r'#include\s*["<].*citta/.*[">]|require\([\'"].*citta/.*[\'"]\)', content)
                if illegal_citta_access:
                    violations.append(Violation(
                        "INV-BARDO-004", "HOẠI TỬ", file_path, 0,
                        "Phạm thượng! Ngoại đạo dám chọc thẳng vào Citta mà không quỳ qua cổng Bardo."
                    ))
        return violations

class OghaTryCatch(AuditGate):
    gate_id = "INV-MAYA-013"
    name = "Cấm try/catch trong Membrane"
    
    _pattern = re.compile(r'\btry\s*\{')
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not file_path.endswith('.js') or not file_path.startswith('maya/'):
            return []
            
        violations = []
        for i, line in enumerate(content_lines):
            if line.strip().startswith('//'): continue
            if self._pattern.search(line):
                violations.append(Violation(
                    self.gate_id, "HOẠI TỬ", file_path, i + 1,
                    "try/catch bị cấm. Thay bằng Guard-First pattern!"
                ))
        return violations

class VijnanaGate(AuditGate):
    gate_id = "INV-MAYA-015"
    name = "Vijnana Sutratma & Flesh Physics (Gộp Routing, Semantic, Hardcode)"
    
    _pat_routing = re.compile(r'else\s+if\s*\(.*\b(domainByte|opcode|domain|opCode)\b.*(?:===|!==)')
    _pat_hardcode = re.compile(r'(\bconst\s+[A-Z0-9_]+_THRESHOLD\s*=\s*-?\d+;|\/\s*127\b|\/\s*20\)|\b40\s*[;\)])')
    _pat_semantic = re.compile(r'(const\s+PLUTCHIK_BASE|const\s+NUANCE_MATRIX)')

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        is_vijnana = 'vijnana_sutratma.js' in file_path
        is_flesh = 'flesh_physics.js' in file_path
        
        if not (is_vijnana or is_flesh): return []
        
        v = []
        clean_content = re.sub(r'/\*.*?\*/', '', content, flags=re.DOTALL)
        clean_lines = clean_content.split('\n')

        for i, line in enumerate(clean_lines):
            clean_line = line.split('//')[0]
            if not clean_line.strip(): continue
            
            if is_vijnana and self._pat_routing.search(clean_line):
                v.append(Violation("INV-MAYA-015", "HOẠI TỬ", file_path, i + 1, "else if định tuyến — vi phạm A19. Dùng Map/Dispatch Table!"))
            
            if self._pat_hardcode.search(clean_line):
                v.append(Violation("INV-MAYA-016", "HOẠI TỬ", file_path, i + 1, "Phát hiện công thức sinh lý giả (Tội 13)! Di dời."))
                
            if is_vijnana and self._pat_semantic.search(clean_line):
                v.append(Violation("INV-MAYA-018", "HOẠI TỬ", file_path, i + 1, "Màng truy cập Data Ngôn ngữ. Tống khứ sang dictionary!"))
                
        return v

class OghaSingleWriter(AuditGate):
    gate_id = "INV-MAYA-012"
    name = "Single Writer .f0_experience.json"
    _pattern = re.compile(r"f0_experience")
    def check_file(self, file_path: str, content: str, lines: List[str]) -> List[Violation]:
        if not file_path.startswith('maya/') or file_path.endswith('membrane_experience.js'): return []
        clean = re.sub(r'//.*', '', content)
        if self._pattern.search(clean):
            return [Violation(self.gate_id, "HOẠI TỬ", file_path, 0, "Truy cập .f0_experience.json từ ngoài membrane_experience.js")]
        return []

class OghaApoptosis(AuditGate):
    gate_id = "INV-MAYA-020"
    name = "Hội Chứng Điếc Sinh Tử (Apoptosis)"
    _pattern_close = re.compile(r'on\(\'close\'')
    _pattern_ee = re.compile(r'(0xEE|238)')
    
    def check_file(self, file_path: str, content: str, lines: List[str]) -> List[Violation]:
        if 'ayatana_mula.js' not in file_path: return []
        clean = re.sub(r'//.*', '', content)
        if self._pattern_close.search(clean) and not self._pattern_ee.search(clean):
            return [Violation(self.gate_id, "HOẠI TỬ", file_path, 0, "Tiến trình F0 đóng nhưng không hề chặn bắt 238 (Lệnh Hoại Tử Fractal). Lớp Màng mù điếc trước cái chết của Citta!")]
        return []


class OghaStatePure(AuditGate):
    gate_id = "INV-MAYA-039"
    name = "Experience State-Only Pure"
    _pattern = re.compile(r'\bMath\.')
    def check_file(self, file_path: str, content: str, lines: List[str]) -> List[Violation]:
        if 'membrane_experience.js' not in file_path: return []
        v = []
        for i, line in enumerate(lines):
            if not line.strip().startswith('//') and self._pattern.search(line):
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, f"Chứa logic tính toán. Đẩy sang physiology.js!"))
        return v

class SSOTLocusFragmentation(AuditGate):
    gate_id = "INV-CORE-100"
    name = "Chống Phân Mảnh SSOT - Opcodes phải ở zen_dharma"
    priority = 30
    _pattern = re.compile(r'\bconstexpr\s+Locus\s+[A-Z_]+\s*=\s*0x')
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not file_path.startswith('citta/'): return []
        # Chỉ zen_dharma.hpp được quyền định nghĩa Locus Opcodes
        if 'zen_dharma.hpp' in file_path: return []
        
        v = []
        for i, line in enumerate(content_lines):
            if line.strip().startswith('//'): continue
            if self._pattern.search(line):
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Phân mảnh SSOT! Định nghĩa Opcode (constexpr Locus = 0x..) BẮT BUỘC phải đặt tại zen_dharma.hpp!"))
        return v


class SemanticPurity(AuditGate):
    gate_id = "INV-CORE-005"
    name = "Thanh Tẩy Ngữ Nghĩa Kiến Trúc"
    priority = 30
    _pattern = re.compile(r'\befferent\b', re.IGNORECASE)
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not file_path.startswith('citta/'): return []
        v = []
        for i, line in enumerate(content_lines):
            if self._pattern.search(line):
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Chữ 'efferent' là kỹ thuật trần trụi. Thay bằng 'shunyata'!"))
        return v


class AntiObfuscation(AuditGate):
    gate_id = "INV-CORE-007"
    name = "Cổ Ngữ Ma Thuật"
    priority = 30
    _pattern = re.compile(r'\bUNIFIED_RESPONSE_JALA\b')
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not file_path.startswith('citta/'): return []
        v = []
        for i, line in enumerate(content_lines):
            if self._pattern.search(line):
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Cố tình yểm bùa Magic Numbers Đa Chiều!"))
        return v

class OpcodeCollision(AuditGate):
    gate_id = "INV-CORE-038"
    name = "Lưỡi Cưa Xung Đột (Opcode)"
    priority = 30
    def check_global(self, file_index: dict[str, str]) -> List[Violation]:
        v = []
        config = file_index.get("citta/zen_dharma.hpp", "")
        if not config: return v
        domain_matches = re.finditer(r'inline\s+constexpr\s+Byte\s+DOMAIN_([A-Z_]+)\s*=\s*(0x[0-9a-fA-F]+);', config)
        allocated = {}
        for m in domain_matches:
            name, val_str = m.group(1), m.group(2)
            val = int(val_str, 16)
            if val in [0x00, 0xFF]: continue
            allocated.setdefault(val, []).append(name)
        for val, names in allocated.items():
            if len(names) > 1:
                v.append(Violation(self.gate_id, "HOẠI TỬ", "citta/zen_dharma.hpp", 0, f"Phân mảnh Opcode: {names} cùng trỏ về {hex(val)}"))
        return v


class FractalTraumaDistribution(AuditGate):
    gate_id = "INV-CORE-053"
    name = "Chống Zombie & Phân Bổ Sẹo (Fractal Trauma)"
    priority = 30
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path == "citta/samsara_yantra.cpp":
            if "mandala_grid" not in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0, "Kiến trúc chưa di trú sang mandala_grid."))
            # [A17-V2] Chấp nhận tên cũ MANDALA_FAN_OUT và tên thích nghi ZEN_GRID_WIDTH
            _has_fan = ("MANDALA_FAN_OUT" in content) or ("ZEN_GRID_WIDTH" in content)
            _has_divide = ("/" in content) or (">>" in content)
            if not _has_fan or not _has_divide:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0, "Trẻ em phải tự gánh sẹo vào Tế Bào Cha O(1)."))
            _has_namespaced = ("zen::config::MANDALA_FAN_OUT" in content) or ("zen::config::ZEN_GRID_WIDTH" in content)
            if not _has_namespaced and "mandala_grid" in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0, "Tuyệt đối không hardcode độ rộng cấu trúc Mạn Đà La."))
        return v


class SamsaraRightVentricle(AuditGate):
    gate_id = "INV-CORE-058"
    name = "Cấm Đóng Băng Tâm Thất Phải (9 Nhịp Samsara)"
    priority = 30
    _hardcode_void_12 = re.compile(r'DNA_VOID_SIZE\s*=\s*12\b')
    _hardcode_pillar_4_in_array = re.compile(r'invariant_pillars\s*\[\s*4\s*\]')
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if not file_path.startswith('citta/'): return v
        for i, line in enumerate(content_lines):
            if self._hardcode_void_12.search(line) and 'zen_dharma' in file_path:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "DNA_VOID_SIZE = 12 bị đóng băng! Phải tính động."))
            if self._hardcode_pillar_4_in_array.search(line):
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "invariant_pillars[4] bị khắc cứng! Phải dùng INVARIANT_PILLARS."))
        return v

class PillarFeedingGuard(AuditGate):
    gate_id = "INV-CORE-061"
    name = "Cho Ăn Đường Một Chiều (Pillar Feeding Guard)"
    priority = 30
    _pillar_write = re.compile(r'invariant_pillars\s*\[.*\]\s*=')
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not file_path.startswith('citta/') or 'samsara_yantra' in file_path: return []
        v = []
        for i, line in enumerate(content_lines):
            if '//' in line: line = line[:line.index('//')]
            if self._pillar_write.search(line):
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Vi phạm một chiều: Chỉ samsara được ghi vào pillars."))
        return v

class EightBitQuantization(AuditGate):
    gate_id = "INV-CORE-109"
    name = "Định Luật Nhất Niệm 8-bit (Cấm Tàng Trữ Enum Raw)"
    priority = 30
    _pattern = re.compile(r'^\s*enum\s+\w+\s+\w+\s*;', re.MULTILINE)
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not file_path.endswith(('.h', '.hpp', '.c', '.cpp')): return []
        v = []
        for i, line in enumerate(content_lines):
            if self._pattern.search(line):
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Lãng phí 4 Bytes RAM bằng rác Cổ thư Enum trong Struct! Hãy dùng uint8_t hoặc Byte!"))
        return v

class AxiomB(AuditGate):
    gate_id = "INV-CORE-108"
    name = "Axiom B: Đẳng Cấu Thời Gian (Zero Branching)"
    priority = 10
    
    _patterns = [
        re.compile(r'\bif\s*\('),
        re.compile(r'\belse\b'),
        re.compile(r'\?.*:')
    ]
    
    _exempt_files = {"raksha_dharma.h", "nadi_routing.h"}
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not (file_path.endswith('.hpp') or file_path.endswith('.cpp') or file_path.endswith('.c') or file_path.endswith('.h')):
            return []
        if not (file_path.startswith('citta/') or file_path.startswith('kaya/')):
            return []
        if any(ignored in file_path for ignored in self._exempt_files):
            return []
        if "CITTA CURSE SEAL" in content:
            return []
            
        clean_content = re.sub(r'/\*.*?\*/', '', content, flags=re.DOTALL)
        clean_lines = clean_content.split('\n')

        violations = []
        for i, line in enumerate(clean_lines):
            if "[BYPASS_BRANCH]" in line:
                continue
            clean_line = line.split('//')[0]
            if clean_line.strip().startswith('#'): continue
            
            for pat in self._patterns:
                if pat.search(clean_line):
                    violations.append(Violation(
                        self.gate_id, "HOẠI TỬ", file_path, i + 1,
                        "Nhất Niệm Vô Phân! Lõi Cấu trúc cấm tuyệt đối mọi sự rẽ nhánh (if/else/ternary). Hãy tĩnh hóa bằng Toán Học!"
                    ))
        return violations

class AlgebraMathPurity(AuditGate):
    gate_id = "INV-ALGEBRA-001"
    name = "Thanh Trừng Toán Học Thô Trong Yantra"
    priority = 25
    
    _patterns = [
        re.compile(r'right_valid\s*='),
        re.compile(r'right_idx\s*=\s*\(\('),
        re.compile(r'is_safe\s*='),
        re.compile(r'scream_idx\s*\+=\s*\(')
    ]
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if "samsara_yantra.cpp" not in file_path:
            return []
            
        violations = []
        for i, line in enumerate(content_lines):
            clean_line = line.split('//')[0]
            for pat in self._patterns:
                if pat.search(clean_line):
                    violations.append(Violation(
                        self.gate_id, "ẢO GIÁC", file_path, i + 1,
                        "Toán học thô bỉ! Không được phép tính toán trực tiếp giới hạn (bounds/clamping) trong Samsara Yantra. Phải trừu tượng hóa thành hàm toán học tại zen_algebra.hpp!"
                    ))
        return violations


class TickAxisFragmentationGate(AuditGate):
    """
    INV-H1-001: Phân Mảnh tick_axis_N (Trục Lực Căng Bị Xé Vụn)
    Axiom: A45 (Entropy Zero) — Cấm phân kỳ đa hướng.
    Nếu tick_axis_1..9 tái xuất hiện trong zen_tensor.hpp → MÁY CHÉM HẠ XUỐNG.
    """
    gate_id = "INV-H1-001"
    name = "TickAxisFragmentation Gate (Phân Mảnh Trục Lực Căng)"
    priority = 35

    _tick_pattern = re.compile(r'inline\s+void\s+tick_axis_([1-9])\s*\(')

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if 'zen_tensor.hpp' not in file_path:
            return []
        fragmented_axes = self._tick_pattern.findall(content)
        if not fragmented_axes:
            return []
        axes_list = ', '.join(f'tick_axis_{n}' for n in fragmented_axes)
        violations = []
        for i, line in enumerate(content_lines, 1):
            if self._tick_pattern.search(line):
                n = self._tick_pattern.search(line).group(1)
                violations.append(Violation(
                    self.gate_id, "HOẠI TỬ", file_path, i,
                    f"INV-H1-001: tick_axis_{n}() tái sinh — Phân mảnh A45 vi phạm! "
                    f"Phải nén vào tick_generic(idx, delta, mask). "
                    f"Tổng mảnh vỡ: {len(fragmented_axes)} hàm ({axes_list})."
                ))
        return violations


class VitalSapChokepoint(AuditGate):
    """
    INV-H2-001: Chokepoint Nhựa Sống (vital_sap Mutation Gate)
    Axiom: A45 (Entropy Zero) — Mọi đột biến vital_sap phải hội tụ về 1 điểm duy nhất.
    (1) zen_tensor.hpp PHẢI định nghĩa dna_delta_vital_sap().
    (2) apply_emotion_weight_delta KHÔNG được gọi dna_get_vital_sap() trực tiếp — phải qua chokepoint.
    """
    gate_id = "INV-H2-001"
    name = "VitalSap Chokepoint Gate (Nhựa Sống Bị Phân Tán)"
    priority = 35

    _chokepoint_def   = re.compile(r'dna_delta_vital_sap\s*\(')
    _bypass_pattern   = re.compile(r'apply_emotion_weight_delta')
    _raw_get_in_apply = re.compile(r'dna_get_vital_sap\s*\(\s*\)')

    def check_global(self, file_index: dict) -> List[Violation]:
        violations = []
        tensor = file_index.get("citta/zen_tensor.hpp", "")
        engine = file_index.get("citta/zen_engine.hpp", "")

        # [1] Kiểm tra Chokepoint tồn tại trong zen_tensor.hpp
        if not self._chokepoint_def.search(tensor):
            violations.append(Violation(
                self.gate_id, "HOẠI TỬ", "citta/zen_tensor.hpp", 0,
                "INV-H2-001: dna_delta_vital_sap() chưa tồn tại! "
                "Chokepoint Nhựa Sống phải được định nghĩa trong zen_tensor.hpp::genome. "
                "Đối xứng bắt buộc với tick_generic() cho tensor_axes."
            ))

        # [2] Kiểm tra apply_emotion_weight_delta không còn bypass chokepoint
        engine_lines = engine.splitlines()
        in_apply_fn = False
        for i, line in enumerate(engine_lines, 1):
            if self._bypass_pattern.search(line) and '{' in line:
                in_apply_fn = True
            if in_apply_fn and self._raw_get_in_apply.search(line):
                violations.append(Violation(
                    self.gate_id, "HOẠI TỬ", "citta/zen_engine.hpp", i,
                    "INV-H2-001: apply_emotion_weight_delta() đang bypass Chokepoint — "
                    "gọi dna_get_vital_sap() thủ công thay vì dùng genome::dna_delta_vital_sap(). "
                    "Phải thu gọn thành 1 dòng gọi chokepoint."
                ))
                in_apply_fn = False
            if in_apply_fn and '}' in line and 'inline' not in line:
                in_apply_fn = False

        return violations


class MaskVitalSapChokepoint(AuditGate):
    """
    INV-H3-001: Tước Vũ Khí dna_set_vital_sap (Masked Reset Gate)
    Axiom: A45 (Entropy Zero) — dna_set_vital_sap() là vũ khí nội bộ của genome.
    (1) zen_tensor.hpp PHẢI định nghĩa dna_mask_vital_sap(int keep_mask).
    (2) Chỉ zen_tensor.hpp được phép gọi dna_set_vital_sap() trực tiếp.
         Mọi nơi khác PHẢI dùng dna_delta_vital_sap() hoặc dna_mask_vital_sap().
    """
    gate_id = "INV-H3-001"
    name = "MaskVitalSap Chokepoint Gate (Tước Vũ Khí dna_set_vital_sap)"
    priority = 35

    _mask_def     = re.compile(r'dna_mask_vital_sap\s*\(')
    _raw_set      = re.compile(r'genome::dna_set_vital_sap\s*\(')

    def check_global(self, file_index: dict) -> List[Violation]:
        violations = []
        tensor = file_index.get("citta/zen_tensor.hpp", "")

        # [1] dna_mask_vital_sap phải tồn tại trong zen_tensor.hpp
        if not self._mask_def.search(tensor):
            violations.append(Violation(
                self.gate_id, "HOẠI TỬ", "citta/zen_tensor.hpp", 0,
                "INV-H3-001: dna_mask_vital_sap(keep_mask) chưa tồn tại! "
                "Chokepoint Zero-Reset phải được định nghĩa trong zen_tensor.hpp::genome."
            ))

        # [2] Không file nào ngoài zen_tensor.hpp được gọi dna_set_vital_sap trực tiếp
        for path, content in file_index.items():
            if 'zen_tensor.hpp' in path:
                continue
            if not path.startswith('citta/'):
                continue
            for i, line in enumerate(content.splitlines(), 1):
                if line.strip().startswith('//'):
                    continue
                if self._raw_set.search(line):
                    violations.append(Violation(
                        self.gate_id, "HOẠI TỬ", path, i,
                        "INV-H3-001: Gọi dna_set_vital_sap() trực tiếp — Vũ khí bị cấm! "
                        "Dùng genome::dna_mask_vital_sap(!condition) cho zero-reset branchless."
                    ))

        return violations


class TensionVoidChokepoint(AuditGate):
    """
    INV-H4-001: Chokepoint Lực Căng Apoptosis (VOID_OFFSET_TENSION)
    Axiom: A45 (Entropy Zero) — shunyata_void[TENSION] phải hội tụ về 1 điểm mutation.
    (1) zen_tensor.hpp PHẢI định nghĩa dna_punish_tension(int delta) và dna_mask_tension(int keep).
    (2) zen_engine.hpp KHÔNG được += hoặc *= trực tiếp vào shunyata_void[VOID_OFFSET_TENSION].
    """
    gate_id = "INV-H4-001"
    name = "TensionVoid Chokepoint Gate (Lực Căng Apoptosis Bị Phân Tán)"
    priority = 35

    _punish_def  = re.compile(r'dna_punish_tension\s*\(')
    _mask_def    = re.compile(r'dna_mask_tension\s*\(')
    _direct_write = re.compile(r'shunyata_void\[.*?OFFSET_TENSION.*?\]\s*(\+=|-=|\*=|=\s*[^=])')

    def check_global(self, file_index: dict) -> List[Violation]:
        violations = []
        tensor = file_index.get("citta/zen_tensor.hpp", "")

        # [1] Chokepoints phải tồn tại trong zen_tensor.hpp
        if not self._punish_def.search(tensor):
            violations.append(Violation(
                self.gate_id, "HOẠI TỬ", "citta/zen_tensor.hpp", 0,
                "INV-H4-001: dna_punish_tension() chưa tồn tại! "
                "Chokepoint phạt Apoptosis phải được định nghĩa trong zen_tensor.hpp::genome."
            ))
        if not self._mask_def.search(tensor):
            violations.append(Violation(
                self.gate_id, "HOẠI TỬ", "citta/zen_tensor.hpp", 0,
                "INV-H4-001: dna_mask_tension() chưa tồn tại! "
                "Chokepoint reset Apoptosis phải được định nghĩa trong zen_tensor.hpp::genome."
            ))

        # [2] Không file nào ngoài zen_tensor.hpp được viết thẳng vào TENSION
        for path, content in file_index.items():
            if 'zen_tensor.hpp' in path:
                continue
            if not path.startswith('citta/'):
                continue
            for i, line in enumerate(content.splitlines(), 1):
                if line.strip().startswith('//'):
                    continue
                if self._direct_write.search(line):
                    violations.append(Violation(
                        self.gate_id, "HOẠI TỬ", path, i,
                        "INV-H4-001: Viết thẳng vào shunyata_void[TENSION] — Vũ khí bị cấm! "
                        "Dùng genome::dna_punish_tension(delta) hoặc genome::dna_mask_tension(keep)."
                    ))

        return violations
