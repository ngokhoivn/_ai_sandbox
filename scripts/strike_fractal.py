#!/usr/bin/env python3
"""
Ouroboros Strike 009: The Fractal Guillotine (Anti-Hardcode)
Trảm quyết bất kỳ đoạn mã hạt giống nào cố tình nhét Hằng số Sinh học (Enum, Vị giác, Thị Giác).
"""

import os
import sys
import re

TARGET_DIRS = ["citta", "docs/SANDBOX/vaca_final"]

# Những từ khóa bị nguyền rủa
CURSED_PATTERNS = [
    r'\benum class\b',           # Không được phép dùng C++ enum class để thiết lập quy tắc tĩnh
    r'\benum\s+(?!karma_)(?!\s*\{)', # Cấm enum tường minh ở các concept sinh học, ngoại trừ C11 math layer (karma_)
    r'\bsweet\b',                # Ngọt là nhận thức, không phải string hardcode
    r'\bbitter\b',               # Đắng
    r'\bsour\b',                 # Chua
    r'\btaste\b',                # Vị giác
    r'\bcolor\b',                # Màu sắc
    r'\bred\b|\bblue\b|\byellow\b|\bgreen\b', # Các màu sắc (tính từ thị giác)
]

def scan_file(filepath):
    errors = []
    with open(filepath, 'r', encoding='utf-8') as f:
        try:
            content = f.readlines()
        except UnicodeDecodeError:
            return errors
            
    for i, line in enumerate(content):
        # Bỏ qua dòng comment
        if line.strip().startswith('//') or line.strip().startswith('/*') or line.strip().startswith('*'):
            continue
            
        line_lower = re.sub(r'\s+', ' ', line.lower())
        for pattern in CURSED_PATTERNS:
            if re.search(pattern, line_lower):
                errors.append(f"Dòng {i+1}: Dị giáo bị phát hiện '{pattern}' -> {line.strip()}")
                
    return errors

def run_inspection():
    print(f"[STRIKE_009] Bắt đầu phán xét {TARGET_DIRS}...")
    total_violations = 0
    
    for d in TARGET_DIRS:
        if not os.path.exists(d):
            print(f"Cảnh báo: Thư mục {d} không tồn tại.")
            continue
            
        for root, _, files in os.walk(d):
            for filename in files:
                if filename.endswith(('.h', '.hpp', '.c', '.cpp')):
                    filepath = os.path.join(root, filename)
                    violations = scan_file(filepath)
                    if violations:
                        print(f"\n[PHẠM QUY] {filepath}")
                        for v in violations:
                            print(f"  -> {v}")
                            total_violations += 1
                            
    if total_violations > 0:
        print(f"\n[FATAL] Máy chém nhúng máu! Tìm thấy {total_violations} khái niệm Hardcode. Tư duy tuyến tính chưa bị diệt trừ.")
        sys.exit(1)
    else:
        print("\n[PASS] Linh hồn trong sạch. Chỉ còn lại Đồ thị và Hình học.")
        sys.exit(0)

if __name__ == "__main__":
    run_inspection()
