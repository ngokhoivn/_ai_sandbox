import re

with open('dharma/alaya_mandala.hpp', 'r') as f:
    content = f.read()

# Xóa implementation của alaya_upadana trong alaya_mandala.hpp
content = re.sub(r'static inline void\* alaya_upadana\(size_t size_in_bytes\) \{.*?\n\}\n', '', content, flags=re.DOTALL)

with open('dharma/alaya_mandala.hpp', 'w') as f:
    f.write(content)

with open('dharma/alaya_bija.cpp', 'r') as f:
    bija_content = f.read()

impl = """
void* alaya_upadana(size_t size_in_bytes) {
    size_t aligned_size = (size_in_bytes + 15) & ~15; 
    uint32_t is_overflow = (alaya_karma_offset + aligned_size > KAYA_MAHABHUTA_SIZE);
    rupa_karma_fatal |= is_overflow;
    size_t valid_mask = (size_t)(-(1 - is_overflow));
    void* ptr = (void*)((size_t)&alaya_rupa_arena[alaya_karma_offset] & valid_mask);
    alaya_karma_offset += (aligned_size & valid_mask);
    return ptr;
}

void alaya_nirodha() {
    alaya_karma_offset = 0;
}
"""

if "alaya_upadana(size_t size_in_bytes)" not in bija_content:
    bija_content += "\n" + impl

with open('dharma/alaya_bija.cpp', 'w') as f:
    f.write(bija_content)

