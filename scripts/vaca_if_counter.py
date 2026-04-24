#!/usr/bin/env python3
import os
import re

TARGET_DIR = "kaya/vaca/"

def run_if_counter():
    print("========================================")
    print("VACA IF-COUNTER (MÁY ĐO IF TUYỆT ĐỐI)")
    print("========================================")
    
    pat_define_if = re.compile(r'#define\s+(\w+)\s+(?:if|else)\b')
    pat_pure_if = re.compile(r'\b(?:\w+_)?if\s*\(')
    pat_ternary = re.compile(r'[^"\']\s*\?[^"\']+:\s*[^"\']')
    
    total_pure_if = 0
    total_ternary = 0
    total_macros = 0
    macro_aliases = []
    
    for root, _, files in os.walk(TARGET_DIR):
        for file in files:
            if file.endswith(('.cpp', '.c', '.h', '.hpp')):
                filepath = os.path.join(root, file)
                with open(filepath, 'r', encoding='utf-8') as f:
                    for line_no, line in enumerate(f, 1):
                        line_s = line.lstrip()
                        if line_s.startswith('//') or line_s.startswith('*'):
                            continue
                        macro_match = pat_define_if.search(line)
                        if macro_match:
                            alias = macro_match.group(1)
                            macro_aliases.append(alias)
                            print(f"[CẢNH BÁO] Phát hiện Macro ngụy tạo IF '{alias}' tại {filepath}:{line_no}")
                            total_macros += 1

    alias_pattern = None
    if macro_aliases:
        alias_pattern = re.compile(r'\b(?:' + '|'.join(macro_aliases) + r')\s*\(')
        
    results = []
    grand_total = 0
    
    for root, _, files in os.walk(TARGET_DIR):
        for file in files:
            if file.endswith(('.cpp', '.c', '.h', '.hpp')):
                filepath = os.path.join(root, file)
                file_pure_if = 0
                file_ternary = 0
                file_macro = 0
                
                with open(filepath, 'r', encoding='utf-8') as f:
                    for line in f:
                        line_s = line.lstrip()
                        if line_s.startswith('//') or line_s.startswith('*') or line_s.startswith('#'):
                            continue
                        
                        if line_s.startswith('} else if') or line_s.startswith('else if'):
                            continue
                            
                        if pat_pure_if.search(line):
                            file_pure_if += 1
                            
                        if pat_ternary.search(line):
                            file_ternary += 1
                            
                        if alias_pattern and alias_pattern.search(line):
                            file_macro += 1
                
                total = file_pure_if + file_ternary + file_macro
                if total > 0:
                    target_name = os.path.basename(filepath)
                    results.append((target_name, file_pure_if, file_ternary, file_macro, total))
                    total_pure_if += file_pure_if
                    total_ternary += file_ternary
                    total_macros += file_macro
                    grand_total += total
                    
    results.sort(key=lambda x: x[4], reverse=True)
    
    print("\n[BẢNG PHONG THẦN IF TẠI CÁC TỆP]")
    print(f"{'File':<30} | {'Pure IF':<8} | {'Ternary':<8} | {'Macro':<8} | {'Total':<8}")
    print("-" * 70)
    for r in results:
        print(f"{r[0]:<30} | {r[1]:<8} | {r[2]:<8} | {r[3]:<8} | {r[4]:<8}")
    
    print("\n[TỔNG KẾT]")
    print(f"- Lệnh IF (bao gồm _if): {total_pure_if}")
    print(f"- Lệnh Ternary (?:)   : {total_ternary}")
    print(f"- Macro IF Ngụy Tạo   : {total_macros}")
    print(f"========================================")
    print(f"TỔNG CỘNG ĐIỂM DỪNG O(1): {grand_total}")
    print(f"========================================")
    
if __name__ == "__main__":
    run_if_counter()
