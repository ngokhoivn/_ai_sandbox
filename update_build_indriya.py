import os

def update_file(filepath):
    with open(filepath, 'r') as f:
        content = f.read()
    
    new_content = content.replace('khandha/indriya/', 'dharma/')
    
    if new_content != content:
        with open(filepath, 'w') as f:
            f.write(new_content)
        print(f"Updated {filepath}")

update_file("AGNI.sh")
update_file("_android_app/app/src/main/cpp/CMakeLists.txt")

