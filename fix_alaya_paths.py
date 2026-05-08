import os

def replace_in_file(filepath):
    with open(filepath, 'r') as f:
        content = f.read()
    
    new_content = content.replace('"dharma/alaya_mandala.hpp"', '"dharma/alaya_mandala.hpp"')
    new_content = new_content.replace('<dharma/alaya_mandala.hpp>', '<dharma/alaya_mandala.hpp>')

    new_content = new_content.replace('"dharma/alaya_bija.cpp"', '"dharma/alaya_bija.cpp"')
    new_content = new_content.replace('<dharma/alaya_bija.cpp>', '<dharma/alaya_bija.cpp>')

    new_content = new_content.replace('"dharma/alaya_prana.hpp"', '"dharma/alaya_prana.hpp"')
    new_content = new_content.replace('<dharma/alaya_prana.hpp>', '<dharma/alaya_prana.hpp>')

    new_content = new_content.replace('"dharma/alaya_prana.cpp"', '"dharma/alaya_prana.cpp"')
    new_content = new_content.replace('<dharma/alaya_prana.cpp>', '<dharma/alaya_prana.cpp>')
    
    # Also fix internal relative includes in the moved files:
    new_content = new_content.replace('"dharma/alaya_mandala.hpp"', '"dharma/alaya_mandala.hpp"')
    new_content = new_content.replace('"dharma/alaya_prana.hpp"', '"dharma/alaya_prana.hpp"')
    new_content = new_content.replace('"dharma/alaya_bija.cpp"', '"dharma/alaya_bija.cpp"')

    # Fix edge case if "dharma/alaya_mandala.hpp" gets created due to duplicate replacement
    new_content = new_content.replace('"dharma/alaya_mandala.hpp"', '"dharma/alaya_mandala.hpp"')
    new_content = new_content.replace('"dharma/alaya_prana.hpp"', '"dharma/alaya_prana.hpp"')
    new_content = new_content.replace('"dharma/alaya_bija.cpp"', '"dharma/alaya_bija.cpp"')
    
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

