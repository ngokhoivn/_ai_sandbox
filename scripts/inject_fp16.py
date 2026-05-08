with open("khandha/khandha_structs.hpp", "r") as f:
    content = f.read()

insert = """
    // ieee 754-2008 half-precision float16
    typedef uint16_t karma_fp16_t;

    // google brain half-precision bfloat16
    typedef struct { uint16_t bits; } karma_bf16_t;

"""

content = content.replace("// ----------------------------------------------------------------------------\n// [PHÂN VÙNG 1: TẦNG KHÍ LỰC - PRANA (Khu vực Toán học Lõi O(1))]\n// ----------------------------------------------------------------------------", "// ----------------------------------------------------------------------------\n// [PHÂN VÙNG 1: TẦNG KHÍ LỰC - PRANA (Khu vực Toán học Lõi O(1))]\n// ----------------------------------------------------------------------------\n" + insert)

with open("khandha/khandha_structs.hpp", "w") as f:
    f.write(content)

