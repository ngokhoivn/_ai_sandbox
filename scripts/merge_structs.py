import os

with open("khandha/karma_structs.hpp", "r") as f:
    karma = f.read()
with open("khandha/indriya/srota_structs.hpp", "r") as f:
    srota = f.read()
with open("khandha/indriya/cakkhu_structs.hpp", "r") as f:
    cakkhu = f.read()

# Lọc bỏ pragma once, ifndef, endif, include bardo, include karma
def clean_header(content):
    lines = content.split('\n')
    cleaned = []
    for l in lines:
        if l.strip().startswith('// @dukkha'): continue
        if l.strip() == '#pragma once': continue
        if l.strip().startswith('#ifndef'): continue
        if l.strip().startswith('#define'): continue
        if l.strip().startswith('#endif'): continue
        if '#include' in l and 'kaya_constants.hpp' in l: continue
        if 'struct karma_tensor;' in l: continue # forward decl
        cleaned.append(l)
    return '\n'.join(cleaned).strip()

karma_clean = clean_header(karma)
srota_clean = clean_header(srota)
cakkhu_clean = clean_header(cakkhu)

out = f"""// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#ifndef KAYA_STRUCTS_HPP
#define KAYA_STRUCTS_HPP

#include "bardo/kaya_constants.hpp"

// ============================================================================
// ĐẠI TẠNG KINH VẬT LÝ (KAYA STRUCTS - SINGLE SOURCE OF TRUTH)
// ============================================================================
// AXIOM 16 & AXIOM 17: ZERO-BRANCHING & FLAT MEMORY LAYOUT. 
// Mọi cơ quan cấu tạo nên Nhục Thể (Kaya) đều phải được đúc đặc bằng mảng tĩnh
// và gom chung vào một Tàng Kinh Các duy nhất để đạt Data Layout Decoupling tuyệt đối.

// ----------------------------------------------------------------------------
// [PHÂN VÙNG 1: TẦNG KHÍ LỰC - PRANA (Khu vực Toán học Lõi O(1))]
// ----------------------------------------------------------------------------
{karma_clean}

// ----------------------------------------------------------------------------
// [PHÂN VÙNG 2: TẦNG LỤC CĂN - INDRIYA (Khối thụ cảm Ngoại cảnh)]
// ----------------------------------------------------------------------------

// ==========================================================
// 2.1 CƠ QUAN THỊ GIÁC (CAKKHU - YOLO/RAYTRACING ORGANS)
// ==========================================================
{cakkhu_clean}

// ==========================================================
// 2.2 CƠ QUAN THÍNH GIÁC (SROTA - WHISPER ORGANS)
// ==========================================================
{srota_clean}

#endif // KAYA_STRUCTS_HPP
"""

with open("khandha/khandha_structs.hpp", "w") as f:
    f.write(out)

print("Merged successfully!")
