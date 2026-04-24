import os
import re
import shutil

ROOT_DIR = "/home/ngokhoi/.gemini/antigravity/scratch/SoulboundCore"
MODELS_DIR = os.path.join(ROOT_DIR, "_ai_sandbox/indriya_out/vaca/llama.cpp/src/models")
LLAMA_MODEL_CPP = os.path.join(ROOT_DIR, "_ai_sandbox/indriya_out/vaca/llama.cpp/src/skeleton/llama-model.cpp")
KARMA_RPC_DIR = os.path.join(ROOT_DIR, "_ai_sandbox/indriya_out/vaca/llama.cpp/karma/src/karma-rpc")

print("--- KHỞI TẠO BƯỚC 1: XÓA 113 FILES TRONG src/models/ ---")
for file_name in os.listdir(MODELS_DIR):
    if file_name.endswith('.cpp') and file_name != 'llama.cpp':
        file_path = os.path.join(MODELS_DIR, file_name)
        os.remove(file_path)
        print(f"Xóa tủy dư thừa: {file_name}")

print("\n--- KHỞI TẠO BƯỚC 2: THANH LỌC models.h ---")
models_h_path = os.path.join(MODELS_DIR, "models.h")
pristine_models_h = """#pragma once

#include "llama-model.h"
#include "llama-graph.h"
#include <cmath>

template <bool embed>
struct llm_build_llama : public llm_graph_context {
    llm_build_llama(const llama_model & model, const llm_graph_params & params);
};
"""
with open(models_h_path, 'w') as f:
    f.write(pristine_models_h)
print("Thanh lọc models.h thành công (Chỉ giữ duy nhất llm_build_llama).")

print("\n--- KHỞI TẠO BƯỚC 3: SỬA VÒNG LẶP SWITCH TRONG llama-model.cpp ---")
with open(LLAMA_MODEL_CPP, 'r') as f:
    content = f.read()

# Tim diem bat dau switch
switch_start = content.find("    switch (arch) {\n        case LLM_ARCH_LLAMA:")
# Tim diem ket thuc cua switch nay
switch_end = content.find("    // add on pooling layer", switch_start)
# Backtrack to the }
while content[switch_end-1] != '}':
    switch_end -= 1

replacement = """    switch (arch) {
        case LLM_ARCH_LLAMA:
            {
                llm = std::make_unique<llm_build_llama<false>>(*this, params);
            } break;
        case LLM_ARCH_LLAMA_EMBED:
            {
                llm = std::make_unique<llm_build_llama<true>>(*this, params);
            } break;
        default:
            KARMA_ABORT("LÕI CHẾT: Đứa trẻ chỉ nhận thanh quản Llama-3! INV-VACA-008 vi phạm.");
    }
"""

new_content = content[:switch_start] + replacement + "\n" + content[switch_end:]
with open(LLAMA_MODEL_CPP, 'w') as f:
    f.write(new_content)
print("Phá hủy switch rẽ nhánh llama-model.cpp thành công.")

print("\n--- KHỞI TẠO BƯỚC 4: TIÊU DIỆT KARMA-RPC ---")
if os.path.exists(KARMA_RPC_DIR):
    shutil.rmtree(KARMA_RPC_DIR)
    print("Tiêu diệt toàn bộ thư mục karma-rpc")
else:
    print("karma-rpc không tồn tại")
