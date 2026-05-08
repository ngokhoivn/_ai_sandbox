import os

def replace_in_file(filepath):
    with open(filepath, 'r') as f:
        content = f.read()
    
    new_content = content.replace('"khandha/', '"khandha/').replace('<khandha/', '<khandha/')
    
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

