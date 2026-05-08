import os

def replace_in_file(filepath):
    with open(filepath, 'r') as f:
        content = f.read()
    
    new_content = content.replace('"khandha/rupa/rupa_', '"khandha/rupa/rupa_')
    new_content = new_content.replace('<khandha/rupa/rupa_', '<khandha/rupa/rupa_')

    new_content = new_content.replace('"khandha/sankhara/sankhara_', '"khandha/sankhara/sankhara_')
    
    new_content = new_content.replace('"khandha/samjna/cakkhu_ojas.c"', '"khandha/samjna/cakkhu_ojas.c"')
    
    new_content = new_content.replace('"khandha/sankhara/kamma_phero.c"', '"khandha/sankhara/kamma_phero.c"')
    new_content = new_content.replace('"khandha/sankhara/ghana_phero.c"', '"khandha/sankhara/ghana_phero.c"')

    new_content = new_content.replace('"khandha/panca_khandha_ca.c"', '"khandha/panca_khandha_ca.c"')
    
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

