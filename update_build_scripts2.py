import os

def update_file(filepath):
    with open(filepath, 'r') as f:
        content = f.read()
    
    # AGNI.sh and CMakeLists.txt updates
    new_content = content.replace('khandha/pratitya/pratitya_samutpada.cpp', 'khandha/qua_pratitya.cpp')
    new_content = new_content.replace('khandha/kamma/vaca_udana.cpp', 'khandha/nghiep_vaca.cpp')
    
    if new_content != content:
        with open(filepath, 'w') as f:
            f.write(new_content)
        print(f"Updated {filepath}")

update_file("AGNI.sh")
update_file("_android_app/app/src/main/cpp/CMakeLists.txt")

