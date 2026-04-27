// cakkhu_stub.c — Stub cho Não khi Mắt đã tách ra tiến trình riêng
// @dukkha: Khi Con Mắt rời Thân, Thân vẫn cần biết cách nhắm mắt.
#ifdef __cplusplus
extern "C" {
#endif

// [BSS] Buffer tĩnh hứng Ojas từ STDIN parser (Đường 1).
static int g_cakkhu_last_ojas = 0;

void kaya_cakkhu_set_ojas(int ojas) {
    g_cakkhu_last_ojas = ojas;
}

int kaya_cakkhu_read(int cell_idx) {
    (void)cell_idx;
    return g_cakkhu_last_ojas;
}

void kaya_kamma_render(int state) {
    (void)state;
}

// Băng bịt Linker (memset) do cấm C Stdlib
void* memset(void* dest, int val, unsigned long len) {
    unsigned char* ptr = (unsigned char*)dest;
    while (len-- > 0) *ptr++ = val;
    return dest;
}

#ifdef __cplusplus
}
#endif
