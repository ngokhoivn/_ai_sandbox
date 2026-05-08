import re

# 1. Fix alaya_mandala.hpp
with open('dharma/alaya_mandala.hpp', 'r') as f:
    content = f.read()

content = re.sub(r'static inline void citta_memcpy.*?\}', '', content, flags=re.DOTALL)
content = re.sub(r'static inline void citta_memset.*?\}', '', content, flags=re.DOTALL)
content = content.replace('#define memcpy citta_memcpy', 'extern "C" void* memcpy(void* dst, const void* src, unsigned long n);')
content = content.replace('#define memset citta_memset', 'extern "C" void* memset(void* dest, int val, unsigned long len);')
content = content.replace('#define memmove citta_memcpy', '#define memmove memcpy')

with open('dharma/alaya_mandala.hpp', 'w') as f:
    f.write(content)


# 2. Fix alaya_bija.cpp (Implement memset, memcpy)
with open('dharma/alaya_bija.cpp', 'r') as f:
    bija = f.read()

# Xóa đoạn memset cũ ở cuối nếu có
bija = re.sub(r'#undef memset\nextern "C" void\* memset.*?return dest;\n\}', '', bija, flags=re.DOTALL)

impls = """
extern "C" void* memset(void* dest, int val, unsigned long len) {
    __asm__ volatile (
        "rep stosb"
        : "+D"(dest), "+c"(len)
        : "a"(val)
        : "memory"
    );
    return dest;
}

extern "C" void* memcpy(void* dst, const void* src, unsigned long n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (unsigned long i = 0; i < n; i++) {
        d[i] = s[i];
    }
    return dst;
}
"""
if 'void* memset' not in bija:
    bija += impls

with open('dharma/alaya_bija.cpp', 'w') as f:
    f.write(bija)


# 3. Fix cakkhu_nadi.c (Restore indriya_alloc)
with open('dharma/cakkhu_nadi.c', 'r') as f:
    nadi = f.read()

alloc_impl = """
char indriya_bss_arena[2076672 + 8];
size_t indriya_arena_offset = 0;
void *indriya_alloc(size_t size) {
  size_t aligned_size = (size + 7) & ~7;
  size_t current_offset = indriya_arena_offset;
  indriya_arena_offset += aligned_size;
  return (void *)(&indriya_bss_arena[current_offset]);
}
"""
if 'indriya_alloc' not in nadi:
    nadi = nadi.replace('// MẮT NHỤC THỂ:', alloc_impl + '\n// MẮT NHỤC THỂ:')

with open('dharma/cakkhu_nadi.c', 'w') as f:
    f.write(nadi)


# 4. Fix cakkhu_bardo.c
with open('dharma/cakkhu_bardo.c', 'r') as f:
    bardo = f.read()

bardo = bardo.replace('#include "alaya_mandala.hpp"\n', '')
bardo = bardo.replace('alaya_upadana', 'indriya_alloc')

memset_impl = """
void* memset(void* dest, int val, unsigned long len) {
    __asm__ volatile (
        "rep stosb"
        : "+D"(dest), "+c"(len)
        : "a"(val)
        : "memory"
    );
    return dest;
}
"""
if 'void* memset' not in bardo:
    bardo = bardo.replace('extern "C" {', 'extern "C" {\n' + memset_impl)

with open('dharma/cakkhu_bardo.c', 'w') as f:
    f.write(bardo)


# 5. Fix cakkhu_stub.c
with open('dharma/cakkhu_stub.c', 'r') as f:
    stub = f.read()

if 'void* memset' not in stub:
    stub = stub.replace('extern "C" {', 'extern "C" {\n' + memset_impl)

with open('dharma/cakkhu_stub.c', 'w') as f:
    f.write(stub)

