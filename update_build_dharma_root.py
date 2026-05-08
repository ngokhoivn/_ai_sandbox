import os

def update_file(filepath):
    with open(filepath, 'r') as f:
        content = f.read()
    
    new_content = content.replace('khandha/alaya_bija.cpp', 'dharma/alaya_bija.cpp')
    new_content = new_content.replace('khandha/alaya_prana.cpp', 'dharma/alaya_prana.cpp')
    new_content = new_content.replace('khandha/pratitya_samutpada.cpp', 'dharma/pratitya_samutpada.cpp')
    new_content = new_content.replace('khandha/kamma_vaca.cpp', 'dharma/kamma_vaca.cpp')
    
    if new_content != content:
        with open(filepath, 'w') as f:
            f.write(new_content)
        print(f"Updated {filepath}")

update_file("AGNI.sh")
update_file("_android_app/app/src/main/cpp/CMakeLists.txt")

