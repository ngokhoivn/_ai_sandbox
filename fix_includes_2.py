import os

def replace_in_file(filepath):
    with open(filepath, 'r') as f:
        content = f.read()
    
    new_content = content.replace('"khandha/khandha_constants.hpp"', '"khandha/khandha_constants.hpp"')
    new_content = new_content.replace('<khandha/khandha_constants.hpp>', '<khandha/khandha_constants.hpp>')
    
    new_content = new_content.replace('"khandha/khandha_mmap_bridge.h"', '"khandha/khandha_mmap_bridge.h"')
    new_content = new_content.replace('<khandha/khandha_mmap_bridge.h>', '<khandha/khandha_mmap_bridge.h>')
    
    new_content = new_content.replace('"khandha/khandha_structs.hpp"', '"khandha/khandha_structs.hpp"')
    new_content = new_content.replace('<khandha/khandha_structs.hpp>', '<khandha/khandha_structs.hpp>')
    
    new_content = new_content.replace('"khandha/khandha_chokepoints.h"', '"khandha/khandha_chokepoints.h"')
    new_content = new_content.replace('"khandha/khandha_ganita.h"', '"khandha/khandha_ganita.h"')
    
    new_content = new_content.replace('"khandha/vijnana/cytoplasm_dich_bao.h"', '"khandha/vijnana/cytoplasm_dich_bao.h"')
    
    if new_content != content:
        with open(filepath, 'w') as f:
            f.write(new_content)
        print(f"Updated {filepath}")

for root, dirs, files in os.walk('.'):
    if '.git' in root or '.gemini' in root or 'build' in root:
        continue
    for file in files:
        if file.endswith(('.c', '.cpp', '.h', '.hpp', '.md', '.py', 'CMakeLists.txt', '.sh', '.json')):
            replace_in_file(os.path.join(root, file))

