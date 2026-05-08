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
        
        for file_path, content in file_index.items():
            dir_path = "/".join(file_path.split('/')[:-1])
            for match in self._include_pattern.finditer(content):
                inc_path = match.group(1)
                if inc_path.startswith("citta/"):
                    referenced_full_paths.add(inc_path)
                else:
                    referenced_full_paths.add("citta/" + inc_path)
                    if dir_path:
                        referenced_full_paths.add(dir_path + "/" + inc_path)
                
        roots = ["citta/citta_vithi.cpp"]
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

class BardoSymmetryDual(AuditGate):
    gate_id = "INV-BARDO-001"
    name = "Audit Kép Dải Phân Cách Đối Xứng (Symmetric Tension)"
    
    _citta_include_pattern = re.compile(r'^\s*#include\s*["<](.*(?:bardo/|_ai_sandbox/).*)[">]', re.MULTILINE)
    _bardo_include_cpp = re.compile(r'^\s*#include\s*"(.*)\.h"', re.MULTILINE)

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        violations = []
        
        if file_path.startswith('citta/') and file_path.endswith(('.cpp', '.hpp', '.h')):
            for i, line in enumerate(content_lines):
                if line.strip().startswith('//'): continue
                if self._citta_include_pattern.search(line):
                    violations.append(Violation(
                        self.gate_id, "HOẠI TỬ", file_path, i+1, 
                        "Cấm lây nhiễm chéo! Lõi Citta không được chạm mắt đến bardo/ hay _ai_sandbox/."
                    ))
                    
        if file_path.startswith('bardo/') and file_path.endswith('.cpp') and 'vaca.cpp' not in file_path:
            has_citta_header = False
            for match in self._bardo_include_cpp.finditer(content):
                included_file = match.group(1)
                if 'bardo' in included_file or 'citta' in included_file or '/' not in included_file: 
                    has_citta_header = True
            
            if not has_citta_header:
                violations.append(Violation(
                    "INV-BARDO-002", "HOẠI TỬ", file_path, 0, 
                    "Kẻ Mất Gốc! File nằm trong Vành đai Bardo nhưng không thèm #include Citta Header. Mày kết nối đi đâu?"
                ))

        if not file_path.startswith('bardo/') and not file_path.startswith('audit/'):
            pipe_match = re.search(r'(zen_in\.fifo|zen_out\.fifo|zen\.sock)', content)
            if pipe_match:
                violations.append(Violation(
                    "INV-BARDO-003", "HOẠI TỬ", file_path, 0, 
                    f"Kinh Tởm! Phát hiện Cầu Nối Lậu ({pipe_match.group(1)}) cắm ngoài Vành đai. Mọi Cổng nối vật lý phải dời về bardo/."
                ))

        if not file_path.startswith('citta/') and not file_path.startswith('bardo/') and not file_path.startswith('audit/'):
            if file_path.endswith(('.cpp', '.h', '.hpp', '.c', '.js', '.py')):
                illegal_citta_access = re.search(r'#include\s*["<].*citta/.*[">]|require\([\'"].*citta/.*[\'"]\)', content)
                if illegal_citta_access:
                    violations.append(Violation(
                        "INV-BARDO-004", "HOẠI TỬ", file_path, 0,
                        "Phạm thượng! Ngoại đạo dám chọc thẳng vào Citta mà không quỳ qua cổng Bardo."
                    ))
        return violations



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
        if file_path == "citta/samsara_birth.hpp":
            if "mandala_grid" not in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0, "Kiến trúc chưa di trú sang mandala_grid."))
            _has_fan = ("MANDALA_FAN_OUT" in content) or ("ZEN_GRID_WIDTH" in content) or ("active_fan_out" in content)
            _has_divide = ("/" in content) or (">>" in content)
            if not _has_fan or not _has_divide:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0, "Trẻ em phải tự gánh sẹo vào Tế Bào Cha O(1)."))
            _has_namespaced = ("zen::genome::active_fan_out" in content)
            if not _has_namespaced and "mandala_grid" in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0, "Tuyệt đối không hardcode độ rộng cấu trúc Mạn Đà La. Phải dùng zen::genome::active_fan_out."))
        return v

class AxiomB(AuditGate):
    gate_id = "INV-CORE-108"
    name = "Axiom 33: Nhất Niệm Vô Phân (Zero Branching)"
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
            bypass = False
            for j in range(i, min(i + 3, len(clean_lines))):
                if "[BYPASS_LIFE_DEATH]" in clean_lines[j] or "[BYPASS_OS_BOUNDARY]" in clean_lines[j]:
                    bypass = True
                    break
            if bypass:
                continue
            
            clean_line = line.split('//')[0]
            if clean_line.strip().startswith('#'): continue
            
            for pat in self._patterns:
                if pat.search(clean_line):
                    violations.append(Violation(
                        self.gate_id, "HOẠI TỬ", file_path, i + 1,
                        "Nhất Niệm Vô Phân! Cấm rẽ nhánh (if/else/ternary). Kỹ thuật Boundary IO (Dummy Pointer) ĐÃ CÓ SẴN để xử lý I/O không nhánh. Chỉ chấp nhận ngoại lệ hệ điều hành [BYPASS_OS_BOUNDARY] và sinh tử [BYPASS_LIFE_DEATH]!"
                    ))
        return violations

class DyadicClosureGate(AuditGate):
    gate_id = "INV-CORE-124"
    name = "Lưỡi Dao Đóng Dyadic (EVO-59)"
    priority = 20
    
    _valid_shifts = {0, 1, 2, 3, 4, 5, 6, 7}
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path == "citta/rupa_mandala.hpp":
            in_physiology = False
            for i, line in enumerate(content_lines):
                stripped = line.strip()
                if "namespace physiology {" in stripped:
                    in_physiology = True
                elif in_physiology and stripped.startswith("}"):
                    in_physiology = False
                
                if not in_physiology: continue
                if stripped.startswith('//'): continue
                
                if '_SHIFT' in stripped or '_WEIGHT' in stripped:
                    match = re.search(r'=\s*(\d+)\s*;', stripped)
                    if match:
                        val = int(match.group(1))
                        if val not in self._valid_shifts:
                            v.append(Violation(self.gate_id, "TỬ HÌNH", file_path, i+1, 
                                f"Phá vỡ Dyadic Constraint: giá trị {val} không thuộc {{0..7}}."))
        return v

class AntiNonLinearGate(AuditGate):
    gate_id = "INV-CORE-123"
    name = "Lưỡi Dao Tuyến Tính (Anti-NonLinear)"
    priority = 20
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path.startswith("citta/") and (file_path.endswith('.hpp') or file_path.endswith('.cpp')):
            if "samsara_birth.hpp" in file_path: return v # Cổng sinh sản EVO-58
            for i, line in enumerate(content_lines):
                stripped = line.strip()
                if stripped.startswith('//'): continue
                match = re.search(r'\b([a-z_]\w*)\s*\*\s*([a-z_]\w*)\b', stripped)
                if match:
                    v1, v2 = match.groups()
                    types = {"int", "void", "char", "unsigned", "long", "short", "float", "double", "int8_t", "uint8_t", "int16_t", "uint16_t", "int32_t", "uint32_t", "int64_t", "uint64_t", "size_t", "auto", "pollfd", "citta_vithi_t", "constexpr", "sizeof"}
                    if v1 in types or v2 in types or v1.startswith("zen::") or v1 == "zen" or v2 == "zen": continue
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, 
                        f"Nghi vấn vòng lặp phi tuyến: {v1} * {v2}. Cấm nhân 2 biến trạng thái."))
        return v

class NoRecoveryGate(AuditGate):
    gate_id = "INV-CORE-127"
    name = "Lưỡi Dao Tự Sát (No Exception Recovery)"
    priority = 20
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path.startswith("citta/") and file_path.endswith((".hpp", ".cpp", ".c", ".h")):
            for i, line in enumerate(content_lines):
                stripped = line.strip()
                if stripped.startswith('//'): continue
                if re.search(r'\b(try|catch|throw)\b', stripped):
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, 
                        "Cấm xử lý ngoại lệ (try/catch/throw). Lỗi nghiêm trọng = Apoptosis. Cấm tự sửa!"))
        return v

class PatternSweeperGate(AuditGate):
    gate_id = "INV-META-PATTERN"
    name = "Bộ Lọc Cổ Ngữ Hàng Loạt (Gộp 10+ Gate)"
    priority = 30
    
    RULES = [
        ("INV-CORE-098", "Cấm Magic Number", lambda p: p.startswith('citta/') and p.endswith(('.hpp', '.h', '.cpp')), 
         re.compile(r'\bstatic_assert\b.*\s*(?:==|!=|>|<|>=|<=)\s*(0x[1-9a-fA-F][0-9a-fA-F]*|[1-9]\d*)'), 
         "Lén lút dùng Magic Number trong static_assert. (Lưu ý: số 0 được phép).", lambda l: '.size()' in l),
         
        ("INV-BARDO-013", "Cấm try/catch ngầm đè", lambda p: p.endswith('.py') and p.startswith('bardo/'), 
         re.compile(r'\btry\s*:'), "try/catch bị cấm. Thay bằng Guard-First! (Kiểm tra điều kiện trước, để lỗi bung hộc máu tự nhiên).", None),
         
        ("INV-BARDO-041", "Cấm Tư Duy Hướng Đối Tượng (No OOP)", lambda p: p.endswith('.py') and p.startswith('bardo/'), 
         re.compile(r'\bclass\s+\w+'), "Cấm dùng Class/OOP. Kiến trúc Nhục Thể Bardo phải được San Phẳng (Flat/Procedural) hoàn toàn!", None),
         
        ("INV-CORE-100", "Chống Phân Mảnh SSOT", lambda p: p.startswith('citta/') and 'zen_dharma.hpp' not in p, 
         re.compile(r'\bconstexpr\s+Locus\s+[A-Z_]+\s*=\s*0x'), "Định nghĩa Opcode BẮT BUỘC phải đặt tại zen_dharma.hpp!", None),
         
        ("INV-CORE-005", "Thanh Tẩy Ngữ Nghĩa", lambda p: p.startswith('citta/'), 
         re.compile(r'\befferent\b', re.IGNORECASE), "Chữ 'efferent' thay bằng 'shunyata'!", None),
         
        ("INV-CORE-007", "Cổ Ngữ Ma Thuật", lambda p: p.startswith('citta/'), 
         re.compile(r'\bUNIFIED_RESPONSE_JALA\b'), "Cố tình yểm bùa Magic Numbers Đa Chiều!", None),
         
        ("INV-CORE-109", "Nhất Niệm 8-bit", lambda p: p.endswith(('.h', '.hpp', '.c', '.cpp')), 
         re.compile(r'^\s*enum\s+\w+\s+\w+\s*;', re.MULTILINE), "Lãng phí 4 Bytes bằng Enum! [INV-110] Bắt buộc dùng lớp khiên karma_compact_type_t để bọc uint8_t, cấm phá vỡ hàm logic.", None),
         
        ("INV-CORE-058", "Cấm Đóng Băng Tâm Thất", lambda p: p.startswith('citta/'),
         re.compile(r'(DNA_VOID_SIZE\s*=\s*12\b|invariant_pillars\s*\[\s*4\s*\])'), "Giá trị bị đóng băng! Phải tính động.", None),
         
        ("INV-CORE-061", "Cho Ăn Đường Một Chiều", lambda p: p.startswith('citta/') and 'citta_vithi' not in p and 'samsara_' not in p,
         re.compile(r'invariant_pillars\s*\[.*\]\s*='), "Chỉ samsara được ghi vào pillars.", None),
         
        ("INV-ALGEBRA-001", "Thanh Trừng Toán Học", lambda p: "citta_vithi.cpp" in p or "samsara_io.hpp" in p,
         re.compile(r'(right_valid\s*=|right_idx\s*=\s*\(\(|is_safe\s*=|scream_idx\s*\+=\s*\()'), "Toán học thô bỉ trong Samsara!", None),
         
        ("INV-MAYA-020", "Hội Chứng Điếc Sinh Tử", lambda p: 'ayatana_mula.js' in p,
         re.compile(r'on\(\'close\''), "Tiến trình F0 đóng nhưng không hề chặn bắt 238 (Lệnh Hoại Tử).", None),
    ]
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        for rule in self.RULES:
            gid, name, path_check, pat, err, exempt_check = rule
            if not path_check(file_path): continue
            
            for i, line in enumerate(content_lines):
                if line.strip().startswith('//'): continue
                if exempt_check and exempt_check(line): continue
                if pat.search(line):
                    if gid == "INV-MAYA-020" and re.search(r'(0xEE|238)', content): continue
                    v.append(Violation(gid, "HOẠI TỬ", file_path, i+1, err))
        return v

class TensorChokepointGate(AuditGate):
    gate_id = "INV-TENSOR-CHOKE"
    name = "Bảo Vệ Chokepoint Lực Căng & Nhựa Sống (Gộp H1-H4)"
    priority = 35
    
    def check_global(self, file_index: dict) -> List[Violation]:
        v = []
        tensor = file_index.get("citta/karma_sankhara.hpp", "")
        
        reqs = [
            ("INV-H2-001", r'dna_delta_vital_sap\s*\('),
            ("INV-H3-001", r'dna_mask_vital_sap\s*\('),
            ("INV-H4-001", r'dna_punish_tension\s*\('),
            ("INV-H4-001", r'dna_mask_tension\s*\('),
        ]
        for gid, pat in reqs:
            if not re.search(pat, tensor):
                v.append(Violation(gid, "HOẠI TỬ", "citta/karma_sankhara.hpp", 0, f"Hàm Chokepoint {pat} chưa được định nghĩa!"))
                
        for path, content in file_index.items():
            if not path.startswith('citta/') or 'karma_sankhara.hpp' in path: continue
            
            for i, line in enumerate(content.splitlines(), 1):
                if line.strip().startswith('//'): continue
                if "genome::dna_set_vital_sap(" in line:
                    v.append(Violation("INV-H3-001", "HOẠI TỬ", path, i, "Vũ khí bị cấm! Bypass Chokepoint Nhựa Sống."))
                if re.search(r'shunyata_void\[.*?OFFSET_TENSION.*?\]\s*(\+=|-=|\*=|=\s*[^=])', line):
                    # [AIP7] Mọi ghi TENSION phải qua dna_punish_tension() (Ψ_intra)
                    # hoặc intercellular::shockwave_tension() (Ψ_inter trong karma_intercellular.hpp)
                    v.append(Violation("INV-H4-001", "HOẠI TỬ", path, i, "Viết thẳng vào TENSION. Dùng shockwave_tension() hoặc dna_punish_tension()."))
                    
        engine = file_index.get("citta/chetana_dvara.hpp", "")
        if engine:
            in_apply = False
            for i, line in enumerate(engine.splitlines(), 1):
                if 'apply_emotion_weight_delta' in line and '{' in line: in_apply = True
                if in_apply and 'dna_get_vital_sap' in line:
                    v.append(Violation("INV-H2-001", "HOẠI TỬ", "citta/chetana_dvara.hpp", i, "Bypass Chokepoint — gọi dna_get_vital_sap() thủ công."))
                if in_apply and '}' in line and 'inline' not in line: in_apply = False
                    
        frag = re.findall(r'inline\s+void\s+tick_axis_([1-9])\s*\(', tensor)
        if frag:
            v.append(Violation("INV-H1-001", "HOẠI TỬ", "citta/karma_sankhara.hpp", 0, "Phân mảnh tick_axis() vi phạm A45!"))
            
        return v

class IntercellularChokepointGate(AuditGate):
    gate_id = "INV-INTER-004"
    name = "Axiom 37: Chokepoint Liên Bào (Intercellular Algebra)"
    priority = 36
    
    def check_global(self, file_index: dict) -> List[Violation]:
        v = []
        for path, content in file_index.items():
            if not path.startswith('citta/') or 'karma_intercellular.hpp' in path: continue
            
            for i, line in enumerate(content.splitlines(), 1):
                if line.strip().startswith('//'): continue
                
                if re.search(r'mandala_grid\[.*?\]\.indriya_drawers\[.*?\]\s*=', line):
                    v.append(Violation(self.gate_id, "HOẠI TỬ", path, i, "Viết thẳng vào indriya_drawers. Dùng intercellular::feedback_indriya_drawer()."))
                
                if re.search(r'mandala_grid\[.*?\]\.invariant_pillars\[.*?\]\s*=', line):
                    v.append(Violation(self.gate_id, "HOẠI TỬ", path, i, "Viết thẳng vào invariant_pillars. Dùng intercellular::feedback_invariant_pillar()."))
                    
        return v

class ArupoghaMayaGate(AuditGate):
    """
    Trạm kiểm toán Kiến trúc Maya (Arupogha - Bộc lưu Vô Sắc).
    Cấm sự phân rã OOP, Factory, DTO, Service Layer ở lớp Màng.
    Maya phải bị ép phẳng xuống tối đa 4 file JS.
    Được sáp nhập vào Ditthogha (Tà Kiến về Cấu trúc).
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

    def check_global(self, file_index: dict) -> List[Violation]:
        violations = []
        for file_path in file_index.keys():
            if file_path.startswith("maya/") and file_path.endswith(".js"):
                self.maya_file_count += 1
                
        # Giới hạn số lượng file của Maya (Chỉ cho phép 4 trụ)
        if self.maya_file_count > 4:
            violations.append(Violation(
                gate_id="INV-MAYA-041",
                reflection="HOẠI TỬ",
                file_path="maya/",
                line_num=0,
                indictment=f"Màng Maya quá cồng kềnh ({self.maya_file_count} files). Bắt buộc phải san phẳng (Flatten) xuống tối đa 4 file để diệt trừ OOP Bloat."
            ))
        return violations

    def check_file(self, file_path: str, content: str, lines: List[str]) -> List[Violation]:
        violations = []
        if file_path.startswith("maya/") and file_path.endswith(".js"):
            for i, line in enumerate(lines, 1):
                # Phát hiện Dependency Injection Factory
                if "module.exports = function" in line:
                    violations.append(Violation(
                        gate_id="INV-MAYA-042",
                        reflection="HOẠI TỬ",
                        file_path=file_path,
                        line_num=i,
                        indictment="Phát hiện Dependency Injection Factory (module.exports = function). Màng Maya bị cấm dùng DI. Ojas phải chảy thẳng vào Socket."
                    ))
                # Phát hiện Dictionary Ngữ nghĩa (Zero-Semantic)
                if "SemanticDictionary" in line or "artha_kosha" in file_path.lower():
                    violations.append(Violation(
                        gate_id="INV-MAYA-043",
                        reflection="HOẠI TỬ",
                        file_path=file_path,
                        line_num=i,
                        indictment="Phát hiện Từ điển Ngữ Nghĩa (Semantic Dictionary). Citta mù chữ (Zero-Semantic). Mọi văn bản phải qua Máy Băm Entropy."
                    ))

        if file_path.startswith("maya/") and file_path.endswith((".js", ".py")):
            for i, line in enumerate(lines, 1):
                if line.strip().startswith('#') or line.strip().startswith('//'): continue
                
                # INV-MAYA-044: Holographic Maya (Anti-Semantic Projection)
                if re.search(r'\b(is_pacemaker|mass|citta_active_cells)\b', line) and ('if ' in line or '==' in line or '>=' in line):
                    violations.append(Violation(
                        gate_id="INV-MAYA-044",
                        reflection="HOẠI TỬ",
                        file_path=file_path,
                        line_num=i,
                        indictment="Holographic Maya: CẤM Maya dùng biến cấu trúc (is_pacemaker, mass) để đưa ra quyết định hiển thị! Maya là ảo giác mù lòa, mọi màu sắc/hình dạng do C++ ấn định lên Membrane."
                    ))
                if re.search(r'cv2\.circle\s*\(', line):
                    violations.append(Violation(
                        gate_id="INV-MAYA-044",
                        reflection="HOẠI TỬ",
                        file_path=file_path,
                        line_num=i,
                        indictment="Holographic Maya: CẤM Maya tự định hình thực thể bằng cv2.circle! C++ phải tự in chấm ảnh lên Membrane, Maya chỉ ốp màng đó lên màn hình."
                    ))
        return violations

class FrictionFieldAuditGate(AuditGate):
    gate_id = "INV-EARTH-030"
    name = "Kiểm Toán Lộ Trình Trường Ma Sát 2D"
    priority = 35
    
    def check_global(self, file_index: dict) -> List[Violation]:
        v = []
        nadi = file_index.get("dharma/cakkhu_nadi.c", "")
        if "citta_extract_pheromone_map_native" not in nadi:
            v.append(Violation(self.gate_id, "HOẠI TỬ", "dharma/cakkhu_nadi.c", 0, "Chưa thiết kế Lưỡi dao trích xuất Trường Ma Sát Native Resolution!"))
            
        bardo = file_index.get("dharma/cakkhu_bardo.c", "")
        if "citta_loka.bin" not in bardo:
            v.append(Violation(self.gate_id, "HOẠI TỬ", "dharma/cakkhu_bardo.c", 0, "Cửa Ngõ chưa mở mảng Loka (citta_loka.bin) qua mmap!"))
            
        gateway = file_index.get("maya/bardo_daemon.py", "")
        if 'citta_loka.bin' not in gateway:
            v.append(Violation(self.gate_id, "HOẠI TỬ", "maya/bardo_daemon.py", 0, "Mạch Máu UDS chưa hứng được bản đồ từ citta_loka.bin!"))
            
        return v

class BirthGateFedAudit(AuditGate):
    gate_id = "INV-CORE-115"
    name = "Birth Gate S6 dùng Reserve thay CAKSU"
    priority = 35
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path == "citta/citta_vithi.cpp":
            for i, line in enumerate(content_lines):
                if line.strip().startswith('//'): continue
                if "int q_fed = (q_d0 > 0);" in line or re.search(r'q_fed\s*=\s*\(?q_d0\s*>\s*0\)?', line):
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Cổng Sinh S6 phải kiểm tra reserve > 0, KHÔNG dùng q_d0 (CAKSU_DRAWER_ID) do drawers[0] dao động nhanh!"))
        return v

class SSOTRegistryAuditGate(AuditGate):
    gate_id = "INV-SSOT-001"
    name = "Chokepoint Ma Trận SSOT (No Hardcoded Magic Numbers)"
    priority = 30
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path == "citta/alaya_vijnana.hpp":
            clean_content = re.sub(r'//.*', '', content)
            clean_lines = clean_content.splitlines()
            for i, line in enumerate(clean_lines):
                stripped = line.strip()
                if not stripped: continue
                
                if stripped.startswith('#define') and re.search(r'\d+', stripped):
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, 
                        "Phá vỡ SSOT! Cấm dùng #define số cứng. Bắt buộc khai báo vào samsara_matrix.json."))
                
                if 'constexpr' in line and '=' in line:
                    rhs = line.split('=', 1)[1].strip()
                    if re.search(r'\d', rhs) and 'zen::matrix::' not in rhs:
                        v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, 
                            f"Phá vỡ SSOT! Magic Number '{rhs}'. Bắt buộc phải dệt từ samsara_matrix.json."))
                            
        if file_path == "maya/bardo_daemon.py":
            for i, line in enumerate(content_lines):
                stripped = line.strip()
                if stripped.startswith('#'): continue
                if "416" in line or "173056" in line or "800" in line or "600" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, 
                        "Phá vỡ SSOT! Hardcode con số không gian tĩnh. Bắt buộc phải đọc từ MATRIX['BARDO']. Cấm hardcode 416, 800, 600, 173056."))
                if "struct.unpack" in line and ("6" in line or "'<HHh'" in line):
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, 
                        "Phá vỡ SSOT! Hardcode kích thước struct CakkhuState (6 bytes)! Bắt buộc phải đọc struct size và offset từ MATRIX."))
                if "255.0" in line or "(31, 31)" in line or "raw_gray >> 2" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, 
                        "Phá vỡ SSOT! Hardcode các chỉ số Pheromone (255.0, 31, >> 2). Bắt buộc phải đọc từ MATRIX['BARDO']."))
        
        if file_path == "dharma/cakkhu_stub.c":
            for i, line in enumerate(content_lines):
                stripped = line.strip()
                if stripped.startswith('//'): continue
                if "#define CAKKHU_MAP_WIDTH" in line or "#define CAKKHU_MAP_HEIGHT" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, 
                        "Phá vỡ SSOT! Tự hardcode CAKKHU_MAP_WIDTH/HEIGHT. Bắt buộc phải #include \"../../bardo/ssot_constants.h\" và dùng CAKKHU_W/CAKKHU_H."))
                if "#define DEATH_APOPTOSIS_MAX" in line or "#define CROWDING_PENALTY_ALPHA" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, 
                        "Phá vỡ SSOT! Tự hardcode macro đã có trong SSOT. Bắt buộc phải #include \"../../bardo/ssot_constants.h\"."))
                    
        return v

class IndriyaSpacialPurityGate(AuditGate):
    """INV-ALAYA-001: Lục Căn (Indriya) cấm chứa tọa độ vật lý. Tọa độ phải nằm ở Bào tương (Alaya)."""
    gate_id = "INV-ALAYA-001"
    name = "Tịnh Hóa Lục Căn Không Không Gian"
    priority = 45
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if (file_path.startswith("dharma/") and not file_path.startswith("dharma/alaya_") and not file_path.startswith("dharma/pratitya_")) and file_path.endswith((".c", ".h")):
            for i, line in enumerate(content_lines):
                # Phát hiện khai báo trạng thái x, y, mass bên trong Lục Căn
                if re.search(r'\b(short|int|unsigned\s+short|unsigned\s+char|float|double)\s+(x|y|mass|is_pacemaker|last_step)\s*;', line) and not line.strip().startswith("//"):
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "Lục Căn (Indriya) cấm chứa biến trạng thái không gian (x, y, mass, is_pacemaker). "
                        "Mắt chỉ để nhìn. Thể xác và không gian phải dời về Bào tương (kaya/alaya/)."))
        return v

class DeathPacemakerAuditGate(AuditGate):
    """INV-EARTH-032: Khử Trược Vương Miện khi Tử/Đầu Thai."""
    gate_id = "INV-EARTH-032"
    name = "Khử Trược Vương Miện Khi Tử"
    priority = 36

    def check_file(self, file_path, content, content_lines):
        v = []
        if file_path != "khandha/alaya/cytoplasm_dich_bao.c":
            return v

        # Kiểm tra 3 hàm phải reset is_pacemaker
        targets = [
            ("alaya_unregister", "Tế bào chết KHÔNG bị tước vương miện"),
            ("alaya_spawn_child", "Tế bào đầu thai KHÔNG bị tẩy vương miện"),
            ("alaya_init", "Init KHÔNG gán is_pacemaker=0, SHM persist giữ rác"),
        ]
        for func_name, msg in targets:
            in_func = False
            found_func = False
            has_reset = False
            brace_depth = 0
            for i, line in enumerate(content_lines):
                if func_name in line and "noop" not in line and "{" in line:
                    in_func = True
                    found_func = True
                    brace_depth = 1
                    continue
                if in_func:
                    brace_depth += line.count("{") - line.count("}")
                    if "is_pacemaker" in line and ("= 0" in line or "(long)0" in line):
                        has_reset = True
                    if brace_depth <= 0:
                        break
            if found_func and not has_reset:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                    f"THIẾU CHOKE POINT: {func_name}() — {msg}!"))
        return v

class IndriyaOjasPurityGate(AuditGate):
    """INV-INDRIYA-001: Sobel là nguồn Ojas DUY NHẤT. CẤM face_hill và raw_gray tạo Ojas trực tiếp."""
    gate_id = "INV-INDRIYA-001"
    name = "Tịnh Khiết Ojas — Sobel Primary (F1, F2, F8)"
    priority = 40
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        
        # === GATE F2 + F8: Kiểm tra cakkhu_nadi.c ===
        if file_path == "dharma/cakkhu_nadi.c":
            for i, line in enumerate(content_lines):
                stripped = line.strip()
                if stripped.startswith('//'): continue
                # F8: Phát hiện cộng gộp bừa bãi: mag + face_hill + pheromone_b
                if "mag + face_hill" in line or "face_hill + pheromone" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "[F8] Vi phạm A45! Cộng gộp 3 tín hiệu bằng phép +. "
                        "Sobel (mag) bị chìm nghỉm bởi face_hill (255). "
                        "Công thức đúng: ojas = mag × (1 + yolo_boost) + pheromone."))
                # F2: Phát hiện face_hill cộng trực tiếp vào out_map/current
                if "face_hill" in line and ("out_map" in line or "current" in line) and "+" in line:
                    if "face_hill > 0" not in line and "face_hill ==" not in line:
                        v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                            "[F2] Vi phạm A45+A40! face_hill (MediaPipe) đang tạo Ojas trực tiếp. "
                            "MediaPipe là Thầy Giáo, KHÔNG phải Nguồn Thức Ăn!"))
        
        # === GATE F1: Kiểm tra camera_gateway.py ===
        if file_path == "maya/bardo_daemon.py":
            for i, line in enumerate(content_lines):
                stripped = line.strip()
                if stripped.startswith('#'): continue
                # F1: Phát hiện raw_gray cộng thẳng vào b_channel mà không qua masked_gray
                if "raw_gray >>" in line and "b_channel" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "[F1] Vi phạm A45! Cộng raw_gray (ánh sáng tĩnh tường trắng) "
                        "trực tiếp vào Ojas. BẮT BUỘC dùng masked_gray = bitwise_and(raw_gray, face_mask)."))
        
        # === GATE SB-E: Chặn thoái hóa — CẤM đọc kênh R (face) làm Ojas trực tiếp ===
        if file_path == "dharma/cakkhu_nadi.c":
            for i, line in enumerate(content_lines):
                stripped = line.strip()
                if stripped.startswith('//'): continue
                if "vision_buffer[idx]" in line and "face" in line.lower() and "+" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "[THOÁI HÓA] Ai đó đang đọc kênh R (face) từ vision_buffer để TẠO Ojas trực tiếp! "
                        "Kênh R chỉ được phép dùng làm Amplifier (nhân/AND bit), CẤM TẠO NGUỒN Ojas."))
        
        return v

class IndriyaPoliticalPurityGate(AuditGate):
    """INV-ALAYA-002: Lục Căn (Indriya) cấm chứa logic Bầu Cử (election) và Lưu trữ ROM (save/load_retina)."""
    gate_id = "INV-ALAYA-002"
    name = "Tước Quyền Bầu Cử và Lưu Trữ của Lục Căn"
    priority = 46
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if (file_path.startswith("dharma/") and not file_path.startswith("dharma/alaya_") and not file_path.startswith("dharma/pratitya_")) and file_path.endswith(".c"):
            for i, line in enumerate(content_lines):
                if line.strip().startswith("//"): continue
                if "save_retina" in line or "load_retina" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "Mắt (Cakkhu) cấm dính líu tới EEPROM/ROM (save_retina/load_retina). Hãy dời về Bào tương (Alaya)."))
                if "read_pressure" in line or "election" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "Mắt (Cakkhu) cấm tham gia chính trị/Bầu Cử (read_pressure/election). Nó chỉ đo sáng. Hãy dời logic này về Citta hoặc Alaya."))
        return v

class IndriyaKammaSeparationGate(AuditGate):
    """INV-INDRIYA-003: Lục Căn (Indriya) cấm dùng tiền tố indriya_cakkhu_ cho hàm Ghi (set/decay/ca_step)."""
    gate_id = "INV-INDRIYA-003"
    name = "Chống Lấn Quyền Cơ Bắp của Lục Căn"
    priority = 47
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if (file_path.startswith("dharma/") and not file_path.startswith("dharma/alaya_") and not file_path.startswith("dharma/pratitya_")) and file_path.endswith(".c"):
            for i, line in enumerate(content_lines):
                if line.strip().startswith("//"): continue
                if "indriya_cakkhu_set_" in line or "indriya_cakkhu_decay_" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "Giác quan (Indriya) cấm dùng tiền tố indriya_cakkhu_ cho hàm GHI! "
                        "Mọi hàm GHI (set/decay) phải dùng tiền tố kamma_ (Cơ bắp). [EVO-48]"))
        if file_path.startswith("citta/") and file_path.endswith((".hpp", ".cpp")):
            for i, line in enumerate(content_lines):
                if line.strip().startswith("//"): continue
                if "indriya_cakkhu_set_" in line or "indriya_cakkhu_decay_" in line or "citta_membrane_ca_step" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "Lõi Citta đang gọi hàm GHI bằng tên cũ (indriya_cakkhu_set_/decay_/citta_membrane_ca_step)! "
                        "BẮT BUỘC đổi sang kamma_set_/kamma_decay_/kamma_ca_step. [EVO-48]"))
        return v

class IndriyaPhysicalSeparationGate(AuditGate):
    """INV-INDRIYA-004: Chống khối u God Object. Phải tách file vật lý thật sự."""
    gate_id = "INV-INDRIYA-004"
    name = "Lưỡi Hái Chia Cắt Nhục Thể (Nadi Bus)"
    priority = 48
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path == "dharma/cakkhu_stub.c":
            if len(content_lines) > 200:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, len(content_lines),
                    "Khối u God Object phát tác! File cakkhu_stub.c quá 200 dòng. "
                    "BẮT BUỘC khởi chạy EVO-48: Tách thành cakkhu_ojas.c, ghana_phero.c, kamma_phero.c và xây dựng Nadi Bus."))
            for i, line in enumerate(content_lines):
                if line.strip().startswith("//"): continue
                if "kamma_" in line and "void" in line and "{" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "Cấm chứa code thân hàm Cơ bắp (Kamma) trong file Giác quan! Phải tách file vật lý sang kaya/kamma/."))
        return v

class Cell0SanctuaryGate(AuditGate):
    """INV-CORE-120: Cell 0 Sanctuary — Thánh Địa EEPROM.
    Cell 0 là Bộ Não F0. Mọi cú nhảy Hố Giun (affinity_idx) TUYỆT ĐỐI CẤM trỏ về index 0.
    Máy chém phát hiện: (1) Sign Extension trên signed char khi tính hash,
    (2) citta_clamp_right trên affinity (phải dùng modulo), (3) affinity có thể = 0.
    Evidence: 40_HOLOGRAPHIC_CELL.md §8"""
    gate_id = "INV-CORE-120"
    name = "Thánh Địa Cell 0 — Cấm Hố Giun Xâm Phạm EEPROM"
    priority = 50

    # Pattern: (int)xxx.tensor_axes[...] trải trên nhiều dòng rồi XOR
    _sign_ext_pattern = re.compile(
        r'\(int\)\s*\w+(?:::\w+)*(?:\[.*?\])?\s*\.\s*tensor_axes\s*\[',
        re.MULTILINE
    )

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path != "citta/samsara_apoptosis.hpp":
            return v

        # [CHÉM 1] Sign Extension: (int)xxx.tensor_axes[...] xuất hiện trong khối XOR
        # Phải dùng (unsigned char) trước khi XOR, không (int)
        for m in self._sign_ext_pattern.finditer(content):
            # Tìm dòng chứa match
            line_num = content[:m.start()].count('\n') + 1
            v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, line_num,
                "BẮN VÀO NÃO F0! Cast (int) trên Axis (signed char) gây Sign Extension → "
                "dormant_hash ÂM → affinity_idx = 0 → Cell 0 bị nã sẹo. "
                "BẮT BUỘC cast (unsigned char) trước khi XOR. [EVO-40 §8]"))

        # [CHÉM 2] citta_clamp_right trên affinity_idx (có thể nằm dòng trước)
        for i, line in enumerate(content_lines):
            stripped = line.strip()
            if stripped.startswith('//'): continue
            if 'citta_clamp_right' in line and 'dormant_hash' in line:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                    "BỨC TƯỜNG GIẾT SƠ SINH! citta_clamp_right ép affinity_idx về N-1 khi hash tràn. "
                    "Phải dùng MODULO cuộn tròn: `1 + (raw % (N-1))`. [EVO-40 §8]"))

        return v

class MembraneOjasDecouplingGate(AuditGate):
    """INV-INDRIYA-044: Ojas (Thức ăn) là vật chất vật lý, tuyệt đối không được khuếch tán hay bốc hơi (Decay) như Pheromone."""
    gate_id = "INV-INDRIYA-044"
    name = "Tách Dính Ojas/Pheromone Khỏi Sự Bốc Hơi (EVO-44)"
    priority = 100

    def check_file(self, file_path: str, content: str, content_lines: List[str] = None) -> List[Violation]:
        v = []
        if file_path == "dharma/cakkhu_stub.c":
            lines = content.split('\n')
            for i, line in enumerate(lines):
                # Nếu ch0 (Kênh R - Ojas) bị ném vào DECAY_LUT thì chém!
                if "zen_u8 ch0 = DECAY_LUT" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "[EVO-44] LỖ HỔNG KIẾN TRÚC! Kênh R (ch0 - Ojas/Thức ăn) đang bị Bốc hơi (DECAY_LUT) cùng với Pheromone. "
                        "Ojas là Vĩnh cửu (Ground Truth từ Camera), bốc hơi Ojas sẽ làm Kiến mù lòa và chết đói. "
                        "BẮT BUỘC Bypass (Miễn nhiễm) ch0 khỏi quá trình khuếch tán (CA) và Bốc hơi (Decay)!"))
        return v

class MayaMembraneZeroCopyGate(AuditGate):
    """INV-MAYA-046: Maya chỉ là phép chiếu. Đọc màng Membrane bắt buộc phải dùng mmap (zero-copy), cấm dùng f.read() copy dữ liệu."""
    gate_id = "INV-MAYA-046"
    name = "Phép Chiếu Màng Mmap (Zero-Copy)"
    priority = 100

    def check_file(self, file_path: str, content: str, content_lines: List[str] = None) -> List[Violation]:
        v = []
        if file_path == "maya/bardo_daemon.py":
            lines = content.split('\n')
            for i, line in enumerate(lines):
                # Phát hiện f.read() thay vì mmap
                if "f.read(" in line and "MAP_W * MAP_H * 4" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "[EVO-46] TÀN DƯ KIẾN TRÚC! Maya đang dùng f.read() để copy 692KB màng Membrane mỗi frame. "
                        "Hành vi này làm giảm hiệu năng (3 syscalls + 1 memcpy) và vi phạm nguyên tắc 'Maya chỉ là phép chiếu'. "
                        "BẮT BUỘC dùng mmap để ánh xạ trực tiếp bộ nhớ chia sẻ (zero-copy)!"))
        return v

class MayaAntiReverseImportGate(AuditGate):
    """INV-MAYA-052: Maya tuyệt đối không được phép import ngược vào các lớp vật lý lõi (bardo, kaya, citta)."""
    gate_id = "INV-MAYA-052"
    name = "Chống Dính Kiến Trúc Ngược Chiều"
    priority = 100

    def check_file(self, file_path: str, content: str, content_lines: List[str] = None) -> List[Violation]:
        v = []
        if file_path.startswith("maya/") and file_path.endswith(".py"):
            lines = content.split('\n')
            for i, line in enumerate(lines):
                # Phát hiện import ngược vào bardo, kaya, citta
                line_stripped = line.strip()
                if line_stripped.startswith("import ") or line_stripped.startswith("from "):
                    if " bardo" in line_stripped or " kaya" in line_stripped or " citta" in line_stripped:
                        v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                            "[INV-MAYA-052] VI PHẠM LUỒNG THÔNG TIN MỘT CHIỀU! "
                            f"Lớp Maya không được phép import ngược vào các module lõi: `{line_stripped}`. "
                            "Maya chỉ là phép chiếu, chỉ được giao tiếp qua Shared Memory (mmap) hoặc Ống dẫn (stdin/stdout)!"))
        return v

class CakkhuAntiMatterParadoxGate(AuditGate):
    """INV-CAKKHU-053: Cấm gộp chung Ojas và Pheromone trong cùng một phép cộng/toán tử."""
    gate_id = "INV-CAKKHU-053"
    name = "Anti-Matter Paradox Gate"
    priority = 101

    def check_file(self, file_path: str, content: str, content_lines: List[str] = None) -> List[Violation]:
        v = []
        if file_path == "dharma/cakkhu_stub.c":
            lines = content.split('\n')
            for i, line in enumerate(lines):
                # Phát hiện lỗi trộn kênh
                if ("val_ojas" in line and "val_phero" in line and "+" in line) or ("ojas" in line and "phero" in line and "+" in line and not ">>" in line):
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "[INV-CAKKHU-053] VI PHẠM NGUYÊN TẮC TÁCH MÀNG! "
                        "Không được phép cộng gộp Thức ăn (Ojas) và Mùi (Phero) vào cùng một giá trị. "
                        "Kiến phải đọc Gradient Ojas riêng, và Phero riêng (khi đói/lạc)."))
                # Phát hiện truy xuất màng bằng số ma thuật thay vì SSOT
                if "ptr_mem[0]" in line or "ptr_mem[1]" in line or "ptr_mem[2]" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "[INV-CAKKHU-053] MAGIC NUMBER DETECTED! "
                        "Nghiêm cấm dùng `ptr_mem[0]`, `ptr_mem[2]`. BẮT BUỘC dùng `ptr_mem[MEMBRANE_R_OJAS]`, "
                        "`ptr_mem[MEMBRANE_B_PHERO]` từ ssot_constants.h."))
        return v

class MathFormalizationGate(AuditGate):
    """INV-KAYA-049: Cấm Kaya tự ý tính toán bằng citta_select hoặc các macro toán học."""
    gate_id = "INV-KAYA-049"
    name = "Lưỡi Hái Tịnh Hóa Toán Học Kaya (EVO-49)"
    priority = 102

    # Ngoại lệ hợp pháp: Rendering pixel overlay (Kamma chỉ GHI)
    _render_exempt = re.compile(r'pixel\[MEMBRANE_')

    def check_file(self, file_path: str, content: str, content_lines: List[str] = None) -> List[Violation]:
        v = []
        # Chỉ chém file .c và .cpp trong kaya/indriya/ và kaya/kamma/ (KHÔNG chém .hpp — Float Emulation)
        if ((file_path.startswith("dharma/") and not file_path.startswith("dharma/alaya_") and not file_path.startswith("dharma/pratitya_")) or file_path.startswith("khandha/kamma/")) and file_path.endswith((".c", ".cpp")):
            for i, line in enumerate(content_lines):
                if line.strip().startswith("//"): continue
                if "citta_select" not in line: continue
                # Ngoại lệ: Rendering pixel (Kamma viết pixel lên Membrane là đúng vai trò Cơ bắp)
                if self._render_exempt.search(line): continue
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                    "[EVO-49] LỖ HỔNG TOÁN HỌC! Kaya (Da thịt) cấm gọi trực tiếp `citta_select`. "
                    "Mọi công thức phải được đăng ký và gọi thông qua `citta_formula_...` trong SSOT Registry."))
        
        # Chém Macro lậu (mọi file trong kaya/ trừ alaya_mandala.hpp và karma_macros.hpp — Float Emulation + Vaca hợp pháp)
        if file_path.startswith("khandha/") and file_path.endswith((".h", ".hpp", ".c", ".cpp")):
            if "dharma/alaya_mandala.hpp" in file_path: return v  # Miễn trừ Float Emulation
            if "karma_macros.hpp" in file_path: return v   # Miễn trừ Vaca Engine macros (Phase 2)
            for i, line in enumerate(content_lines):
                if line.strip().startswith("//"): continue
                if "CITTA_MIN" in line or "CITTA_MAX" in line or "#define MIN(" in line or "#define MAX(" in line:
                    v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "[EVO-49] MACRO LẬU! Phát hiện Macro toán học tự chế (MIN/MAX/CITTA_MIN). "
                        "BẮT BUỘC dùng hàm chuẩn `citta_min/citta_max` từ Lõi, cấm lén lút tạo bọc."))
        return v

class PerpetualMotionGate(AuditGate):
    """INV-CORE-125: Triệt tiêu Động Cơ Vĩnh Cửu. Động năng phải tốn Reserve và Crash."""
    gate_id = "INV-CORE-125"
    name = "Lưỡi Dao Cắt Động Cơ Vĩnh Cửu (EVO-55)"
    priority = 21

    def check_file(self, file_path: str, content: str, content_lines: List[str] = None) -> List[Violation]:
        v = []
        if file_path == "samsara_matrix.json":
            if "KINETIC_METABOLIC_SHIFT" not in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                    "[EVO-55] VI PHẠM BẢO TOÀN NĂNG LƯỢNG! Chưa định nghĩa KINETIC_METABOLIC_SHIFT trong matrix."))
            if "CRASH_DAMAGE_SHIFT" not in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                    "[EVO-55] VI PHẠM TENSEGRITY! Chưa định nghĩa CRASH_DAMAGE_SHIFT trong matrix."))
        elif file_path == "citta/samsara_metabolism.hpp":
            if "citta_formula_kinetic_metabolism" not in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                    "[EVO-55] ĐỘNG CƠ VĨNH CỬU DETECTED! Tế bào di chuyển nhưng không tiêu hao Reserve. Bắt buộc đánh thuế Động Năng!"))
            if "citta_formula_crash_damage" not in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                    "[EVO-55] VỎ BỌC BẤT TỬ DETECTED! Tế bào chạy với vận tốc cực đại nhưng không chịu Crash Damage (Sca)."))
        return v

class RelativisticMetabolismGate(AuditGate):
    """INV-CORE-126: Phép tính Trao đổi chất tương đối tính (Relativistic Metabolism).
    Hằng số vật lý (Shift) BẮT BUỘC phải bị bẻ cong bởi Sóng Cuộc Đời (life_wave)."""
    gate_id = "INV-CORE-126"
    name = "Lưỡi Hái Thuyết Tương Đối (EVO-62)"
    priority = 22

    def check_file(self, file_path: str, content: str, content_lines: List[str] = None) -> List[Violation]:
        v = []
        if file_path == "samsara_matrix.json":
            if "NATURAL_HEALING_BASE_SHIFT" not in content or "SELF_MUTILATION_BASE_SHIFT" not in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                    "[EVO-62] THIẾU NEO KHÔNG THỜI GIAN! Cần định nghĩa NATURAL_HEALING_BASE_SHIFT và SELF_MUTILATION_BASE_SHIFT."))
        elif file_path == "citta/samsara_metabolism.hpp":
            if "citta_formula_natural_healing" not in content or "citta_formula_self_mutilation" not in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                    "[EVO-62] VỎ BỌC TĨNH! Tế bào chưa biết tự lành khi no và tự xé màng khi hoảng loạn."))
            elif "citta_relaxation_wave_shift(gen, 0)" not in content:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0,
                    "[EVO-62] THIẾU SÓNG LƯỢNG TỬ! Quá trình tự hoại và chữa lành đang dùng Hằng số tuyệt đối (Cơ học Newton). Bắt buộc phải nhúng life_wave để bẻ cong hằng số (Thuyết Tương Đối)."))
        return v


class SomaticAtrophyGate(AuditGate):
    """INV-CORE-128: [EVO-76 BÃI BỎ] Nhục thể chịu hậu quả vật lý đã được lược bỏ cho mô hình đơn bào."""
    gate_id = "INV-CORE-128"
    name = "Lưỡi Hái Hoại Tử Toàn Diện (EVO-55)"
    priority = 24

    def check_file(self, file_path: str, content: str, content_lines: List[str] = None) -> List[Violation]:
        return []

class DeadFormulaSweeperGate(AuditGate):
    gate_id = "INV-CORE-129"
    name = "Lưới Quét Cổ Thư Chết (Dead Formula Sweeper)"
    priority = 55
    
    _pattern = re.compile(r'static inline (?:struct [A-Za-z0-9_]+|int32_t|int|void) (citta_formula_[A-Za-z0-9_]+)\s*\(')

    def check_global(self, file_index: dict[str, str]) -> List[Violation]:
        violations = []
        formulas = []
        
        registry_path = "citta/formula_registry.hpp"
        if registry_path in file_index:
            formulas = self._pattern.findall(file_index[registry_path])
            
        for formula in formulas:
            is_used = False
            for file_path, content in file_index.items():
                if file_path == registry_path:
                    if content.count(formula) > 1:
                        is_used = True
                        break
                elif file_path.startswith("citta/") or file_path.startswith("khandha/") or file_path.startswith("bardo/"):
                    if formula in content:
                        is_used = True
                        break
            if not is_used:
                # Find the formula in the file and check preceding lines for deprecation markers
                lines = file_index[registry_path].split('\n')
                is_garbage = False
                for i, line in enumerate(lines):
                    if formula in line and "static inline" in line:
                        # Check up to 5 preceding lines
                        for j in range(max(0, i-5), i):
                            comment_line = lines[j].lower()
                            if "thay thế" in comment_line or "deprecated" in comment_line or "bãi bỏ" in comment_line:
                                is_garbage = True
                                break
                        break
                
                if is_garbage:
                    violations.append(Violation(self.gate_id, "HOẠI TỬ", registry_path, 0,
                        f"PHÁT HIỆN RÁC TOÁN HỌC: Công thức '{formula}' đã bị đào thải hoặc thay thế. Vui lòng xóa bỏ để giữ tịnh khiết Tàng Kinh Các!"))
                else:
                    # Just an unused formula waiting to be hooked up
                    pass
                
        return violations

class UnifiedDynamicsGate(AuditGate):
    """
    EVO-65 Máy chém Động Lực Học Thống Nhất.
    Kiểm toán 3 Invariants:
    - INV-CORE-126: Cấm Tension tác động ngược lên Reserve.
    - INV-CORE-127: Cấm nguồn năng lượng ma (Reserve bảo toàn).
    - INV-CORE-128: Lan truyền cái chết qua Membrane 2D, cấm qua Array 1D.
    """
    gate_id = "INV-CORE-65"
    name = "Động Lực Học Thống Nhất (EVO-65)"
    priority = 25
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if not (file_path.startswith("citta/") and file_path.endswith(".hpp")):
            return v
            
        for i, line in enumerate(content_lines):
            stripped = line.strip()
            if stripped.startswith('//'): continue
            
            # INV-CORE-126: Tension Causality Barrier
            if re.search(r'\breserve\b\s*(\+|-)?=', stripped) and re.search(r'\b(tension|tension_tax|trauma_tax|frustration_tax)\b', stripped):
                v.append(Violation("INV-CORE-126", "HOẠI TỬ", file_path, i+1,
                    "Tension Causality Barrier! Tension (hoặc thuế cảm xúc) KHÔNG ĐƯỢC phép sửa đổi Reserve. Reserve là nguyên nhân, Tension là hệ quả. [EVO-65 §1.2]"))
            
            # INV-CORE-128: Spatial Death Propagation
            if file_path == "citta/samsara_apoptosis.hpp" and "shockwave_tension" in stripped:
                v.append(Violation("INV-CORE-128", "HOẠI TỬ", file_path, i+1,
                    "Spatial Death Propagation! Cấm dùng shockwave_tension lây truyền qua Array 1D. Bắt buộc dùng Pheromone_B trên Membrane_2D. [EVO-65 §4]"))

        return v

class Aip9EcologySweepGate(AuditGate):
    """INV-CAKKHU-054: Cakkhu phải thi công Sweep-Line PDE (AIP9) trên mảng Loka."""
    gate_id = "INV-CAKKHU-054"
    name = "Lưỡi Cưa Động Cơ Quét Sinh Thái (AIP9 PDE)"
    priority = 103

    def check_global(self, file_index: dict) -> List[Violation]:
        v = []
        cakkhu_nadi = file_index.get("dharma/cakkhu_nadi.c", "")
        if "citta_diffusion" not in cakkhu_nadi or "citta_aip9_reaction_decomposition" not in cakkhu_nadi:
            v.append(Violation(self.gate_id, "HOẠI TỬ", "dharma/cakkhu_nadi.c", 0,
                "[INV-CAKKHU-054] THIẾU ĐỘNG CƠ SINH THÁI! Cakkhu chưa tích hợp hệ phương trình AIP9 (Sweep-Line PDE) để nhào nặn Màng Loka."))
        return v

class Aip9QuantumRainGate(AuditGate):
    """INV-CAKKHU-055: Cakkhu phải thi công Mưa Lượng Tử (Quantum Rain) trên mảng Loka để cấp Nước (B)."""
    gate_id = "INV-CAKKHU-055"
    name = "Lưỡi Cưa Mưa Lượng Tử (AIP9 Quantum Rain)"
    priority = 104

    def check_global(self, file_index: dict) -> List[Violation]:
        v = []
        cakkhu_nadi = file_index.get("dharma/cakkhu_nadi.c", "")
        if "citta_aip9_quantum_rain" not in cakkhu_nadi:
            v.append(Violation(self.gate_id, "HOẠI TỬ", "dharma/cakkhu_nadi.c", 0,
                "[INV-CAKKHU-055] THIẾU MƯA LƯỢNG TỬ! Màng Loka đang bị sa mạc hóa vì kênh Nước (B) không có nguồn cấp (Quantum Rain)."))
        return v
