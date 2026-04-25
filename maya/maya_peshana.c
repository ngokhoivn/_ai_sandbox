// [FILE_PATH]: maya/yantra/maya_peshana.c
// [PURPOSE]: Peshana Yantra — Cối Xay Ảo Ảnh (Maya Crusher)
//            Ép vạn vật về Ma Sát 1 chiều tĩnh (Mardana ∈ Z_256)
// [INVARIANT]: A45 (Entropy Zero) + A9 (Branchless Staticization)
// [COMPILE]:   gcc -nostdlib -nostartfiles -static -O3 -o maya_peshana maya_peshana.c
//
// LUẬT CỨNG:
//   - Không #include. Không stdlib. Không glibc. Không malloc.
//   - I/O: Linux Syscall x86-64 nguyên thủy.
//   - Nhánh còn lại: CHỈ 1 — ranh giới vật lý EOF từ kernel (không thể xóa).
//   - Inner loop 64 lần: compiler unroll hoàn toàn, ZERO JUMP bên trong.
//   - Mask branchless: -(u8)(i < n) → setl + neg → 0xFF hoặc 0x00, không JMP.
//   - rol8: map thẳng sang 1 instruction ROL r8,3 trên x86.

typedef unsigned char u8;
typedef long          i64;

#define BLOCK 64

// ── Syscalls ─────────────────────────────────────────────────────────────────

static i64 raw_read(int fd, void* buf, i64 count) {
    i64 r;
    __asm__ volatile ("syscall"
        : "=a"(r)
        : "0"(0), "D"((i64)fd), "S"(buf), "d"(count)
        : "rcx", "r11", "memory");
    return r;
}

static i64 raw_write(int fd, const void* buf, i64 count) {
    i64 r;
    __asm__ volatile ("syscall"
        : "=a"(r)
        : "0"(1), "D"((i64)fd), "S"(buf), "d"(count)
        : "rcx", "r11", "memory");
    return r;
}

static void raw_exit(int code) {
    __asm__ volatile ("syscall"
        : : "a"(60), "D"((i64)code) :);
}

// ── Bitwise Primitives ────────────────────────────────────────────────────────

// Rotate-left 8-bit: 1 instruction ROL r8, n trên x86 — zero nhánh
static inline u8 rol8(u8 x, int n) {
    return (u8)((x << n) | (x >> (8 - n)));
}

// ── Peshana Core ──────────────────────────────────────────────────────────────

__attribute__((optimize("O3")))
static u8 peshana_crush() {
    u8 mardana = 0;
    u8 block[BLOCK];
    i64 n;

    //
    // NHÁNH VẬT LÝ DUY NHẤT — Ranh giới EOF từ kernel Linux
    // Không có phép Bitwise nào thay thế được câu hỏi "STDIN còn dữ liệu không?"
    //
    while ((n = raw_read(0, block, BLOCK)) > 0) {

        // Inner: 64 lần cố định — #pragma GCC unroll 64 yêu cầu compiler
        // xoá hoàn toàn instruction JMP đếm vòng, biến thành 64 lệnh thẳng hàng.
        //
        // Branchless mask:
        //   (i < n)       → compiler dùng SETcc (0 hoặc 1), KHÔNG JUMP
        //   -(u8)(...)    → NEG → 0x00 hoặc 0xFF
        //   block[i] & mask → byte thật hoặc 0x00 (padding)
        //
        #pragma GCC unroll 64
        for (i64 i = 0; i < BLOCK; i++) {
            u8 mask  = -(u8)(i < n);     // 0xFF nếu hợp lệ, 0x00 nếu padding
            mardana ^= (block[i] & mask);
            mardana  = rol8(mardana, 3);
        }
    }

    return mardana;
}

// ── Entry Point ───────────────────────────────────────────────────────────────

void _start() {
    u8 friction = peshana_crush();
    raw_write(1, &friction, 1);
    raw_exit(0);
}
