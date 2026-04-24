#!/usr/bin/env python3
import os
import sys

BANNED_FILES = ['semantic_dictionary.json']
CURSED_KEYS = ['EMOTION_', 'INTENT_', 'TRONG_RONG', 'BUON_TUI', 'VUI_SUONG', 'SO_HAI', 'Sadness', 'Trust', 'Fear', 'Joy', 'Anger', 'Disgust', 'Anticipation', 'Surprise']

EXEMPT_REQUIRE_DIRS = ['maya/ayatana', 'scripts']
EXEMPT_REQUIRE_FILES = ['khong_gian.js']
CITTA_CORE_DIR = 'citta'

def is_exempt_from_require(root, file):
    path_unix = os.path.join(root, file).replace('\\', '/')
    for d in EXEMPT_REQUIRE_DIRS:
        if f"/{d}/" in path_unix or path_unix.startswith(f"{d}/") or path_unix.startswith(f"./{d}/"):
            return True
    if file in EXEMPT_REQUIRE_FILES:
        return True
    if '_history' in path_unix:
        return True
    return False

def audit_universe():
    errors = []
    print("[STRIKE_42] Bác bỏ Kỷ nguyên Lắp Ráp. Bắt đầu rà quét Cuống Rốn (Axiom 42)...")
    
    for root, _, files in os.walk('.'):
        path_norm = root.replace('\\', '/')
        if any(ignored in path_norm for ignored in ['node_modules', '.git', '_history', 'build', '_quarantine', 'magika_phase_1_raw', '_ai_sandbox']):
            continue

        # KIỂM DUYỆT HÌNH THÁI KAYA (Kaya Morphology Gate - Đơn Bào 4 Thể)
        if path_norm == './kaya' or path_norm == 'kaya':
            KAYA_WHITELIST = ['indriya', 'alaya', 'pratitya', 'kamma']
            for d in _:
                if d not in KAYA_WHITELIST and not d.startswith('.'):
                    errors.append(f"[ĐỘT BIẾN NHỤC THỂ] kaya/{d} là một cơ quan dị dạng! Kaya Đơn Bào chỉ cho phép 4 Tạng: indriya, alaya, pratitya, kamma.")
            for f_name in files:
                if f_name.endswith(('.cpp', '.hpp', '.h', '.c')):
                    errors.append(f"[MẠCH CHẢY RA NGOÀI] kaya/{f_name} là tệp vô thừa nhận. Cấm thả lỏng mạch máu ngoài rễ Nhục thể!")
            
        for file in files:
            full_path = os.path.join(root, file)
            path_unix = full_path.replace('\\', '/')
            
            if file in BANNED_FILES:
                errors.append(f"[DỊ GIÁO] Tệp từ vựng loài người '{path_unix}' vẫn tồn tại.")
                
            if file.endswith('.js'):
                try:
                    with open(full_path, 'r', encoding='utf-8') as f:
                        content = f.read()
                        if file != 'khong_gian.js' and not ('/ayatana/' in path_unix):
                            if '"path"' in content or "'path'" in content:
                                errors.append(f"[AXIOM 42 - VÔ HƯỚNG] {path_unix} tự phân giải Tọa độ ('path'). Chuyển vào Gateway!")
                            if '".json"' in content or "'.json'" in content or '"logs/' in content or "'logs/" in content or '".exe"' in content or "'.exe'" in content:
                                errors.append(f"[AXIOM 42 - VÔ HƯỚNG] {path_unix} chứa Hardcoded Tọa độ tĩnh. KhongGian là nơi duy nhất giữ tọa độ!")
                        if not is_exempt_from_require(root, file):
                            if 'require(' in content:
                                errors.append(f"[AXIOM 42 - CUỐNG RỐN] {path_unix} chứa 'require()'. Mọi tế bào phải Mù Lòa tọa độ!")
                except Exception:
                    pass

            if file.endswith(('.cpp', '.hpp', '.h', '.c')):
                try:
                    with open(full_path, 'r', encoding='utf-8') as f:
                        lines = f.readlines()
                        content = "".join(lines)
                        if '[QUAN_TRUYEN]' in content or 'stb_image.hpp' == file:
                            continue # Tệp đang Phẫu Thuật hoặc Nô Lệ STB (Đã bị bọc bùa tại cakkhu_stb), miễn trừ Máy Chém!

                        is_sensory = ('kaya/indriya/' in path_unix)
                        is_bardo = ('bardo/' in path_unix)
                        
                        for line_num, line in enumerate(lines, 1):
                            line_strip = line.strip()
                            # Chế độ Ngoại lệ cho những phần đang Rút xương (A16 Bypass)
                            is_bypassed = '[BYPASS_MATH]' in line_strip or '[QUAN_TRUYEN]' in line_strip or '[BYPASS_BRANCH]' in line_strip

                            if is_sensory or is_bardo:
                                if ('malloc(' in line_strip or 'new ' in line_strip) and not is_bypassed:
                                    errors.append(f"[DAO CẤM SẸO] {path_unix}:{line_num} chứa 'malloc/new'. Nhóm Giác quan CẤM lưu trữ State!")
                                if 'static ' in line_strip and not is_bypassed and not any(kw in line_strip for kw in ['static inline', 'static void', 'static int ', 'static const', 'static float', 'static char', 'static int32_t', 'static uint32_t', 'static int64_t', 'static uint8_t']):
                                    errors.append(f"[DAO CẤM SẸO] {path_unix}:{line_num} chứa 'static variable'. Nhóm Giác quan CẤM lưu trữ State!")
                                
                                # [DAO CHẶN NHÁNH] Zero-Branching Gate
                                if not is_bypassed and not line_strip.startswith('//'):
                                    if 'if (' in line_strip or 'if(' in line_strip:
                                        errors.append(f"[DAO CHẶN NHÁNH] {path_unix}:{line_num} chứa 'if'. Axiom 33 vi phạm: Rẽ nhánh logic!")
                                    if 'else' in line_strip:
                                        errors.append(f"[DAO CHẶN NHÁNH] {path_unix}:{line_num} chứa 'else'. Axiom 33 vi phạm: Rẽ nhánh logic!")
                                    if 'switch' in line_strip:
                                        errors.append(f"[DAO CHẶN NHÁNH] {path_unix}:{line_num} chứa 'switch'. Axiom 33 vi phạm: Rẽ nhánh logic!")
                                    if '?' in line_strip and ':' in line_strip: # Ternary operator
                                        errors.append(f"[DAO CHẶN NHÁNH] {path_unix}:{line_num} chứa '? :'. Axiom 33 vi phạm: Rẽ nhánh logic!")

                                if line_strip.startswith('#include'):
                                    if 'kaya/kamma/' in line_strip or 'kaya/alaya/' in line_strip:
                                        errors.append(f"[DAO CỘI TỬ] {path_unix}:{line_num} Nhìn lén Cơ bắp/Tạng phủ ({line_strip}). Yêu cầu Sensory Isolation tuyệt đối!")
                                    if '<math.h>' in line_strip and not is_bypassed:
                                        errors.append(f"[DAO CẤM THỨC] {path_unix}:{line_num} Học trộm <math.h>. Giác quan CẤM làm Toán học Tensor!")
                                    if '<string.h>' in line_strip:
                                        errors.append(f"[DAO VÔ NÃO] {path_unix}:{line_num} Dùng <string.h>. Giác quan mù lòa Ngôn ngữ tiếng người!")
                                
                                if 'strcmp' in line_strip:
                                    errors.append(f"[DAO VÔ NÃO] {path_unix}:{line_num} Chứa phân tích chuỗi strcmp. Anti-Semantic violated!")

                            if line_strip.startswith('#include') and not '<' in line_strip: # ignore stdlib like <vector>
                                if '../' in line_strip:
                                    errors.append(f"[AXIOM 42 - MÙ LÒA XÓA MỜ] {path_unix}:{line_num} chứa `#include \"../\"`. Cấm leo ngược Topology trên TOÀN LÃNH THỔ C++! (No Parent Rooting)")
                                if f"/{CITTA_CORE_DIR}/" in path_unix or path_unix.startswith(f"./{CITTA_CORE_DIR}/") or path_unix.startswith(f"{CITTA_CORE_DIR}/"):
                                    if 'bardo/' in line or 'maya/' in line or '_ai_sandbox/' in line or 'kaya/' in line:
                                        errors.append(f"[AXIOM 42 - CITTA MÙ] {path_unix}:{line_num} liếc mắt nhìn Ngoại Đạo ({line}). Citta mù lòa thế giới ngoài!")
                except Exception:
                    pass

            if file.endswith('.json'):
                try:
                    with open(full_path, 'r', encoding='utf-8') as f:
                        content = f.read()
                        for key in CURSED_KEYS:
                            if key in content:
                                errors.append(f"[THẾ TỤC] {path_unix} mang nhãn sinh học tĩnh '{key}'. Cấm Semantic!")
                except Exception:
                    pass

    if errors:
        print("\n".join(errors))
        print("\n[FATAL] Đoạn Đầu Đài Không Cảm Xúc vung xuống! Yêu cầu giải phẫu lập tức.")
        sys.exit(1)

    print("\n[PASS] Vũ Trụ Đẳng Hướng. Huyết mạch Citta và Maya hoàn toàn Tinh Khiết!")
    sys.exit(0)

if __name__ == '__main__':
    audit_universe()
