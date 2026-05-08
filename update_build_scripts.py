import os

def update_file(filepath):
    with open(filepath, 'r') as f:
        content = f.read()
    
    # AGNI.sh and CMakeLists.txt updates
    new_content = content.replace('khandha/alaya/alaya_mandala.hpp', 'khandha/alaya_mandala.hpp')
    new_content = new_content.replace('khandha/alaya/bija_chung_tu.cpp', 'khandha/alaya_bija.cpp')
    new_content = new_content.replace('khandha/alaya/prana_sinh_khi.cpp', 'khandha/alaya_prana.cpp')
    new_content = new_content.replace('khandha/alaya/prana_sinh_khi.hpp', 'khandha/alaya_prana.hpp')
    
    if new_content != content:
        with open(filepath, 'w') as f:
            f.write(new_content)
        print(f"Updated {filepath}")

update_file("AGNI.sh")
update_file("_android_app/app/src/main/cpp/CMakeLists.txt")

