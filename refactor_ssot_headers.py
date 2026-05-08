import os
import re

replacements = {
    "dharma/ssot_karma_enums.hpp": "dharma/ssot_karma_enums.hpp",
    "dharma/ssot_karma_macros.hpp": "dharma/ssot_karma_macros.hpp",
    "dharma/ssot_chokepoints.h": "dharma/ssot_chokepoints.h",
    "dharma/ssot_constants.hpp": "dharma/ssot_constants.hpp",
    "dharma/ssot_ganita.h": "dharma/ssot_ganita.h",
    "dharma/ssot_mmap_bridge.h": "dharma/ssot_mmap_bridge.h",
    "dharma/ssot_structs.hpp": "dharma/ssot_structs.hpp",
    "dharma/ssot_panca_khandha_ca.c": "dharma/ssot_panca_khandha_ca.c",
}

def process_file(filepath):
    try:
        with open(filepath, 'r') as f:
            content = f.read()
            
        original = content
        
        for old_path, new_path in replacements.items():
            content = content.replace(old_path, new_path)
            
        if original != content:
            with open(filepath, 'w') as f:
                f.write(content)
            print(f"Updated paths in {filepath}")
    except Exception as e:
        print(f"Error processing {filepath}: {e}")

for root, dirs, files in os.walk('.'):
    if '.git' in root or '.gemini' in root or 'build' in root or '__pycache__' in root:
        continue
    for file in files:
        if file.endswith(('.c', '.cpp', '.h', '.hpp', '.md', '.py', 'CMakeLists.txt', '.sh', '.json')):
            process_file(os.path.join(root, file))

