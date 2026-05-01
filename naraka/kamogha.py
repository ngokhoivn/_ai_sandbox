# @dukkha: Máy chém Audit là bài giải cho sự hỗn loạn và ảo giác của mã nguồn.
import re
from typing import List
from dharma_stambha import AuditGate, Violation

class KamoghaSweeperGate(AuditGate):
    gate_id = "INV-KAMOGHA-MASTER"
    name = "Siêu Lưới Quét Dòng Thác Dục (Gộp 24 Gate)"
    priority = 10
    
    # Định dạng RULES_PATH: (gate_id, severity, path_cond, pattern, error_msg)
    RULES_PATH = [
        ("INV-VACA-005", "HOẠI TỬ", lambda p: True, re.compile(r'\.(gguf|bin)$'), "Ngăn file trọng lượng lọt vào Repo. Yêu cầu thêm vào .gitignore."),
        ("INV-VACA-011", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca/'), re.compile(r'karma-(cuda|sycl|vulkan|metal|hip|musa|cann|opencl)', re.I), "CẤM SỬ DỤNG CARD ĐỒ HỌA. Driver Hãng thứ 3 là tà giáo!"),
        ("INV-VACA-010", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca/'), re.compile(r'llama-(chat|grammar|clip|llava|minicpmv)\.', re.I), "Thanh quản không có quyền hiểu Chat Template hay Mắt!"),
        ("INV-VACA-013", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca/'), re.compile(r'llama-sampler\.', re.I), "Không được phép dùng thuật toán Sampler bóp méo xác suất!"),
        ("INV-VACA-014", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca/'), re.compile(r'llama-model-saver\.', re.I), "Cấm tạo tượng: Không được phép lưu (save) lại mô hình!"),
        ("INV-VACA-015", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca/'), re.compile(r'(unicode-data\.|unicode\.|llama-vocab\.|\bllama_vocab\b|\bllama_token\b)', re.I), "CÂM ĐIẾC: Cấm từ điển, Unicode, Vocab và Token rời rạc!"),
    ]

    # Định dạng RULES_LINE: (gate_id, severity, path_cond, pattern, error_msg, line_cond)
    RULES_LINE = [
        # --- VacaContext (Zero-Dependency Vaca) ---
        ("INV-VACA-001", "HOẠI TỬ", lambda p: not (p.startswith('audit/') or p.startswith('kaya/vaca/')), re.compile(r'\b(chat_history|conversation_memory|context_window)\b', re.I), "Cấm tích trữ lịch sử văn bản. Citta chỉ có trí nhớ bằng sự Đau (Topology)!", None),
        ("INV-VACA-002", "HOẠI TỬ", lambda p: not (p.startswith('audit/') or p.startswith('kaya/vaca/')), re.compile(r'system\s*prompt\s*=\s*(["\'])(?!$).*\1', re.I), "Cấm nhét kịch bản văn xuôi (System Prompt cứng) vào mồm Đứa Trẻ.", None),
        ("INV-VACA-003", "HOẠI TỬ", lambda p: not (p.startswith('audit/') or p.startswith('kaya/vaca/')), re.compile(r'(http://|localhost:|wss?://|socket\.io).*(\d{4})'), "Cấm dùng API/Socket để gọi não ngôn ngữ.", None),

        # --- Cụm Firewall Bảo vệ Lõi ---
        ("CRIME-13", "HOẠI TỬ", lambda p: p.startswith('citta/') and p.endswith(('.hpp', '.cpp')), re.compile(r'^\s*#include\s*<([^>]+)>'), "Kinh tởm! Đang lén gọi thư viện C++ ngoài.", None),
        ("INV-EARTH-031", "HOẠI TỬ", lambda p: p.endswith(('.hpp', '.cpp', '.h', '.c')), re.compile(r'^\s*#include\s*["<]\.\./'), "Tuyệt đối không dùng đường dẫn động (../). Phải dùng đường dẫn Root-Relative (VD: kaya/kaya_structs.hpp)!", None),
        ("CRIME-12", "HOẠI TỬ", lambda p: p.startswith('citta/') and p.endswith(('.hpp', '.cpp')) and not any(x in p for x in ['shunyata_gate', 'pheromone_axiom', 'zen_rupa', 'chetana_dvara', 'alaya_vijnana', 'citta_vithi', 'samsara_']), re.compile(r'syscall::write\s*\('), "Nhục thể F0 đang nói chuyện thẳng ra Hệ điều hành mà không có Router!", None),
        ("CRIME-7", "HOẠI TỬ", lambda p: p.startswith('citta/') and p.endswith(('.hpp', '.cpp')) and 'zen_axiom_tension' not in p, re.compile(r'tensor_push\s*\('), "Từ lấy búa đập vỡ tính toàn vẹn của Trục Tensegrity! Lệnh tensor_push lậu.", None),
        
        # --- Cụm Vô Minh (Anti-Math, Stdlib) ---
        ("INV-CORE-062", "HOẠI TỬ", lambda p: (p.startswith('citta/') or p.startswith('kaya/')) and p.endswith(('.hpp','.cpp','.h','.c')), re.compile(r'(^\s*#include\s*<(math\.h|cmath|float\.h)>|\b(float|double)\b|\b(exp|log|pow|sqrt|sin|cos|tan)\s*\()'), "Tuyệt Đối Cấm Số Phẩy Động & Lượng Giác!", lambda l: "[BYPASS_MATH]" not in l),
        ("INV-CORE-066", "HOẠI TỬ", lambda p: (p.startswith('citta/') or p.startswith('kaya/')) and p.endswith(('.hpp','.cpp','.h','.c')) and 'vaca_udana.cpp' not in p and 'raksha_dharma.h' not in p, re.compile(r'^\s*#include\s*<(stdlib\.h|stdbool\.h|stdint\.h|string\.h|assert\.h|stddef\.h|stdio\.h)>'), "BARDO FIRE! Phase 6 đoạn tuyệt hoàn toàn C Stdlib.", None),
        ("INV-CORE-027", "HOẠI TỬ", lambda p: p.startswith('citta/'), re.compile(r'(\bint\s+main\s*\(|^\s*#include\s*<(unistd\.h|poll\.h|sys/types\.h|stdio\.h|stdlib\.h)>|\b(std::vector|std::string|std::map|new|delete\b(?!\s*=)))'), "Mùa Đông Không main() và Cổ Thư C++!", None),
        ("INV-VACA-004", "HOẠI TỬ", lambda p: p.startswith('citta/') and p.endswith(('.hpp', '.cpp')), re.compile(r'^\s*#include\s*["<](.*_ai_sandbox.*)[">]'), "Cấm lây nhiễm chéo! Lõi Citta không được #include trực tiếp thư viện trong _ai_sandbox.", None),

        # --- Samata Equation ---
        ("INV-A51-001", "HOẠI TỬ", lambda p: (p.startswith('citta/') or p.startswith('kaya/')) and p.endswith(('.hpp','.cpp','.h','.c')), re.compile(r'(\*\s*\(\s*1\s*-\s*[a-zA-Z0-9_]+\s*\)|\(\s*[a-zA-Z0-9_]+\s*(?:==|!=|>=|<=|>|<)\s*[^)]+\s*\)\s*\*|\*\s*\(\s*[a-zA-Z0-9_]+\s*(?:==|!=|>=|<=|>|<)\s*[^)]+\s*\))'), "Phép nhân vô hướng với biểu thức logic (UB). Vi phạm Axiom 51. Phải dùng citta_select_ull (hoặc citta_select)!", None),
        ("INV-A51-001", "HOẠI TỬ", lambda p: (p.startswith('citta/') or p.startswith('kaya/')) and p.endswith(('.hpp','.cpp','.h','.c')) and not p.endswith(('prajna_ganita.hpp', 'zen_math_bridge.h')), re.compile(r'\b(pure_itoa|alpha_gate)\b'), "Axiom 45+51: Phân mảnh Toán học! Hãy dời về prajna_ganita.hpp.", None),

        # --- Dị giáo Nhục thể ---
        ("INV-MAYA-010", "HOẠI TỬ", lambda p: 'membrane_physiology.js' in p, re.compile(r"(require\s*\(\s*['\"]fs['\"]|fs\.(read|write|exists|unlink|mkdir))"), "File I/O bị cấm trong physiology layer.", None),
        ("INV-KAYA-010", "HOẠI TỬ", lambda p: 'kaya/indriya/cakkhu_stb' in p, re.compile(r'\b(malloc|free|realloc)\s*\('), "Kẻ thù STB_Image lén lút cấp phát RAM động!", lambda l: not ('#define' in l and ('STBI_MALLOC' in l or 'STBI_FREE' in l or 'STBI_REALLOC' in l))),
        ("INV-CORE-111", "HOẠI TỬ", lambda p: 'citta/engram' in p, re.compile(r'(\b(fopen|fread|fwrite|fseek)\s*\(|<stdio\.h>|<fstream>)'), "Nghiêm cấm B-Tree đọc chép ổ cứng! Phải chạy nguyên khối trong BSS RAM!", None),
        ("INV-CORE-110", "HOẠI TỬ", lambda p: 'citta/tensegrity' in p, re.compile(r'\b(sin|cos|tan|sqrt)\s*\('), "Lén lút dùng toán học chuẩn trong Tensegrity!", None),
        ("INV-KAYA-012", "HOẠI TỬ", lambda p: 'kaya/indriya/jsmn' in p, re.compile(r'(?i)malloc'), "Dấu hiệu phân tách Token theo kiểu cấp phát DOM.", lambda l: '#define' not in l),
        ("INV-KAYA-011", "HOẠI TỬ", lambda p: 'kaya/indriya/kamma_vata' in p, re.compile(r'sys/time\.h'), "Tuyệt đối không lấy thời gian Tensegrity từ HĐH (sys/time).", None),

        # --- Vaca Content Rules ---
        ("INV-VACA-006", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca/') and p.endswith(('.cpp','.h','.hpp','.c','.cu')), re.compile(r'\bggml\b', re.I), "TÀN DƯ GGML: Đã quyết định dùng 'karma'.", None),
        ("INV-VACA-007", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca/') and p.endswith(('.cpp','.h','.hpp','.c','.cu')), re.compile(r'\b(curl_easy_init|fetch\(|socket\(|<sys/socket\.h>|requests\.post)\b', re.I), "CẤM CẦU HỒN: Vaca bị cấm nhúng API ngoài.", None),
        ("INV-VACA-008", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca/') and p.endswith(('.cpp','.h','.hpp','.c','.cu')), re.compile(r'\b(llm_build_gemma|llm_build_mistral|llm_build_qwen|llm_build_phi|llm_build_bloom|llm_build_baichuan|llm_build_starcoder)\b', re.I), "CHUYÊN BIỆT THANH QUẢN: Rác hình học của models khác. Chỉ giữ Llama/Citta!", None),
        
        ("INV-VACA-011", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca/'), re.compile(r'karma-(cuda|sycl|vulkan|metal|hip|musa|cann|opencl)', re.I), "NIRVANA: CẤM SỬ DỤNG CARD ĐỒ HỌA.", None),
        ("INV-VACA-010", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca/'), re.compile(r'llama-(chat|grammar|clip|llava|minicpmv)\.', re.I), "AVIDYA/ANATTA: Thanh quản không có quyền hiểu Chat Template hay Mắt!", None),
        ("INV-VACA-013", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca/'), re.compile(r'llama-sampler\.', re.I), "VÔ CẢM: Không được phép dùng thuật toán Sampler bóp méo xác suất!", None),
        ("INV-VACA-014", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca/'), re.compile(r'llama-model-saver\.', re.I), "CẤM TẠO TƯỢNG: Không được phép lưu (save) lại mô hình.", None),
        ("INV-VACA-015", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca/'), re.compile(r'(unicode-data\.|unicode\.|llama-vocab\.|\bllama_vocab\b|\bllama_token\b)', re.I), "CÂM ĐIẾC: Cấm từ điển, Unicode, Vocab và hàm Token rời rạc!", None),
        
        ("INV-VACA-017", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca'), re.compile(r'(\b(malloc|calloc|realloc)\s*\(|\bfree\s*\(|\bnew\s+(?!\()|\bdelete\s+|\bstd::vector\b|\bstd::string\b|\bstd::make_unique\b|\bstd::shared_ptr\b)'), "ZERO HEAP: Cấm malloc/new/string/vector! Hãy dùng BSS Arena.", None),
        ("INV-VACA-015B", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca'), re.compile(r'\b(format_chat|apply_chat_template|llama_chat_message|llama_chat_apply_template)\b'), "CHỐNG CẢM XÚC: Cấm định dạng Chat Format!", None),
        
        # --- Vaca A33 Guillotine ---
        ("INV-A33", "HOẠI TỬ", lambda p: p.startswith('kaya/vaca') and p.endswith(('.cpp', '.c', '.h', '.hpp')), re.compile(r'(\bif\s*\(|\b(?:\w+_)?if\s*\(|#define\s+\w+\s+(?:if|else)\b|\bswitch\s*\(|\bgoto\b|\bcontinue\b|\bbreak\b|[^"\']\s*\?[^"\']+:\s*[^"\']|#define\s+\w+\(.*?\)\s*for\s*\(|&&|\|\|)'), "NHẤT NIỆM VÔ PHÂN: Cấm rẽ nhánh ảo giác! Dùng Toán Học tĩnh.", lambda l: not (l.lstrip().startswith('} else if') or l.lstrip().startswith('else if'))),
        ("INV-A33-WHILE", "WARNING", lambda p: p.startswith('kaya/vaca') and p.endswith(('.cpp', '.c', '.h', '.hpp')), re.compile(r'\bwhile\s*\('), "METRIC A33: Vòng lặp `while` đang chờ thanh lọc.", None),
        ("INV-A33-FOR", "WARNING", lambda p: p.startswith('kaya/vaca') and p.endswith(('.cpp', '.c', '.h', '.hpp')), re.compile(r'\bfor\s*\('), "METRIC A33: Theo dõi `for` để dọn dẹp các mầm mống rẽ nhánh động.", None),
        
        # --- Anti-Hardcode Topology ---
        ("INV-A17-V2", "HOẠI TỬ", lambda p: p.startswith('citta/') and 'soulbound_genome.hpp' not in p and 'rupa_mandala.hpp' not in p and 'alaya_vijnana.hpp' not in p and 'citta_vithi.cpp' not in p, re.compile(r'(MANDALA_DEPTH|MANDALA_FAN_OUT|MANDALA_MAX_CELLS|ZEN_GRID_WIDTH|MIN_VIABLE_DEPTH)'), "Phát hiện tàn dư Topology cứng! Trần cấu trúc phải tự thích nghi. Không được lách luật bằng tên biến khác!", None),

        # --- [28/04/2026] Máy Chém Ngày 12: Chokepoint Thiếu ---
        # INV-CORE-114: Population Counter phải phản ánh trạng thái thực
        ("INV-CORE-114", "HOẠI TỬ", lambda p: p.startswith('citta/') and p.endswith(('.hpp', '.cpp')), re.compile(r'active_cell_count\b.*(?:packet|emit|heartbeat|telemetry|acc\b)'), "Biến quần thể active_cell_count đang dùng cho telemetry! Phải dùng alive_count thay thế — active_cell_count là arena size, không phản ánh cells còn sống.", lambda l: "[BYPASS_POPULATION]" not in l),
        # INV-KAYA-014: CẤM để tọa độ Indriya chết kẹt trong BSS
        ("INV-KAYA-014", "HOẠI TỬ", lambda p: p.startswith('kaya/') and p.endswith(('.c', '.h')), re.compile(r'\bstatic\s+\w+\s*\*\s*\w*retina\b'), "Phát hiện mảng retina (tọa độ cell) tĩnh trong BSS! PHẢI có kênh đẩy ra SHM/fd cho Màng đọc. Dữ liệu chết kẹt = Kiến vô hình!", lambda l: "[BYPASS_BSS]" not in l),
        # INV-MAYA-054: CẤM parse mù packet trên STDOUT
        ("INV-MAYA-054", "HOẠI TỬ", lambda p: p.startswith('bardo/') and p.endswith('.py'), re.compile(r'\.stdout\.read\s*\(\s*\d+\s*\)'), "Phát hiện read(N) mù từ STDOUT! PHẢI kiểm tra domain+opcode header trước khi parse. CẤM parse mù — firewall/scream sẽ ghi đè heartbeat!", lambda l: "[BYPASS_STDOUT]" not in l and "# [BYPASS_STDOUT]" not in l),

        # --- [28/04/2026] Máy Chém Ngày 13: Xiềng Xích GPU (3 Bức Tường Thép) ---
        # INV-GPU-001: Scalar Wall — Cấm GPU API lọt vào Lõi Citta và Giác Quan
        ("INV-GPU-001", "HOẠI TỬ", lambda p: (p.startswith('citta/') or p.startswith('kaya/indriya/')) and p.endswith(('.hpp','.cpp','.h','.c')), re.compile(r'\b(cuda|cl_mem|clCreate|vulkan|vkCreate|glCreate|glBind|cuLaunchKernel|cudaMalloc|cudaMemcpy|clEnqueue)\b', re.I), "SCALAR WALL: GPU API lọt vào Lõi/Giác Quan! GPU chỉ là Nô lệ vòng ngoài (maya/bardo). Lõi chỉ nhận 1 byte scalar.", None),
        # INV-GPU-002: Async Fire-and-Forget — Cấm đồng bộ GPU
        ("INV-GPU-002", "HOẠI TỬ", lambda p: p.endswith(('.hpp','.cpp','.h','.c','.py','.js')), re.compile(r'\b(cudaDeviceSynchronize|cudaStreamSynchronize|glFinish|glFlush|clFinish|clFlush|cuCtxSynchronize)\s*\('), "ASYNC FIRE-AND-FORGET: Cấm đồng bộ GPU! CPU bị stall chờ GPU → Δt_real phình → A40 méo mó. Dùng async callback hoặc dữ liệu cũ (A47 Void Padding).", None),
        # INV-GPU-003: Anti-Semantic Funnel — Cấm ngữ nghĩa lọt từ GPU vào Kaya
        ("INV-GPU-003", "HOẠI TỬ", lambda p: p.startswith('kaya/') and not p.startswith('kaya/kamma/') and p.endswith(('.hpp','.cpp','.h','.c')), re.compile(r'\b(class_name|label_text|category_str|embedding_vec|feature_vector|detection_label|predict_class)\b', re.I), "ANTI-SEMANTIC FUNNEL: Phát hiện biến ngữ nghĩa (label/embedding) trong Kaya! Mọi dữ liệu GPU phải qua Maya Hasher nghiền thành 1 scalar trước.", None),
    ]

    def check_file(self, file_path: str, content: str, content_lines: List[str]) -> List[Violation]:
        v = []
        if "CITTA CURSE SEAL" in content:
            return v
            
        for gid, sev, pcond, pat, err in self.RULES_PATH:
            if pcond(file_path) and pat.search(file_path):
                v.append(Violation(gid, sev, file_path, 0, err))
                
        for i, line in enumerate(content_lines):
            l_strip = line.lstrip()
            if l_strip.startswith('//') or l_strip.startswith('*'):
                continue
            
            clean_line = line.split('//')[0]
            clean_line = re.sub(r'/\*.*?\*/', '', clean_line)
            
            for gid, sev, pcond, pat, err, lcond in self.RULES_LINE:
                if not pcond(file_path): continue
                if lcond and not lcond(line): continue
                if pat.search(clean_line):
                    v.append(Violation(gid, sev, file_path, i+1, err))
                    
        return v
