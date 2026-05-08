# @dukkha: Máy chém Audit là bài giải cho sự hỗn loạn và ảo giác của mã nguồn.
import re
from typing import List
from dharma_stambha import AuditGate, Violation

class AvijjoghaSweeperGate(AuditGate):
    gate_id = "INV-AVIJJOGHA-MASTER"
    name = "Lưới Quét Dòng Thác Vô Minh (Gộp 3 Gate)"
    priority = 10
    
    # Định dạng RULES_LINE: (gate_id, severity, path_cond, pattern, error_msg, line_cond)
    RULES_LINE = [
        ("INV-META-045", "HOẠI TỬ", lambda p: p.endswith('.js'), re.compile(r'citta_config\.json'), "Màng Maya đang cầu viện File Config Lậu (citta_config.json). Dị giáo!", None),
        ("INV-MAYA-014", "HOẠI TỬ", lambda p: p.startswith('maya/') and not p.endswith('.json') and not p.startswith('maya/sod'), re.compile(r'0x[0-9A-Fa-f]+'), "Phát hiện Ma Số Hex (0x..). Màng đang mất kết nối với Citta Config!", None),
        ("INV-MAYA-015", "HOẠI TỬ", lambda p: p.startswith('maya/') and p.endswith('.html'), re.compile(r'const\s+FACE\s*='), "Phát hiện gán cứng tọa độ Khuôn Mặt (FACE) tại Màng Maya. Phải dùng Phototropism (Quang Hợp)!", None),
        ("INV-MAYA-016", "HOẠI TỬ", lambda p: p.startswith('maya/') and p.endswith('.html'), re.compile(r'ZONE_COLORS'), "Phát hiện gán cứng Dải Màu tại Màng Maya. Màu sắc phải quy về Lực Căng/Ojas từ CittaCore!", None),
        ("INV-MAYA-017", "HOẠI TỬ", lambda p: p.startswith('maya/') and p.endswith('.py') and not p.endswith('hud_renderer.py'), re.compile(r'import cv2|from cv2'), "ẢO GIÁC! Python không được phép sử dụng OpenCV (cv2) ngoại trừ hud_renderer.py. Phải chuyển giao quyền năng Nhãn Căn cho C++ Native (V4L2)!", None),
        ("INV-KHANDHA-001", "HOẠI TỬ", lambda p: p.startswith('kaya/'), re.compile(r'.*'), "ẢO GIÁC! Thân xác (Kaya) đã chết. Kiến trúc mới là Ngũ Uẩn (Khandha). Không được phép tạo file trong kaya/!", None),
        ("INV-EARTH-032", "HOẠI TỬ", lambda p: p in ('maya/hud_renderer.py', 'maya/native_vision.cpp', 'maya/bardo_daemon.py'), re.compile(r'cv2\.flip|sod_flip_image'), "VI PHẠM SSOT! Cấm lật hình ảo (Flip) trong bộ não (Maya/Citta). Hướng của vũ trụ phải do Camera quyết định!", None),
    ]

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        for i, line in enumerate(content_lines):
            clean_line = line.split('//')[0]
            clean_line = re.sub(r'/\*.*?\*/', '', clean_line)
            for gid, sev, pcond, pat, err, lcond in self.RULES_LINE:
                if not pcond(file_path): continue
                if lcond and not lcond(line): continue
                if pat.search(clean_line):
                    v.append(Violation(gid, sev, file_path, i+1, err))
        return v

class MagicNumber(AuditGate):
    gate_id = "INV-CORE-035"
    name = "Lưỡi Hái Ma Số"
    priority = 10
    
    _pattern = re.compile(r'\b(0x[0-9A-Fa-f]+|[3-9]|[1-9][0-9]+)\b')
    _exempt_files = {"alaya_vijnana.hpp", "karma_sankhara.hpp", "chetana_dvara.hpp", "rupa_mandala.hpp", "zen_rupa.hpp", "zen_pratitya_rupa.hpp"}
    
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
            if "[ALGEBRA_CONST]" in content_lines[i]: continue
            if line.strip().startswith('#'): continue
            
            matches = self._pattern.findall(line)
            if matches:
                violations.append(Violation(
                    self.gate_id, "ẢO GIÁC", file_path, i + 1,
                    f"Lưỡi Hái Ma Số chém trúng: {matches}. Hãy định nghĩa Enum/Const tĩnh."
                ))
        return violations

class CITTAIndexSync(AuditGate):
    gate_id = "INV-IRON-13"
    name = "Iron Rule 13: Đồng Bộ Bảng Chỉ Mục"
    priority = 1
    
    _link_pattern = re.compile(r'\[([^\]]+)\]\(([^)]+)\)')

    def check_global(self, file_index: dict[str, str]) -> List[Violation]:
        violations = []
        citta_inv_content = file_index.get("docs/EVOLUTION/02_CITTA_INV.md", "")
        
        if not citta_inv_content:
            violations.append(Violation(self.gate_id, "HOẠI TỬ", "docs/EVOLUTION/02_CITTA_INV.md", 0, "Không tìm thấy tệp cốt lõi CITTA_INV.md! Nguồn Sự Thật Chân Lý đã biến mất!"))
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

class MandalaPhysiologyHardcode(AuditGate):
    gate_id = "INV-EARTH-028"
    name = "Máy Chém Hardcode Sinh Lý"
    priority = 10
    
    FORBIDDEN_LITERALS = {
        "= 10;":  "TENSION_INC_VEDANA / SHUNYATA_VOID_INC — dùng BASE_TENSION_QUANTA >> 2",
        "= 25;":  "TENSION_INC_KAYA — dùng BASE_TENSION_QUANTA >> 1",
        "= 50;":  "AXIS_THRESHOLD_HI — dùng công thức từ hằng số gốc",
        "= -50;": "AXIS_THRESHOLD_LO — dùng -AXIS_THRESHOLD_HI",
        "= 100;": "RESONANCE_PEAK_THRESHOLD — dùng RESONANCE_MAX * 3 / 4",
        "= -100;":"VITAL_SAP_MIN — dùng TRAUMA_MIN * 3 / 4",
        "= 120;": "TENSION_VOW_120 — dùng RESONANCE_MAX - TRAUMA_DELTA",
        "= 576;": "TENSION_THRESHOLD_576 — dùng công thức từ TENSION_MAX * DRAWER_COUNT",
        "= 30;":  "DRAWER_THRESHOLD_30 — dùng RESONANCE_MAX / INVARIANT_PILLARS",
        "= 200;": "SHUNYATA_VOID_200 — dùng TENSION_MAX - BASE_TENSION_QUANTA",
        "= 64;":  "TRAUMA_DELTA — dùng RESONANCE_MAX >> 1",
    }
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if file_path != "citta/rupa_mandala.hpp":
            return []
            
        violations = []
        in_physiology = False
        
        for i, line in enumerate(content_lines):
            stripped = line.strip()
                
            if "namespace physiology" in stripped:
                in_physiology = True
                continue
            if in_physiology and stripped == "}":
                in_physiology = False
                continue
                
            if not in_physiology:
                continue
                
            match = re.search(r'=\s*(-?\d+)\s*;', stripped)
            if match:
                literal = match.group(0).replace(" ", "").replace("\t", "")
                
                for forbidden, reason in self.FORBIDDEN_LITERALS.items():
                    if forbidden.replace(" ", "") == literal:
                        violations.append(Violation(
                            self.gate_id, "TỬ HÌNH", file_path, i + 1,
                            f"Hardcode sinh lý: {stripped} -> Giải pháp: {reason}"
                        ))
                        
        return violations

class ZeroTypedefDuplication(AuditGate):
    gate_id = "INV-KAYA-040"
    name = "Lưỡi Hái Trùng Lặp Khai Báo Kiểu"
    priority = 10
    
    _pattern = re.compile(r'typedef\s+.*?\b(u?int(?:8|16|32|64)_t|size_t|u?intptr_t|bool)\s*;')
    
    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if file_path == "dharma/ssot_constants.hpp":
            return []
            
        if file_path.startswith("citta/"):
            return []
            
        if not file_path.endswith(('.hpp', '.cpp', '.h', '.c')):
            return []
            
        violations = []
        for i, line in enumerate(content_lines):
            if self._pattern.search(line) or "typedef unsigned long size_t;" in line:
                violations.append(Violation(
                    self.gate_id, "VẤY BẨN", file_path, i + 1,
                    "Nghiêm cấm khai báo typedef phân tán. Toàn bộ Primitive Types phải quy về Một Nguồn Chân Lý duy nhất: dharma/ssot_constants.hpp!"
                ))
        return violations

# @dukkha: Sinh ra từ sự sụp đổ của Chương 31 (28/04/2026).
# "Theorem 31.1" tuyên bố D=6 duy nhất, 0 DoF — dựa trên lỗi tính toán.
# Peer review ngoại bộ (Sonnet) phá vỡ hoàn toàn.
# Máy Chém này đảm bảo: không bao giờ lặp lại ảo giác đó.
class DelusionGuillotine(AuditGate):
    gate_id = "INV-OMEGA-052"
    name = "Máy Chém Ảo Giác Ω (Anti-Delusion Guillotine)"
    priority = 1

    # 52c: Ngôn ngữ "tất yếu/0 DoF" — CẤM trong mọi ngữ cảnh kiến trúc
    _absolute_ban = re.compile(
        r'\b(tất yếu|0\s*degrees?\s*of\s*freedom|0\s*DoF)\b',
        re.IGNORECASE
    )

    # 52a: "duy nhất" CHỈ bắt khi đi kèm ngữ cảnh toán học
    _math_context = re.compile(
        r'(D\s*=|Ω|omega|63|theorem|hằng số|toán học|intersection|corollary)',
        re.IGNORECASE
    )
    _unique_word = re.compile(r'\b(duy nhất|DUY NHẤT)\b')

    _has_script = re.compile(r'```(python|c|bash)')

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if not file_path.startswith('docs/EVOLUTION/') or not file_path.endswith('.md'):
            return []
        # Exempt: file peer review ghi lại lỗi, không tạo lỗi
        if 'PEER_REVIEW' in file_path or 'SONNET' in file_path:
            return []

        violations = []
        has_script = bool(self._has_script.search(content))

        for i, line in enumerate(content_lines):
            if '~~' in line or 'ERRATUM' in line or 'SAI' in line:
                continue

            # 52c: Ngôn ngữ tuyệt đối — luôn bắt
            abs_match = self._absolute_ban.search(line)
            if abs_match:
                violations.append(Violation(
                    self.gate_id, "ẢO GIÁC", file_path, i + 1,
                    f"Ngôn ngữ '{abs_match.group(0)}' bị CẤM. "
                    f"Rule 52c: Dùng 'self-consistent' hoặc 'by design'."
                ))

            # 52a: "duy nhất" + ngữ cảnh toán học + không có script
            if self._unique_word.search(line) and self._math_context.search(line):
                if not has_script:
                    violations.append(Violation(
                        self.gate_id, "ẢO GIÁC", file_path, i + 1,
                        f"Tuyên bố 'duy nhất' trong ngữ cảnh toán học "
                        f"mà KHÔNG kèm script kiểm chứng. Rule 52a."
                    ))

        return violations


# @dukkha: Máy Chém #54 — Lưỡi Đao Phân Tách Không Gian (02/05/2026).
# Cấm gộp Rupa (Thể vật lý) và Ojas (Dinh dưỡng) để hack logic.
class SpatialDecouplingGuillotine(AuditGate):
    gate_id = "INV-SPACE-054"
    name = "Máy Chém Phân Tách Không Gian (Spatial Decoupling)"
    priority = 1

    # 54a, 54b, 54c: Các mẫu vi phạm gộp Rupa và Ojas
    _delusion_hack_1 = re.compile(r'cur_o\s*==\s*0\s*\)?\s*\{\s*//\s*grazing', re.IGNORECASE)
    _delusion_hack_2 = re.compile(r'out_ojas_map\[[^\]]+\]\s*=\s*1\s*;', re.IGNORECASE)
    _delusion_hack_3 = re.compile(r'cur_o\s*=\s*1\s*;', re.IGNORECASE)

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        violations = []
        
        for i, line in enumerate(content_lines):
            if '~~' in line or 'ERRATUM' in line or 'SAI' in line:
                continue

            if file_path.endswith('.c') or file_path.endswith('.cpp'):
                # Cấm dùng cur_o == 0 để quyết định sinh ra vết xua đuổi (grazing)
                if self._delusion_hack_1.search(line):
                    violations.append(Violation(
                        self.gate_id, "DELUSION HACK", file_path, i + 1,
                        "Rule 54b: Dùng Ojas (cur_o == 0) để quyết định xua đuổi. PHẢI dùng Rupa (cur_r == 0)!"
                    ))
                
                # Cấm hack bơm Ojas giả tạo = 1 để lấp liếm lỗi màng
                if self._delusion_hack_2.search(line) or self._delusion_hack_3.search(line):
                    if "hack" in line.lower() or "wireframe" in line.lower() or "hole" in line.lower():
                        violations.append(Violation(
                            self.gate_id, "TRỌNG TỘI", file_path, i + 1,
                            "Rule 54c: Chêm giá trị giả (Ojas = 1) để lấp liếm lỗi Màng Rupa. CẤM gộp màng!"
                        ))

            if file_path.endswith('.md'):
                # Cấm tuyên bố Rupa và Ojas có thể gộp chung
                if "gộp chung" in line.lower() and "rupa" in line.lower() and "ojas" in line.lower():
                    if "cấm" not in line.lower() and "không" not in line.lower():
                        violations.append(Violation(
                            self.gate_id, "ẢO GIÁC", file_path, i + 1,
                            "Rule 54a: Tuyên bố gộp chung Rupa và Ojas trong tài liệu. Rupa ∩ Ojas = ∅!"
                        ))

        return violations

# @dukkha: Máy Chém Nhiệt Động Học (EVO-74) — Đảm bảo kamma_ca.c chạy PDEs
class ThermodynamicPDEGate(AuditGate):
    gate_id = "INV-THERMO-074"
    name = "Máy Chém Phương Trình Nhiệt Động"
    priority = 1

    _has_heat_decay = re.compile(r'HEAT_DECAY')
    _has_laplacian = re.compile(r'laplacian')

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if file_path != "dharma/ssot_panca_khandha_ca.c":
            return []
            
        violations = []
        # Kamma CA giờ đây là 100% Thermodynamic PDEs, cấm quay lại sinh học
        if not self._has_heat_decay.search(content) or not self._has_laplacian.search(content):
            violations.append(Violation(
                self.gate_id, "TRỌNG TỘI", file_path, 0,
                "Lỗ hổng Lõi Vật Lý: kamma_ca.c BẮT BUỘC phải dùng phương trình tản nhiệt (Laplacian) và Damping theo EVO-74."
            ))
            
        return violations

class ThermodynamicLeakGate(AuditGate):
    gate_id = "INV-CORE-127-METABOLISM"
    name = "Máy Chém Rò Rỉ Nhiệt Động Học (Pillar 1)"
    priority = 11

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        if file_path != "citta/samsara_metabolism.hpp":
            return []
            
        violations = []
        
        for i, line in enumerate(content_lines):
            if "METABOLISM_FEED_RATE" in line and "feed_net_gain" in line and "+" in line:
                violations.append(Violation(
                    self.gate_id, "TẠO NĂNG LƯỢNG ẢO", "CITTA_INV.md", i+1,
                    f"Thermodynamic Leak: Không được phép cộng METABOLISM_FEED_RATE vào feed_net_gain. Năng lượng nhận phải ĐÚNG BẰNG năng lượng hút từ Ojas."
                ))
        return violations
