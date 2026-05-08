import os

def replace_in_file(filepath):
    with open(filepath, 'r') as f:
        content = f.read()
    
    new_content = content.replace('"../alaya/alaya_mandala.hpp"', '"khandha/alaya/alaya_mandala.hpp"')
    
    if new_content != content:
        with open(filepath, 'w') as f:
            f.write(new_content)
        print(f"Updated {filepath}")

replace_in_file("khandha/rupa/rupa_sac_uan.cpp")
replace_in_file("khandha/sankhara/sankhara_hanh_uan.cpp")

