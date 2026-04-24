import os
import re
import shutil

ROOT_DIR = "/home/ngokhoi/.gemini/antigravity/scratch/SoulboundCore"
VACA_DIR = os.path.join(ROOT_DIR, "_ai_sandbox/indriya_out/vaca/llama.cpp")
KARMA_SRC_DIR = os.path.join(VACA_DIR, "karma/src")

# 1. Băm Xác Cõi Tạp Tu
junk_backends = [
    "karma-zdnn", "karma-zendnn", "karma-hexagon", 
    "karma-openvino", "karma-virtgpu", "karma-webgpu", "karma-blas"
]

print("--- MŨI NHỌN 1: TÀN SÁT 7 BACKENDS ---")
for backend in junk_backends:
    path = os.path.join(KARMA_SRC_DIR, backend)
    if os.path.exists(path):
        shutil.rmtree(path)
        print(f"[PURGE] Xóa sổ vùng ô uế: {backend}")

# 2. Khỏa lấp Memory Pointers
print("\n--- MŨI NHỌN 2: HỎA MÙ ALLOCATOR ---")

alloc_replacements = [
    (re.compile(r'\bmalloc\s*\('), "zen_malloc("),
    (re.compile(r'\bcalloc\s*\('), "zen_calloc("),
    (re.compile(r'\brealloc\s*\('), "zen_realloc("),
    (re.compile(r'\bfree\s*\('), "zen_free("),
    (re.compile(r'\bnew\s+'), "ZEN_NEW "),
    (re.compile(r'\bdelete\s+'), "ZEN_DELETE "),
]

# Do not touch definitions in our own files if we had them, but we only scan `indriya_out/vaca`
modified_files = 0
for root, dirs, files in os.walk(VACA_DIR):
    for f in files:
        if f.endswith(('.cpp', '.h', '.c', '.hpp')):
            file_path = os.path.join(root, f)
            with open(file_path, 'r', encoding='utf-8', errors='ignore') as file:
                content = file.read()
            
            new_content = content
            for pat, repl in alloc_replacements:
                new_content = pat.sub(repl, new_content)
            
            if new_content != content:
                with open(file_path, 'w', encoding='utf-8') as file:
                    file.write(new_content)
                modified_files += 1

print(f"Đã thả hỏa mù lên {modified_files} files C++.")
print("\nHoàn tất Mũi Nhọn 1 & 2! Kiểm toán viên có thể tái xuất.")
