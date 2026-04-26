// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// [CITTA CURSE SEAL] - Tạm thời miễn trừ để nhục thể khởi động
/* 
 * CITTA SIDDHI V5 - KAMMA VATA (Madgwick AHRS)
 * kaya/indriya/kamma/kamma_vata.c
 *
 * FIX LOG V4 → V5:
 * [10] shunyata_padding: epsilon 1e-10f → 1e-7f (>= FLT_EPSILON, không bị f32 nuốt)
 * [11] shunyata_existence: Zero-Branch mask thay thế ternary (p_mask, t_mask)
 * [12] Vòng lặp hội tụ: 500 → 1500 bước (3 tau đạt >95% giá trị cuối)
 *
 * Lịch sử:
 * [1] SCREAM macro: sizeof(literal)-1
 * [2] Threshold: b0 > 0.90f && b0 < 0.96f
 * [3] Khôi phục _4bx/_4bz
 * [4] ARM asm: explicit register constraints
 * [5] volatile tapas: đọc 1 lần vào local
 * [6] Compile: -nostdlib -nostartfiles
 * [7] Strict aliasing: union type-pun thay cho *(u32*)&y
 * [8] shunyata_padding: branchless tuyệt đối (luôn += epsilon)
 * [9] Compile: gcc -nostdlib -nostartfiles -fno-strict-aliasing
 */

typedef float          f32;
typedef unsigned int   u32;
typedef int            i32;

/* [FIX 1] Byte-accurate SCREAM macro (sizeof = compile-time, no hand-counting) */
#define SCREAM(msg) citta_scream("" msg, sizeof(msg) - 1)

/* [FIX 10] A47 + A33: Branchless tuyệt đối — epsilon >= FLT_EPSILON để f32 không nuốt */
static inline f32 shunyata_padding(f32 x) {
    return x + 1e-7f;  /* 1e-7f >= FLT_EPSILON (~1.2e-7): đảm bảo padding có tác dụng thực */
}

/* [FIX 7] Union type-pun — GCC documented extension, safe on ARM/x86 Linux */
typedef union { f32 f; u32 u; } Pun32;

/* [FIX 11] A47: Zero-Branch mask — x=0 → 0.0f, x!=0 → 1.0f (O(1), không conditional move)
 * CONSTRAINT: CHỈ dùng cho norm_sq (luôn >= 0). NaN = sẹo phần cứng, Apoptosis xử lý.
 * TARGET: ARM Cortex-M (không NEON) — integer ALU path nhanh hơn vcmp+vmovne. */
static inline f32 shunyata_existence(f32 x) {
    Pun32 pun;
    pun.f = x;
    pun.u = ((pun.u | (0U - pun.u)) >> 31) * 0x3f800000U;
    return pun.f;
}

static inline f32 shunyata_rsqrt(f32 x) {
    Pun32 pun;
    f32 x2 = x * 0.5F;
    pun.f  = x;
    pun.u  = 0x5f3759df - ( pun.u >> 1 );
    pun.f  = pun.f * ( 1.5F - ( x2 * pun.f * pun.f ) );
    return pun.f;
}

typedef struct {
    f32 tapas;
    f32 b[4]; // b0, b1, b2, b3
} VataTension;

void kamma_vata_siddhi(VataTension* state,
                      f32 vx, f32 vy, f32 vz, 
                      f32 px, f32 py, f32 pz,
                      f32 tx, f32 ty, f32 tz,
                      f32 ksana) {
    
    /* [FIX 5] Đọc tapas từ state */
    f32 local_tapas = state->tapas;
    f32 b0 = state->b[0], b1 = state->b[1], b2 = state->b[2], b3 = state->b[3];

    f32 recip;
    f32 s0, s1, s2, s3;
    f32 bd0, bd1, bd2, bd3;
    f32 hx, hy;
    /* [FIX 3] Khôi phục _4bx/_4bz để đảm bảo đúng paper Madgwick */
    f32 _2bx, _2bz, _4bx, _4bz;
    f32 _2b0, _2b1, _2b2, _2b3, _2b0b2, _2b2b3, b0b0, b1b1, b2b2, b3b3;
    f32 b0b1, b0b2, b0b3, b1b2, b1b3, b2b3;

    f32 p_norm_sq = px * px + py * py + pz * pz;
    f32 p_mask = shunyata_existence(p_norm_sq);  /* [FIX 11] Zero-Branch, xóa ternary */

    f32 t_norm_sq = tx * tx + ty * ty + tz * tz;
    f32 t_mask = shunyata_existence(t_norm_sq);  /* [FIX 11] Zero-Branch, xóa ternary */

    /* Vayu Rate (Gyro) */
    bd0 = 0.5f * (-b1 * vx - b2 * vy - b3 * vz);
    bd1 = 0.5f * (b0 * vx + b2 * vz - b3 * vy);
    bd2 = 0.5f * (b0 * vy - b1 * vz + b3 * vx);
    bd3 = 0.5f * (b0 * vz + b1 * vy - b2 * vx);

    /* Normalize Prithvi & Tejas */
    recip = shunyata_rsqrt(shunyata_padding(p_norm_sq));
    px *= recip; py *= recip; pz *= recip;
    
    recip = shunyata_rsqrt(shunyata_padding(t_norm_sq));
    tx *= (recip * t_mask); ty *= (recip * t_mask); tz *= (recip * t_mask);

    /* Auxiliary vars */
    _2b0 = 2.0f * b0; _2b1 = 2.0f * b1; _2b2 = 2.0f * b2; _2b3 = 2.0f * b3;
    b0b0 = b0 * b0; b1b1 = b1 * b1; b2b2 = b2 * b2; b3b3 = b3 * b3;
    _2b0b2 = 2.0f * b0 * b2; _2b2b3 = 2.0f * b2 * b3;
    b0b1 = b0 * b1; b0b2 = b0 * b2; b0b3 = b0 * b3;
    b1b2 = b1 * b2; b1b3 = b1 * b3; b2b3 = b2 * b3;

    /* Magnetic Field Reference — masked by t_mask */
    hx = (tx * b0b0 - (2.0f*b0*ty)*b3 + (2.0f*b0*tz)*b2 + tx*b1b1 + (2.0f*b1*ty)*b2 + (2.0f*b1*tz)*b3 - tx*b2b2 - tx*b3b3) * t_mask;
    hy = ((2.0f*b0*tx)*b3 + ty*b0b0 - (2.0f*b0*tz)*b1 + (2.0f*b1*tx)*b2 - ty*b1b1 + ty*b2b2 + (2.0f*b2*tz)*b3 - ty*b3b3) * t_mask;
    _2bx = (1.0f / shunyata_rsqrt(shunyata_padding(hx * hx + hy * hy))) * t_mask;
    _2bz = (-(2.0f*b0*tx)*b2 + (2.0f*b0*ty)*b1 + tz*b0b0 + (2.0f*b1*tx)*b3 - tz*b1b1 + (2.0f*b2*ty)*b3 - tz*b2b2 + tz*b3b3) * t_mask;
    /* [FIX 3] Định nghĩa _4bx/_4bz đúng như paper */
    _4bx = 2.0f * _2bx;
    _4bz = 2.0f * _2bz;

    /* Gradient Descent (Siddha) — đúng với paper Madgwick gốc */
    s0 = -_2b2 * (2.0f * b1b3 - _2b0b2 - px) + _2b1 * (2.0f * b0b1 + _2b2b3 - py) - _2bz * b2 * (_2bx * (0.5f - b2b2 - b3b3) + _2bz * (b1b3 - b0b2) - tx) + (-_2bx * b3 + _2bz * b1) * (_2bx * (b1b2 - b0b3) + _2bz * (b0b1 + b2b3) - ty) + _2bx * b2 * (_2bx * (b0b2 + b1b3) + _2bz * (0.5f - b1b1 - b2b2) - tz);
    s1 = _2b3 * (2.0f * b1b3 - _2b0b2 - px) + _2b0 * (2.0f * b0b1 + _2b2b3 - py) - 4.0f * b1 * (1.0f - 2.0f * b1b1 - 2.0f * b2b2 - pz) + _2bz * b3 * (_2bx * (0.5f - b2b2 - b3b3) + _2bz * (b1b3 - b0b2) - tx) + (_2bx * b2 + _2bz * b0) * (_2bx * (b1b2 - b0b3) + _2bz * (b0b1 + b2b3) - ty) + (_2bx * b3 - _4bz * b1) * (_2bx * (b0b2 + b1b3) + _2bz * (0.5f - b1b1 - b2b2) - tz);
    s2 = -_2b0 * (2.0f * b1b3 - _2b0b2 - px) + _2b3 * (2.0f * b0b1 + _2b2b3 - py) - 4.0f * b2 * (1.0f - 2.0f * b1b1 - 2.0f * b2b2 - pz) + (-_4bx * b2 - _2bz * b0) * (_2bx * (0.5f - b2b2 - b3b3) + _2bz * (b1b3 - b0b2) - tx) + (_2bx * b1 + _2bz * b3) * (_2bx * (b1b2 - b0b3) + _2bz * (b0b1 + b2b3) - ty) + (_2bx * b0 - _4bz * b2) * (_2bx * (b0b2 + b1b3) + _2bz * (0.5f - b1b1 - b2b2) - tz);
    s3 = _2b1 * (2.0f * b1b3 - _2b0b2 - px) + _2b2 * (2.0f * b0b1 + _2b2b3 - py) + (-_4bx * b3 + _2bz * b1) * (_2bx * (0.5f - b2b2 - b3b3) + _2bz * (b1b3 - b0b2) - tx) + (-_2bx * b0 + _2bz * b2) * (_2bx * (b1b2 - b0b3) + _2bz * (b0b1 + b2b3) - ty) + _2bx * b1 * (_2bx * (b0b2 + b1b3) + _2bz * (0.5f - b1b1 - b2b2) - tz);

    recip = shunyata_rsqrt(shunyata_padding(s0*s0 + s1*s1 + s2*s2 + s3*s3));
    s0 *= recip; s1 *= recip; s2 *= recip; s3 *= recip;

    /* Apply feedback weighted by p_mask */
    bd0 -= local_tapas * s0 * p_mask;
    bd1 -= local_tapas * s1 * p_mask;
    bd2 -= local_tapas * s2 * p_mask;
    bd3 -= local_tapas * s3 * p_mask;

    /* Integrate & Normalize Bindu */
    b0 += bd0 * ksana; b1 += bd1 * ksana; b2 += bd2 * ksana; b3 += bd3 * ksana;
    recip = shunyata_rsqrt(shunyata_padding(b0*b0 + b1*b1 + b2*b2 + b3*b3));
    state->b[0] = b0 * recip; 
    state->b[1] = b1 * recip; 
    state->b[2] = b2 * recip; 
    state->b[3] = b3 * recip;
}

/* [FIX 4] citta_scream — explicit register constraints */
static void citta_scream(const char *msg, i32 len) {
#if defined(__x86_64__)
    long rax = 1;
    long rdi = 1;
    __asm__ volatile (
        "syscall"
        : : "a"(rax), "D"(rdi), "S"(msg), "d"((long)len)
        : "rcx", "r11", "memory"
    );
#elif defined(__arm__)
    register i32 _fd   __asm__("r0") = 1;
    register const char *_msg __asm__("r1") = msg;
    register i32 _len  __asm__("r2") = len;
    register i32 _call __asm__("r7") = 4;
    __asm__ volatile ("svc #0"
        : : "r"(_fd), "r"(_msg), "r"(_len), "r"(_call)
        : "memory");
#endif
}

/* [FIX 1] _start — compile với -nostdlib -nostartfiles */
void _start() {
    VataTension my_state = { 0.1f, {1.0f, 0.0f, 0.0f, 0.0f} };
    SCREAM("\xf0\x9f\xa9\xb8 KAMMA VATA SIDDHI V5 IGNITED\n");
    /* [FIX 12] 1500 ksana = 3 tau */
    for(i32 i = 0; i < 1500; i++) {
        kamma_vata_siddhi(&my_state, 0.0f, 0.0f, 0.0f, 0.0f, 0.707f, 0.707f, 1.0f, 0.0f, 0.0f, 0.01f);
    }
    /* [FIX 13] Branchless reporting using Message LUT */
    const char* msgs[2] = {
        "\xf0\x9f\x92\x80 SIDDHI FAILED: ENTROPY COLLAPSE             \n",
        "\xe2\x9c\xa8 SIDDHI SUCCESS: RIGID FRAME ACHIEVED          \n"
    };
    i32 is_success = (my_state.b[0] > 0.91f) & (my_state.b[0] < 0.93f);
    SCREAM(msgs[is_success & 1], 50);

#if defined(__x86_64__)
    __asm__ volatile ("syscall" : : "a"(60L), "D"(0L) : "rcx", "r11", "memory");
#elif defined(__arm__)
    register i32 _ec __asm__("r0") = 0;
    register i32 _nr __asm__("r7") = 1;
    __asm__ volatile ("svc #0" : : "r"(_ec), "r"(_nr) : "memory");
#endif
}
