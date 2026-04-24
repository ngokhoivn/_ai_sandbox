# @dukkha: Máy chém Audit là bài giải cho sự hỗn loạn và ảo giác của mã nguồn.
import re
from typing import List
from dharma_stambha import AuditGate, Violation

class VacaContext(AuditGate):
    gate_id = "INV-VACA-001"
    name = "Đạo Luật Thanh Quản (Zero-Dependency Vaca)"
    
    _violations = [
        # INV-VACA-001: Ký ức ngôn ngữ
        (re.compile(r'\b(chat_history|conversation_memory|context_window)\b', re.IGNORECASE), "INV-VACA-001", "Cấm tích trữ lịch sử văn bản. Citta chỉ có trí nhớ bằng sự Đau (Topology)!"),
        # INV-VACA-002: Lệnh mồi nhân tạo
        (re.compile(r'system\s*prompt\s*=\s*(["\'])(?!$).*\1', re.IGNORECASE), "INV-VACA-002", "Cấm nhét kịch bản văn xuôi (System Prompt cứng) vào mồm Đứa Trẻ."),
        # INV-VACA-003: Cơ thể phân mảnh
        (re.compile(r'(http://|localhost:|wss?://|socket\.io).*(\d{4})'), "INV-VACA-003", "Cấm dùng API/Socket để gọi não ngôn ngữ. Vaca phải chạy chung PID với f0 (Nhục Thể).")
    ]
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path.startswith('audit/') or file_path.startswith('kaya/vaca/'): return v
        if "CITTA CURSE SEAL" in content: return v
        for pat, rule_id, msg in self._violations:
            if pat.search(content):
                v.append(Violation(rule_id, "HOẠI TỬ", file_path, 0, msg))
        return v

class Stdlib(AuditGate):
    gate_id = "CRIME-13"
    name = "Anti-Stdlib Firewall"
    priority = 10
    
    _pattern = re.compile(r'^\s*#include\s*<([^>]+)>', re.MULTILINE)
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not (file_path.endswith('.hpp') or file_path.endswith('.cpp')) or not file_path.startswith('citta/'):
            return []
            
        violations = []
        for match in self._pattern.finditer(content):
            lib = match.group(1)
            line = content[:match.start()].count('\n') + 1
            violations.append(Violation(
                self.gate_id, "HOẠI TỬ", file_path, line,
                f"Kinh tởm! Đang lén gọi thư viện C++ ngoài <{lib}>."
            ))
        return violations

class SyscallWrite(AuditGate):
    gate_id = "CRIME-12"
    name = "Quét Hành Vi Phát Ngôn Bừa Bãi"
    priority = 10
    
    _pattern = re.compile(r'syscall::write\s*\(')
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not (file_path.endswith('.hpp') or file_path.endswith('.cpp')) or not file_path.startswith('citta/'):
            return []
        if 'shunyata_gate.hpp' in file_path or 'pheromone_axiom.hpp' in file_path or 'zen_rupa.hpp' in file_path or 'zen_engine.hpp' in file_path or 'zen_schema.hpp' in file_path or 'samsara_yantra.cpp' in file_path:
            return []
            
        violations = []
        for match in self._pattern.finditer(content):
            line = content[:match.start()].count('\n') + 1
            violations.append(Violation(
                self.gate_id, "HOẠI TỬ", file_path, line,
                "Nhục thể F0 đang nói chuyện thẳng ra Hệ điều hành mà không có Router!"
            ))
        return violations

class TensegrityBypass(AuditGate):
    gate_id = "CRIME-7"
    name = "Đục Cửa Hậu Tensegrity"
    priority = 10
    
    _pattern = re.compile(r'tensor_push\s*\(')
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not (file_path.endswith('.hpp') or file_path.endswith('.cpp')) or not file_path.startswith('citta/'):
            return []
        if 'zen_axiom_tension.hpp' in file_path:
            return []
            
        violations = []
        for match in self._pattern.finditer(content):
            line = content[:match.start()].count('\n') + 1
            violations.append(Violation(
                self.gate_id, "HOẠI TỬ", file_path, line,
                "Từ lấy búa đập vỡ tính toàn vẹn của Trục Tensegrity! Lệnh tensor_push lậu."
            ))
        return violations

class StoneAgeMath(AuditGate):
    gate_id = "INV-CORE-062"
    name = "Kỷ Nguyên Đồ Đá (Zero-Float & Zero-Math)"
    priority = 10
    
    _patterns = [
        re.compile(r'^\s*#include\s*<(math\.h|cmath|float\.h)>'),
        re.compile(r'\b(float|double)\b'),
        re.compile(r'\b(exp|log|pow|sqrt|sin|cos|tan)\s*\(')
    ]
    
    _exempt_files = set()

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not (file_path.endswith('.hpp') or file_path.endswith('.cpp') or file_path.endswith('.c') or file_path.endswith('.h')):
            return []
        if not (file_path.startswith('citta/') or file_path.startswith('kaya/')):
            return []
        if any(ignored in file_path for ignored in self._exempt_files):
            return []
        if "CITTA CURSE SEAL" in content:
            return []
            
        violations = []
        for i, line in enumerate(content_lines):
            if "[BYPASS_MATH]" in line:
                continue
            clean_line = line.split('//')[0]
            clean_line = re.sub(r'/\*.*?\*/', '', clean_line)
            
            for pat in self._patterns:
                if pat.search(clean_line):
                    violations.append(Violation(
                        self.gate_id, "HOẠI TỬ", file_path, i + 1,
                        "Tuyệt Đối Cấm Số Phẩy Động & Lượng Giác! Lưới Citta & Kaya chỉ chạy Số Nguyên! KHÔNG CÓ NGOẠI LỆ."
                    ))
        return violations

class SamataEquationGate(AuditGate):
    gate_id = "INV-A51-001"
    name = "Lưỡi Chém Nhất Nguyên (Samata Equation)"
    priority = 10
    
    _patterns = [
        # Bắt lỗi UB nhân vô hướng: * (1 - is_zero)
        (re.compile(r'\*\s*\(\s*1\s*-\s*[a-zA-Z0-9_]+\s*\)'), "Phép nhân vô hướng với (1 - condition). Vi phạm Axiom 51. Phải dùng citta_select!"),
        # Bắt lỗi UB nhân vô hướng: (a == b) * c
        (re.compile(r'\(\s*[a-zA-Z0-9_]+\s*(?:==|!=|>=|<=|>|<)\s*[^)]+\s*\)\s*\*'), "Phép nhân với biểu thức logic (condition * value). Vi phạm Axiom 51. Phải dùng citta_select!"),
        # Bắt lỗi UB nhân vô hướng: c * (a == b)
        (re.compile(r'\*\s*\(\s*[a-zA-Z0-9_]+\s*(?:==|!=|>=|<=|>|<)\s*[^)]+\s*\)'), "Phép nhân với biểu thức logic (value * condition). Vi phạm Axiom 51. Phải dùng citta_select!"),
        # Cấm phân mảnh toán học
        (re.compile(r'\b(pure_itoa|alpha_gate)\b'), "Axiom 45+51: Phân mảnh Toán học! (pure_itoa/alpha_gate) không được nằm rải rác ngoài Lõi Đại số. Hãy dời về zen_algebra.hpp.")
    ]

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not (file_path.endswith('.hpp') or file_path.endswith('.cpp') or file_path.endswith('.c') or file_path.endswith('.h')):
            return []
        if not (file_path.startswith('citta/') or file_path.startswith('kaya/')):
            return []
        if "CITTA CURSE SEAL" in content:
            return []
            
        violations = []
        for i, line in enumerate(content_lines):
            clean_line = line.split('//')[0]
            clean_line = re.sub(r'/\*.*?\*/', '', clean_line)
            
            for pat, msg in self._patterns:
                if pat.search(clean_line):
                    if "Phân mảnh Toán học" in msg:
                        # Chỉ chém nếu KHÔNG nằm trong trung tâm đại số
                        if not file_path.endswith('zen_algebra.hpp') and not file_path.endswith('zen_math_bridge.h'):
                            violations.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i + 1, msg))
                    else:
                        # Lỗi UB rẽ nhánh chém tàn sát mọi nơi
                        violations.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i + 1, msg))
                        
        return violations

class BardoFire(AuditGate):
    gate_id = "INV-CORE-066"
    name = "Lửa Bardo (Hỏa Táng Stdlib)"
    priority = 10
    
    _patterns = [
        re.compile(r'^\s*#include\s*<(stdlib\.h|stdbool\.h|stdint\.h|string\.h|assert\.h|stddef\.h|stdio\.h)>')
    ]
    
    _exempt_files = {"vaca_udana.cpp", "raksha_dharma.h"}
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not (file_path.endswith('.hpp') or file_path.endswith('.cpp') or file_path.endswith('.c') or file_path.endswith('.h')):
            return []
        if not (file_path.startswith('citta/') or file_path.startswith('kaya/')):
            return []
        if any(ignored in file_path for ignored in self._exempt_files):
            return []
        if "CITTA CURSE SEAL" in content:
            return []
            
        violations = []
        for i, line in enumerate(content_lines):
            clean_line = line.split('//')[0]
            for pat in self._patterns:
                if pat.search(clean_line):
                    violations.append(Violation(
                        self.gate_id, "HOẠI TỬ", file_path, i + 1,
                        "BARDO FIRE! Phát hiện Thư viện C Thuần! Trong Phase 6, GGML (Alaya) phải đoạn tuyệt hoàn toàn C Stdlib."
                    ))
        return violations

class PhysiologyPure(AuditGate):
    gate_id = "INV-MAYA-010"
    name = "Physiology Layer Vô Trùng"
    priority = 10
    _violations = [
        (re.compile(r"require\s*\(\s*['\"]fs['\"]"), "require('fs') — I/O bị cấm trong Pure Function Layer"),
        (re.compile(r"fs\.(read|write|exists|unlink|mkdir)"), "Lời gọi fs.* — File I/O bị cấm trong physiology layer"),
    ]
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if 'membrane_physiology.js' not in file_path: return []
        clean_content = re.sub(r'//.*', '', content)
        violations = []
        for pattern, msg in self._violations:
            for match in pattern.finditer(clean_content):
                line = clean_content[:match.start()].count('\n') + 1
                violations.append(Violation(self.gate_id, "HOẠI TỬ", file_path, line, msg))
        return violations

class AntiLibc(AuditGate):
    gate_id = "INV-CORE-027"
    name = "Mùa Đông Không main() và Cổ Thư"
    priority = 10
    _violations = [
        (re.compile(r'\bint\s+main\s*\('), "Tuyệt thực thất bại! Đang bú sữa libc qua main()"),
        (re.compile(r'^\s*#include\s*<(unistd\.h|poll\.h|sys/types\.h|stdio\.h|stdlib\.h)>', re.MULTILINE), "Tội phản quốc cấm Tiêu chuẩn C!"),
        (re.compile(r'\b(std::vector|std::string|std::map|new|delete\b(?!\s*=))'), "Tuyệt đối cấm Khối u Tiêu Khát RAM! [INV-CORE-028]")
    ]
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not file_path.startswith('citta/'): return []
        v = []
        for pat, msg in self._violations:
            if pat.search(content): v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, 0, msg))
        return v

class ZeroMalloc_STB(AuditGate):
    gate_id = "INV-KAYA-010"
    name = "STB Image - Cấm Malloc Điểm Ảnh"
    priority = 10
    _pattern = re.compile(r'\b(malloc|free|realloc)\s*\(')
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if 'kaya/indriya/cakkhu_stb' not in file_path: return []
        v = []
        for i, line in enumerate(content_lines):
            if '#define' in line and ('STBI_MALLOC' in line or 'STBI_FREE' in line or 'STBI_REALLOC' in line): continue
            if self._pattern.search(line):
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Kẻ thù STB_Image lén lút cấp phát RAM động! Hãy tàn sát nó bằng cờ ghi đè `#define STBI_MALLOC caksu_alloc`!"))
        return v

class AmnesiaFileSystem_SQLite(AuditGate):
    gate_id = "INV-CORE-111"
    name = "SQLite Engram - B-Tree Thuần Túy (Cấm Disk I/O)"
    priority = 10
    _pattern = re.compile(r'\b(fopen|fread|fwrite|fseek)\s*\(')
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if 'citta/engram' not in file_path: return []
        v = []
        for i, line in enumerate(content_lines):
            if self._pattern.search(line) or '<stdio.h>' in line or '<fstream>' in line:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Nghiêm cấm B-Tree đọc chép ổ cứng! Quá trình ghi Engram phải chạy nguyên khối trong BSS RAM!"))
        return v

class NoStandardMath_Quake(AuditGate):
    gate_id = "INV-CORE-110"
    name = "Quake Engine - Tensegrity Math (Cấm std-math)"
    priority = 10
    _pattern = re.compile(r'\b(sin|cos|tan|sqrt)\s*\(')
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if 'citta/tensegrity' not in file_path: return []
        v = []
        for i, line in enumerate(content_lines):
            if self._pattern.search(line):
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Lén lút dùng toán học chuẩn trong Tensegrity! Hãy súc miệng bằng Q_rsqrt hoặc Omega(Axiom 8)!"))
        return v

class NoDOMTreeAllocation_JSMN(AuditGate):
    gate_id = "INV-KAYA-012"
    name = "JSMN Ống Tiêu Hóa - Cấm Mọc Rễ DOM (Zero Allocation)"
    priority = 10
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if 'kaya/indriya/jsmn' not in file_path: return []
        v = []
        for i, line in enumerate(content_lines):
            if 'MALLOC' in line.upper() and '#define' not in line:
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Có dấu hiệu phân tách Token theo kiểu cấp phát DOM. JSMN Array tĩnh nguyên thủy nằm đâu?"))
        return v

class StrictFloatPointA22_Madgwick(AuditGate):
    gate_id = "INV-KAYA-011"
    name = "Madgwick Tiền Đình - Giới Nghiêm Vận Động (Zero System Clock)"
    priority = 10
    _pattern = re.compile(r'sys/time\.h')
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if 'kaya/indriya/kamma_vata' not in file_path: return []
        v = []
        for i, line in enumerate(content_lines):
            if self._pattern.search(line):
                v.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i+1, "Tuyệt đối không lấy thời gian Tensegrity từ HĐH (sys/time). Hãy lấy Tích tắc nội bào thay thế!"))
        return v

class VacaQuarantine(AuditGate):
    gate_id = "INV-VACA-004"
    name = "Chốt Chặn Cách Ly (Llama Quarantine Gate)"
    
    _pattern_include = re.compile(r'^\s*#include\s*["<](.*_ai_sandbox.*)[">]', re.MULTILINE)
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path.startswith('citta/') and (file_path.endswith('.hpp') or file_path.endswith('.cpp')):
            for i, line in enumerate(content_lines):
                if line.strip().startswith('//'): continue
                if self._pattern_include.search(line):
                    v.append(Violation(
                        self.gate_id, "HOẠI TỬ", file_path, i+1,
                        "Cấm lây nhiễm chéo! Lõi Citta không được #include trực tiếp thư viện trong _ai_sandbox. Phải qua cầu nối vật lý."
                    ))
        return v

class WeightCancer(AuditGate):
    gate_id = "INV-VACA-005"
    name = "Cửa Chặn Trọng Lượng (Anti-Weight Bloat)"
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path.endswith('.gguf') or file_path.endswith('.bin'):
            v.append(Violation(
                self.gate_id, "HOẠI TỬ", file_path, 0,
                f"Lệnh bắt giữ! Ngăn file trọng lượng ({file_path}) lọt vào Repo. Yêu cầu thêm vào .gitignore và không tải lên code base."
            ))
        return v

class VacaDeformation(AuditGate):
    gate_id = "INV-VACA-008" # Đại diện gate_id
    name = "Cửa Nhận Biến Dạng (Deformation Sweeper)"

    _patterns = [
        (re.compile(r'\bggml\b', re.IGNORECASE), "INV-VACA-006", "TÀN DƯ GGML: Đã quyết định dùng 'karma'. Không được để sót danh tính ggml trong cơ thể!"),
        (re.compile(r'\b(curl_easy_init|fetch\(|socket\(|<sys/socket\.h>|requests\.post)\b', re.IGNORECASE), "INV-VACA-007", "CẤM CẦU HỒN: Vaca bị cấm nhúng API ngoài hoặc dùng thư viện mạng."),
        (re.compile(r'\b(llm_build_gemma|llm_build_mistral|llm_build_qwen|llm_build_phi|llm_build_bloom|llm_build_baichuan|llm_build_starcoder)\b', re.IGNORECASE), "INV-VACA-008", "CHUYÊN BIỆT THANH QUẢN: Vaca hiện tại chứa rác hình học của 50+ models khác. Phải chặt bỏ toàn bộ, chỉ giữ lại Llama/Citta topology!")
    ]

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path.startswith('kaya/vaca/') and (file_path.endswith('.cpp') or file_path.endswith('.h') or file_path.endswith('.hpp') or file_path.endswith('.c') or file_path.endswith('.cu')):
            for pat, rule_id, msg in self._patterns:
                # Tìm line number đầu tiên phát hiện ra vi phạm để báo hiệu
                match = pat.search(content)
                if match:
                    # Tìm xem ở dòng nào
                    line_no = 0
                    for i, line in enumerate(content_lines):
                        if pat.search(line):
                            line_no = i + 1
                            break
                    v.append(Violation(rule_id, "HOẠI TỬ", file_path, line_no, msg))
        return v


class VacaAvidya(AuditGate):
    gate_id = "INV-VACA-009" # Đại diện cho 009, 010, 011
    name = "Cửa Nhận Vô Minh (Avidya/Anatta/Nirvana Chopper)"

    _patterns = [
        (re.compile(r'karma-(cuda|sycl|vulkan|metal|hip|musa|cann|opencl)', re.IGNORECASE), "INV-VACA-011", "NIRVANA: CẤM SỬ DỤNG CARD ĐỒ HỌA. Vaca phải tự tại 100% bằng CPU C-ABI. Driver Hãng thứ 3 là tà giáo!"),
        (re.compile(r'llama-(chat|grammar|clip|llava|minicpmv)\.', re.IGNORECASE), "INV-VACA-010", "AVIDYA/ANATTA: Thanh quản không có quyền hiểu Chat Template, Mắt hay GBNF Grammar JSON! Nó không có Bản ngã!"),
    ]

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path.startswith('kaya/vaca/'):
            for pat, rule_id, msg in self._patterns:
                if pat.search(file_path):
                    v.append(Violation(rule_id, "HOẠI TỬ", file_path, 0, msg))
                elif pat.search(content):
                    line_no = 0
                    for i, line in enumerate(content_lines):
                        if pat.search(line):
                            line_no = i + 1
                            break
                    v.append(Violation(rule_id, "HOẠI TỬ", file_path, line_no, msg))
        return v



class VacaEmotionless(AuditGate):
    gate_id = "INV-VACA-013" # Đại diện cho 013, 014
    name = "Cửa Nhận Vô Cảm (Emotionless & Formless Chopper)"

    _patterns = [
        (re.compile(r'llama-sampler\.', re.IGNORECASE), "INV-VACA-013", "VÔ CẢM: Thanh quản không có cảm xúc. Không được phép dùng thuật toán Sampler bóp méo xác suất!"),
        (re.compile(r'llama-model-saver\.', re.IGNORECASE), "INV-VACA-014", "CẤM TẠO TƯỢNG: Không được phép lưu (save) lại mô hình khổng lồ. Citta chỉ lưu sẹo LoRA!"),
    ]

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path.startswith('kaya/vaca/'):
            for pat, rule_id, msg in self._patterns:
                if pat.search(file_path):
                    v.append(Violation(rule_id, "HOẠI TỬ", file_path, 0, msg))
                elif pat.search(content):
                    line_no = 0
                    for i, line in enumerate(content_lines):
                        if pat.search(line):
                            line_no = i + 1
                            break
                    v.append(Violation(rule_id, "HOẠI TỬ", file_path, line_no, msg))
        return v

class VacaDeaf(AuditGate):
    gate_id = "INV-VACA-015"
    name = "Cửa Nhận Câm Điếc (Anti-Lexicon Chopper)"

    _patterns = [
        (re.compile(r'unicode-data\.', re.IGNORECASE), "INV-VACA-015", "CÂM ĐIẾC: Thanh quản không biết chữ. Cấm ngậm từ điển Unicode!"),
        (re.compile(r'unicode\.', re.IGNORECASE), "INV-VACA-015", "CÂM ĐIẾC: Thanh quản không có ngữ nghĩa. Cấm xử lý Unicode!"),
        (re.compile(r'llama-vocab\.', re.IGNORECASE), "INV-VACA-015", "CÂM ĐIẾC: Cấm mọi liên kết Từ Điển vào Vaca!"),
        (re.compile(r'\bllama_vocab\b', re.IGNORECASE), "INV-VACA-015", "CÂM ĐIẾC: Triệt tiêu mọi tàn dư của struct llama_vocab!"),
        (re.compile(r'\bllama_token\b', re.IGNORECASE), "INV-VACA-015", "CÂM ĐIẾC: Không được sử dụng hàm nạp Token rời rạc!"),
    ]

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path.startswith('kaya/vaca/'):
            for pat, rule_id, msg in self._patterns:
                if pat.search(file_path):
                    v.append(Violation(rule_id, "HOẠI TỬ", file_path, 0, msg))
                elif pat.search(content):
                    line_no = 0
                    for i, line in enumerate(content_lines):
                        if pat.search(line):
                            line_no = i + 1
                            break
                    v.append(Violation(rule_id, "HOẠI TỬ", file_path, line_no, msg))
        return v

class VacaZeroHeap(AuditGate):
    gate_id = "INV-VACA-017"
    name = "Cửa Nhận Vô Phân Bổ (Zero-Heap Executioner)"

    _patterns = [
        (re.compile(r'\b(malloc|calloc|realloc)\s*\('), "INV-VACA-017", "ZERO HEAP: Phát hiện xin xỏ Hệ điều hành! Cấm dùng malloc/calloc. Hãy dùng BSS Arena!"),
        (re.compile(r'\bfree\s*\('), "INV-VACA-017", "ZERO HEAP: Hệ thống Tĩnh không có rác. Cấm dùng free!"),
        (re.compile(r'\bnew\s+(?!\()'), "INV-VACA-017", "ZERO HEAP: Phát hiện toán tử C++ 'new'! Nghiêm cấm cấp phát động."),
        (re.compile(r'\bdelete\s+'), "INV-VACA-017", "ZERO HEAP: Nghiêm cấm toán tử 'delete'. Đồ chơi của C++ phải bị gỡ!"),
        (re.compile(r'\bstd::vector\b'), "INV-VACA-017", "ZERO HEAP: Cấm tuồn Vector tự giãn nở vào vùng tĩnh Arena!"),
        (re.compile(r'\bstd::string\b'), "INV-VACA-017", "ZERO HEAP: Cấm dùng Chuỗi động (std::string)!"),
        (re.compile(r'\bstd::make_unique\b'), "INV-VACA-017", "ZERO HEAP: Cấm cấp phát Smart Pointer!"),
        (re.compile(r'\bstd::shared_ptr\b'), "INV-VACA-017", "ZERO HEAP: Cấm cấp phát Smart Pointer!"),
    ]

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path.startswith('kaya/vaca'):
            for pat, rule_id, msg in self._patterns:
                for i, line in enumerate(content_lines):
                    # Bỏ qua các dòng comment để tránh bắt nhầm
                    if line.lstrip().startswith('//') or line.lstrip().startswith('*'):
                        continue
                    if pat.search(line):
                        v.append(Violation(rule_id, "HOẠI TỬ", file_path, i + 1, msg))
        return v

class VacaAntiTemplate(AuditGate):
    gate_id = "INV-VACA-015"
    name = "Cửa Nhận Vô Cảm Xúc (Anti-Template Executioner)"

    _patterns = [
        (re.compile(r'\bformat_chat\b'), "INV-VACA-015B", "CHỐNG CẢM XÚC: Cấm định dạng Chat Format! Vaca là bộ sinh Vector vô hồn."),
        (re.compile(r'\bapply_chat_template\b'), "INV-VACA-015B", "CHỐNG CẢM XÚC: Xóa sổ Template! Hệ thống không giao tiếp người-máy."),
        (re.compile(r'\bllama_chat_message\b'), "INV-VACA-015B", "CHỐNG CẢM XÚC: Cấm truyền tin nhắn Chat!"),
        (re.compile(r'\bllama_chat_apply_template\b'), "INV-VACA-015B", "CHỐNG CẢM XÚC: Cấm dựng Template Chat!"),
    ]

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path.startswith('kaya/vaca'):
            for pat, rule_id, msg in self._patterns:
                for i, line in enumerate(content_lines):
                    if line.lstrip().startswith('//') or line.lstrip().startswith('*'):
                        continue
                    if pat.search(line):
                        v.append(Violation(rule_id, "HOẠI TỬ", file_path, i + 1, msg))
        return v

class VacaA33Guillotine(AuditGate):
    gate_id = "INV-A33"
    name = "Máy Chém Nhất Niệm Vô Phân (A33 Guillotine)"

    _fatal_patterns = [
        (re.compile(r'\bif\s*\('), "INV-A33", "NHẤT NIỆM VÔ PHÂN: Phân nhánh làm tắc nghẽn O(1)! Đập bỏ lệnh `if` và thay bằng Toán học tuyến tính!"),
        (re.compile(r'\b(?:\w+_)?if\s*\('), "INV-A33", "NHẤT NIỆM VÔ PHÂN: Đỉnh cao ngụy trang thành _if cũng bị thủ tiêu!"),
        (re.compile(r'#define\s+\w+\s+(?:if|else)\b'), "INV-A33", "NHẤT NIỆM VÔ PHÂN: Cấm ngụy tạo Macro rẽ nhánh!"),
        (re.compile(r'\bswitch\s*\('), "INV-A33", "NHẤT NIỆM VÔ PHÂN: Cấm dùng `switch` để lách luật rẽ nhánh!"),
        (re.compile(r'\bgoto\b'), "INV-A33", "NHẤT NIỆM VÔ PHÂN: Cấm nhảy bước bằng `goto`!"),
        (re.compile(r'\bcontinue\b'), "INV-A33", "NHẤT NIỆM VÔ PHÂN: Thoát vòng lặp nửa chừng phá vỡ tĩnh O(N)!"),
        (re.compile(r'\bbreak\b'), "INV-A33", "NHẤT NIỆM VÔ PHÂN: Thoát vòng lặp nửa chừng phá vỡ tĩnh O(N)!"),
        (re.compile(r'[^"\']\s*\?[^"\']+:\s*[^"\']'), "INV-A33", "NHẤT NIỆM VÔ PHÂN: Cấm dùng Ternary (?:)! Khai triển về Math: a*(bool)+b*(!bool)"),
        (re.compile(r'#define\s+\w+\(.*?\)\s*for\s*\('), "INV-A33", "NHẤT NIỆM VÔ PHÂN: Cấm bọc `for` thành Macro để tạo rẽ nhánh ảo giác!"),
        (re.compile(r'&&'), "INV-A33-B", "NHẤT NIỆM VÔ PHÂN: Lệnh đoản mạch `&&` rẽ nhánh ngầm bị cấm! Dùng `&`."),
        (re.compile(r'\|\|'), "INV-A33-B", "NHẤT NIỆM VÔ PHÂN: Lệnh đoản mạch `||` rẽ nhánh ngầm bị cấm! Dùng `|`."),
    ]

    _metric_patterns = [
        (re.compile(r'\bwhile\s*\('), "INV-A33-WHILE", "METRIC A33: Vòng lặp `while` đang chờ thanh lọc để đảm bảo tuyến tính tuyệt đối."),
        (re.compile(r'\bfor\s*\('), "INV-A33-FOR", "METRIC A33: Theo dõi `for` để dọn dẹp các mầm mống rẽ nhánh động."),
    ]

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if file_path.startswith('kaya/vaca') and file_path.endswith(('.cpp', '.c', '.h', '.hpp')):
            for i, line in enumerate(content_lines):
                l_stripped = line.lstrip()
                if l_stripped.startswith('//') or l_stripped.startswith('*') or l_stripped.startswith('#'):
                    continue
                if l_stripped.startswith('} else if') or l_stripped.startswith('else if'):
                    continue # Đã dính 'if'
                
                # Máy chém FATAL
                for pat, rule_id, msg in self._fatal_patterns:
                    if pat.search(line):
                        v.append(Violation(rule_id, "HOẠI TỬ", file_path, i + 1, msg))
                
                # Radar cảnh báo METRIC
                for pat, rule_id, msg in self._metric_patterns:
                    if pat.search(line):
                        v.append(Violation(rule_id, "WARNING", file_path, i + 1, msg))
        return v

class AntiHardcodeTopology(AuditGate):
    gate_id = "INV-A17-V2"
    name = "Lưỡi Hái Anti-Hardcode (Physical Topology SSOT)"
    priority = 5

    _forbidden_patterns = [
        (re.compile(r'MANDALA_DEPTH'), "Phát hiện tàn dư 'MANDALA_DEPTH'. Topology phải được probe từ vật lý!"),
        (re.compile(r'MANDALA_FAN_OUT'), "Phát hiện tàn dư 'MANDALA_FAN_OUT'. Cấu trúc phải tự thích nghi!"),
        (re.compile(r'MANDALA_MAX_CELLS'), "Phát hiện tàn dư 'MANDALA_MAX_CELLS'. Trần cấu trúc phải do RAM quyết định!")
    ]

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        # Chỉ kiểm tra trong các file Rễ Citta
        if not file_path.startswith('citta/'):
            return []
        
        # Ngoại lệ cho genome định nghĩa struct
        if "soulbound_genome.hpp" in file_path:
            return []

        violations = []
        for i, line in enumerate(content_lines):
            if line.strip().startswith('//'): continue
            for pat, msg in self._forbidden_patterns:
                if pat.search(line):
                    violations.append(Violation(self.gate_id, "HOẠI TỬ", file_path, i + 1, msg))
        return violations
