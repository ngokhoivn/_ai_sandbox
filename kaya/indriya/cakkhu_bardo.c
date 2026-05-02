// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// 
#include "cakkhu_nadi.h"
#include "antara_setu.h"
#ifdef __cplusplus
extern "C" {
#endif

// Băng bịt Linker Errors do cấm C Stdlib
void* memset(void* dest, int val, unsigned long len) {
    __asm__ volatile (
        "rep stosb"
        : "+D"(dest), "+c"(len)
        : "a"(val)
        : "memory"
    );
    return dest;
}

// [BSS] Buffer tĩnh hứng Ojas từ STDIN parser (Đường 1).
// kaya_cakkhu_read broadcast giá trị cho mọi cell mỗi tick.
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

#ifdef __cplusplus
}
#endif

// [ROUND 6] Xorshift đã bị thanh trừng — Mắt ăn Camera thật, không cần nhiễu giả.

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
// O(1) BARE-METAL STDIN READER (Ống Hút Thế Giới Vật Lý)
// ---------------------------------------------------------
static long caksu_raw_read(void *buf, long count) {
    long ret;
    __asm__ volatile(
        "syscall"
        : "=a" (ret)
        : "0" (0), "D" (0), "S" (buf), "d" (count)
        : "rcx", "r11", "memory"
    );
    return ret;
}

// Vòng lặp đọc đủ buffer (Chống Partial Read — Luật Ngoại Lệ I/O Biên Giới)
static int caksu_read_stdin_full(void *buf, long total) {
    long received = 0;
    while (received < total) {
        long n = caksu_raw_read((char*)buf + received, total - received);
        if (n <= 0) return 0; // EOF hoặc lỗi ống dẫn [BYPASS_BRANCH] Luật Ngoại Lệ I/O Biên Giới
        received += n;
    }
    return 1;
}

// ---------------------------------------------------------

#ifdef __cplusplus
extern "C"
#endif
__attribute__((naked)) void _start() {
    __asm__ volatile (
        "andq $-16, %rsp \n"
        "call citta_main \n"
    );
}

// [SB-C] Stub cho YOLO frame-skip dispatch (khi không chạy forward pass)
void forward_none_input(int32_t *input) { (void)input; }

#ifdef __cplusplus
extern "C"
#endif
void citta_main()
{
    caksu_print_str_len("\n[CITTA BARE-METAL] PURE C KHOI DONG...\n", 40);
    
    // 1. Phân bổ BSS (Đã dọn dẹp)
    // (YOLO đã bị loại bỏ theo Luật Thép 01/05)
    
    // 2. Ép Trọng Lượng O(0) (Đã dọn dẹp)
    // (Không còn tốn 35MB RAM BSS)
    
    // 3. Cấp phát Buffer thị giác
    int32_t *vision_buffer = (int32_t*)caksu_alloc(416 * 416 * 3 * sizeof(int32_t));
    long buffer_bytes = 416 * 416 * 3 * (long)sizeof(int32_t);
    
    caksu_print_str_len("[CITTA] MO KHE CAU STDIN. CHO DOI THUC AN...\n", 46);
    
    const char HEX_CHARS[] = "0123456789ABCDEF";
    
    // [CITTA MMAP] Mo cong chia se ban do Pheromone O(1)
    int mmap_fd = zen_abi_open("/dev/shm/citta_pheromone.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
    int ojas_fd = zen_abi_open("/dev/shm/citta_ojas.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
    int rupa_fd = zen_abi_open("/dev/shm/citta_rupa.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
    #define CAKKHU_MAP_W 416
    #define CAKKHU_MAP_H 416
    zen_abi_ftruncate(mmap_fd, CAKKHU_MAP_W * CAKKHU_MAP_H); // Cap kich thuoc chinh xac cho file
    zen_abi_ftruncate(ojas_fd, CAKKHU_MAP_W * CAKKHU_MAP_H);
    zen_abi_ftruncate(rupa_fd, CAKKHU_MAP_W * CAKKHU_MAP_H);
    uint8_t* shared_map = (uint8_t*)zen_abi_mmap(0, CAKKHU_MAP_W * CAKKHU_MAP_H, ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, mmap_fd, 0);
    uint8_t* shared_ojas_map = (uint8_t*)zen_abi_mmap(0, CAKKHU_MAP_W * CAKKHU_MAP_H, ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, ojas_fd, 0);
    uint8_t* shared_rupa_map = (uint8_t*)zen_abi_mmap(0, CAKKHU_MAP_W * CAKKHU_MAP_H, ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, rupa_fd, 0);

    // 4. Vòng Lặp Vô Hạn — Nhai Thức Ăn Từ Camera Gateway
    while (caksu_read_stdin_full(vision_buffer, buffer_bytes)) {
        caksu_print_str_len(">>> READ OK\n", 12);
        unsigned long long t_start = caksu_read_cycles();
        
        // [SB-C] YOLO Forward Pass: ĐÃ BỊ XÓA BỎ HOÀN TOÀN (Luật Thép 01/05)
        // Hệ thống nay sử dụng Kênh R (từ MediaPipe) làm Amplifier tĩnh O(1)
        
        int32_t ojas_x = 0;
        int32_t ojas_y = 0;
        
        caksu_print_str_len(">>> CALL SENSE\n", 15);
        citta_phototropism_sense(vision_buffer, 416, 416, &ojas_x, &ojas_y, shared_map, shared_ojas_map, shared_rupa_map);
        caksu_print_str_len(">>> SENSE DONE\n", 15);
        
        unsigned long long t_end = caksu_read_cycles();
        unsigned long long cycles_diff = t_end - t_start;
        
        caksu_print_str_len("[PHOTO] X = ", 12);
        caksu_print_int(ojas_x);
        caksu_print_str_len(", Y = ", 6);
        caksu_print_int(ojas_y);
        caksu_print_str_len(" | CYC=", 7);
        caksu_print_int(cycles_diff);
        
        // MAP truyen qua mmap, khong in STDOUT nua. Tiet kiem 32KB/frame.
        caksu_print_str_len("\n", 1);
    }
    
    caksu_print_str_len("[CITTA] ONG DAN DA DUT. NHUC THE TAT THO.\n", 42);
    // Syscall EXIT(60) — Bare-metal, không cần libc
    __asm__ volatile("syscall" : : "a"(60), "D"(0) : "rcx", "r11", "memory");
}

