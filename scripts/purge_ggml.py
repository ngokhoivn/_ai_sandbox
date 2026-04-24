import os
import shutil

TARGET_DIR = "/home/ngokhoi/.gemini/antigravity/scratch/SoulboundCore/_ai_sandbox/indriya_out/vaca/llama.cpp"

def purge_files():
    # Xoa bo cac tan du khong can thiet
    paths_to_delete = [
        os.path.join(TARGET_DIR, ".gemini"),
        os.path.join(TARGET_DIR, "LICENSE")
    ]
    for p in paths_to_delete:
        if os.path.exists(p):
            if os.path.isdir(p):
                shutil.rmtree(p)
            else:
                os.remove(p)
            print(f"Deleted: {p}")

def rename_contents():
    # Quét qua nội dung file trước khi đổi tên file để tránh lỗi mở file.
    for root, dirs, files in os.walk(TARGET_DIR):
        for file in files:
            filepath = os.path.join(root, file)
            try:
                with open(filepath, 'r', encoding='utf-8') as f:
                    content = f.read()
                
                new_content = content.replace("ggml", "karma").replace("GGML", "KARMA")
                
                if new_content != content:
                    with open(filepath, 'w', encoding='utf-8') as f:
                        f.write(new_content)
            except Exception as e:
                pass # Bo qua file nhi phan neu co

def rename_files_and_dirs():
    # Quét từ dưới lên trên (topdown=False) để đổi tên cây thư mục không bị gãy đường dẫn.
    for root, dirs, files in os.walk(TARGET_DIR, topdown=False):
        for file in files:
            if "ggml" in file or "GGML" in file:
                old_path = os.path.join(root, file)
                new_name = file.replace("ggml", "karma").replace("GGML", "KARMA")
                new_path = os.path.join(root, new_name)
                os.rename(old_path, new_path)
                
        for d in dirs:
            if "ggml" in d or "GGML" in d:
                old_path = os.path.join(root, d)
                new_name = d.replace("ggml", "karma").replace("GGML", "KARMA")
                new_path = os.path.join(root, new_name)
                os.rename(old_path, new_path)

if __name__ == "__main__":
    purge_files()
    rename_contents()
    rename_files_and_dirs()
    print("THANH TẨY GGML HOÀN TẤT.")
