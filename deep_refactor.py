import os
import re

def process_file(filepath):
    with open(filepath, 'r') as f:
        content = f.read()
    
    original = content
    
    # 1. Rename memory structures
    content = content.replace("alaya_upadana", "alaya_upadana")
    content = content.replace("alaya_nirodha", "alaya_nirodha")
    content = content.replace("alaya_rūpa_arena", "alaya_rūpa_arena")
    content = content.replace("alaya_karma_offset", "alaya_karma_offset")
    
    # 2. Rename functions
    content = content.replace("alaya_", "alaya_")
    content = content.replace("indriya_cakkhu_", "indriya_cakkhu_")
    content = content.replace("kamma_", "kamma_")
    content = content.replace("citta_formula_", "citta_formula_")
    
    if original != content:
        with open(filepath, 'w') as f:
            f.write(content)
        print(f"Updated {filepath}")

for root, dirs, files in os.walk('.'):
    if '.git' in root or '.gemini' in root or 'build' in root:
        continue
    for file in files:
        if file.endswith(('.c', '.cpp', '.h', '.hpp', '.md', '.py', 'CMakeLists.txt', '.sh', '.json')):
            process_file(os.path.join(root, file))
