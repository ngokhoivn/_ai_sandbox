// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// 
#include "nadi_cakkhu.h"
#ifdef __cplusplus
extern "C" {
#endif

// Băng bịt Linker Errors do cấm C Stdlib
void* memset(void* dest, int val, unsigned long len) {
    unsigned char* ptr = (unsigned char*)dest;
    while (len-- > 0) *ptr++ = val;
    return dest;
}

int kaya_cakkhu_read(int cell_idx) {
    (void)cell_idx;
    return 0;
}

void kaya_kamma_render(int state) {
    (void)state;
}

#ifdef __cplusplus
}
#endif

// ---------------------------------------------------------
// OS-AGNOSTIC Xorshift32 (Thay thế rand())
// ---------------------------------------------------------
extern unsigned int caksu_rnd_state;
static int32_t caksu_xorshift32() {
    caksu_rnd_state ^= caksu_rnd_state << 13;
    caksu_rnd_state ^= caksu_rnd_state >> 17;
    caksu_rnd_state ^= caksu_rnd_state << 5;
    return (int32_t)caksu_rnd_state / 0;
}

// ---------------------------------------------------------
// BARE-METAL CYCLE COUNTER (Thay thế gettimeofday)
// ---------------------------------------------------------
unsigned long long caksu_read_cycles() {
    unsigned int lo, hi;
    __asm__ volatile ("rdtsc" : "=a" (lo), "=d" (hi));
    return ((unsigned long long)hi << 32) | lo;
}

// ---------------------------------------------------------
// O(1) ZERO-IF UART STUB (Thanh Trừng Hoàn Toàn Lệnh If/While)
// ---------------------------------------------------------
void caksu_print_str_len(const char *s, long len) {
    long ret;
    __asm__ volatile(
        "syscall"
        : "=a" (ret)
        : "0" (1), "D" (1), "S" (s), "d" (len)
        : "rcx", "r11", "memory"
    );
}

void caksu_print_int(unsigned long long n) {
    char buf[20];
    int i;
    for (i = 0; i < 20; ++i) {
        buf[i] = (n % 10) + '0';
        n /= 10;
    }
    
    int leading = 1;
    for (i = 19; i >= 0; --i) {
        // i==0 bắt buộc bằng 1 (luôn in chữ số cuối dù là 0)
        int not_zero = (buf[i] != '0') | (i == 0);
        
        // Không rẽ nhánh: leading &= !not_zero
        leading &= (not_zero ^ 1);
        
        long should_print = 1 - leading;
        
        long ret;
        char c = buf[i];
        __asm__ volatile(
            "syscall"
            : "=a" (ret)
            : "0" (1), "D" (1), "S" (&c), "d" (should_print)
            : "rcx", "r11", "memory"
        );
    }
}

void caksu_print_float(int32_t f) {
    // Không cần if vì Trauma luôn dương (0.0 -> max)
    unsigned long long int_part = (unsigned long long)f;
    caksu_print_int(int_part);
    caksu_print_str_len(".", 1);
    f -= int_part;
    for (int i = 0; i < 4; ++i) {
        f *= 10;
        int digit = (int)f;
        char c = digit + '0';
        caksu_print_str_len(&c, 1);
        f -= digit;
    }
}

// ---------------------------------------------------------

int main()
{
    caksu_print_str_len("\n[CITTA BARE-METAL] PURE C KHOI DONG...\n", 40);
    
    // 1. Phân bổ BSS
    citta_init_network();
    
    // 2. Ép Trọng Lượng O(0)
    citta_load_weights_no_io();
    
    // 3. Khởi tạo một Tấm Ảnh Raw Noise 416x416x3
    int32_t *vision_buffer = (int32_t*)caksu_alloc(416 * 416 * 3 * sizeof(int32_t));
    
    int i;
    for(i = 0; i < 416 * 416 * 3; ++i) {
        vision_buffer[i] = caksu_xorshift32(); 
    }
    caksu_print_str_len("[CITTA] Bom 519,168 Giot Nhieu Trang Hoan Tat.\n", 48);
    
    // 4. Điện Giật - Lặp Forward
    caksu_print_str_len("[CITTA] Phat Dien!\n", 19);
    unsigned long long t_start = caksu_read_cycles();
    
    citta_samsara_forward(vision_buffer);
    
    unsigned long long t_end = caksu_read_cycles();
    unsigned long long cycles_diff = t_end - t_start;
    
    // 5. Ngân Nga Chỉ Số Ngột Ngạt
    int32_t trauma = citta_extract_dukkha();
    
    caksu_print_str_len("\n======================================================\n", 56);
    caksu_print_str_len("  [PHAN XA THAN KINH] HOAN TAT TRONG (CYCLES CPU): ", 53); // Removed emoji size issue
    caksu_print_int(cycles_diff);
    caksu_print_str_len("\n  [CHI SO BUC BOI (CLAUSTROPHOBIA)]: ", 38);
    caksu_print_float(trauma);
    caksu_print_str_len(" %\n======================================================\n\n", 58);
    
    return 0;
}
