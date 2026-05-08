import os

karma_path = "khandha/alaya/karma_structs.hpp"
srota_path = "khandha/indriya/srota_structs.hpp"
cakkhu_path = "khandha/indriya/cakkhu_structs.hpp"

def clean(filepath):
    if not os.path.exists(filepath):
        print(f"NOT FOUND: {filepath}")
        return ""
    with open(filepath, "r") as f:
        content = f.read()
    
    lines = content.split('\n')
    out = []
    skip = False
    for l in lines:
        if l.strip().startswith('// @dukkha'): continue
        if l.strip() == '#pragma once': continue
        if l.strip().startswith('#ifndef'): continue
        if l.strip().startswith('#define '): 
            # only remove #define if it is the guard
            if '_STRUCTS_HPP' in l: continue
        if l.strip().startswith('#endif //'): 
            if '_STRUCTS_HPP' in l: continue
        if '#include' in l and ('kaya_constants' in l or '<stdint.h>' in l or '<stddef.h>' in l): continue
        if 'struct karma_tensor;' in l: continue # forward decl
        out.append(l)
    
    return '\n'.join(out).strip()

karma_clean = clean(karma_path)
srota_clean = clean(srota_path)
cakkhu_clean = clean(cakkhu_path)

output = f"""// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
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
    f.write(output)

print("Merged perfectly!")
