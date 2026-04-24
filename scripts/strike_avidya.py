import os
import re
import shutil

ROOT_DIR = "/home/ngokhoi/.gemini/antigravity/scratch/SoulboundCore"
VACA_DIR = os.path.join(ROOT_DIR, "_ai_sandbox/indriya_out/vaca/llama.cpp")

banned_gpu = re.compile(r'karma-(cuda|sycl|vulkan|metal|hip|musa|cann|opencl)', re.IGNORECASE)
banned_social = re.compile(r'llama-(chat|grammar|clip|llava|minicpmv)', re.IGNORECASE)

print("--- KHỞI TẠO BƯỚC 1: XÓA SỔ THỂ XÁC (Trảm 139 Modules) ---")
deleted_count = 0
for root, dirs, files in os.walk(VACA_DIR, topdown=False):
    # Trảm thư mục
    for d in dirs:
        if banned_gpu.search(d) or banned_social.search(d):
            dir_path = os.path.join(root, d)
            if os.path.exists(dir_path):
                shutil.rmtree(dir_path)
                print(f"[THIÊU RỤI] Thư mục: {dir_path}")
                deleted_count += 1

    # Trảm file
    for f in files:
        if banned_gpu.search(f) or banned_social.search(f):
            file_path = os.path.join(root, f)
            if os.path.exists(file_path):
                os.remove(file_path)
                print(f"[TRẢM ĐẦU] Tệp: {file_path}")
                deleted_count += 1

print(f"Hoàn tất! Tổng cộng đã khóa {deleted_count} cấu trúc tà giáo.")

print("\n--- KHỞI TẠO BƯỚC 2: CẮM NHANG (Xóa sạch mọi vết tích #include) ---")
cleaned_lines_count = 0
for root, dirs, files in os.walk(VACA_DIR):
    for f in files:
        if f.endswith(('.cpp', '.h', '.c', '.m')):
            file_path = os.path.join(root, f)
            with open(file_path, 'r', encoding='utf-8', errors='ignore') as file:
                lines = file.readlines()
            
            new_lines = []
            modified = False
            for line in lines:
                if banned_gpu.search(line) or banned_social.search(line):
                    # Bỏ qua dòng này (có thể là #include, có thể là comment)
                    modified = True
                    cleaned_lines_count += 1
                else:
                    new_lines.append(line)
            
            if modified:
                with open(file_path, 'w', encoding='utf-8') as file:
                    file.writelines(new_lines)
                print(f"[TẨY RỬA] Xung mạch: {f}")

print(f"Đã thanh tẩy {cleaned_lines_count} dòng mã độc.")

print("\nĐẠI PHẪU THÀNH CÔNG! HÃY CHẠY KIỂM TOÁN.")
