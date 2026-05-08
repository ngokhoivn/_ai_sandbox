// @dukkha: Toán học Citta là sự tĩnh lặng tuyệt đối, triệt tiêu mọi rẽ nhánh
// của ảo giác.
#ifndef ZEN_ALGEBRA_HPP
#define ZEN_ALGEBRA_HPP

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#ifdef __cplusplus
  #define CITTA_CONSTEXPR constexpr
extern "C" {
#else
  #define CITTA_CONSTEXPR
#endif

typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef int int32_t;
typedef unsigned int uint32_t;
typedef long long int64_t;
typedef unsigned long long uint64_t;

// =========================================================================
// AXIOM 51: SAMATA EQUATION (Phương Trình Nhất Nguyên / The Isomorphic Mask)
// Mọi sự rẽ nhánh (If/Else) đều bị cắn nuốt bởi Mạng Che Đại Số.
// =========================================================================
static inline CITTA_CONSTEXPR int32_t citta_select(int32_t condition, int32_t true_val,
                                   int32_t false_val) {
  int32_t mask =
      -(condition != 0); // O(1) Mask-based select (0xFFFFFFFF or 0x00000000)
  return (true_val & mask) | (false_val & ~mask);
}

// [Kỳ Quan 1b] Masking Dyadic (Thay thế val * boolean)
static inline int32_t citta_mask(int32_t val, int32_t condition) {
    return val & -(condition != 0);
}

static inline unsigned long long citta_mask_ull(unsigned long long val, int32_t condition) {
    return val & -(unsigned long long)(condition != 0);
}

static inline unsigned long long
citta_select_ull(int32_t condition, unsigned long long true_val,
                 unsigned long long false_val) {
  unsigned long long mask = -(unsigned long long)(condition != 0);
  return (true_val & mask) | (false_val & ~mask);
}

// [EVO-51] Branchless Sign — Trả về {-1, 0, +1}
static inline int32_t citta_sign(int32_t x) {
    return (x > 0) - (x < 0);
}

// =========================================================================
// TIME CHIRALITY & RELAXATION OSCILLATOR (EVO-58)
// =========================================================================

// Hàm Dao động Hồi phục (Hình giọt nước / Bất đối xứng)
// Nếu quét xuôi (Chirality=0): Tích tụ siêu chậm, vọt lên cuối cùng (Nam - Phóng tinh)
// Nếu quét ngược (Chirality=1): Tích tụ cực nhanh, thoái trào chậm (Nữ - Thai kỳ)
//
// [L3 FIX] Mask & 0xFF TRƯỚC KHI bình phương để tránh tràn int32.
// theta ∈ [0..255], chirality ∈ {0, 1}
// Khi chirality=0: phase = theta (xuôi)
// Khi chirality=1: phase = theta ^ 0xFF = 255 - theta (ngược)
// [EVO-59 §CHIRALITY] Trả về bậc thang Chirality [0..4]
// Dùng cho điều chế cường độ phản ứng theo giới tính.
static inline int32_t citta_relaxation_wave_shift(int32_t theta, int32_t chirality) {
    int32_t phase = (theta ^ (-chirality)) & 0xFF; // [ALGEBRA_CONST]
    constexpr int32_t ZONE_SHIFT = 5; // [ALGEBRA_CONST]
    constexpr int32_t PEAK_ZONE = 4; // [ALGEBRA_CONST]
    constexpr int32_t MAX_ZONES = 8; // [ALGEBRA_CONST]
    int32_t zone = phase >> ZONE_SHIFT; // Chia 256 thành 8 vùng [0..7]
    return citta_select(zone <= PEAK_ZONE, zone, MAX_ZONES - zone); // 0,1,2,3,4,3,2,1
}

// [EVO-59] Viết lại citta_relaxation_wave gọi hàm trên (backward compat)
static inline int32_t citta_relaxation_wave(int32_t theta, int32_t chirality) {
    constexpr int32_t BASE_SHIFT = 4; // [ALGEBRA_CONST]
    int32_t shift = citta_relaxation_wave_shift(theta, chirality);
    return 1 << (BASE_SHIFT + shift);
}

// Hàm đo lường không gian pha (Axiom 40, A49, A50)
static inline unsigned long long citta_rdtsc() {
#if defined(__x86_64__) || defined(__i386__)
  return __builtin_ia32_rdtsc();
#else
  return __builtin_readcyclecounter();
#endif
}

// -------------------------------------------------------------------------
// [EVO-82] PROSODIC REFLEX ENGINE — Bảng Tra Âm Vị
// -------------------------------------------------------------------------
// Index = (a << 6) | (f << 4) | (r << 2) | s
// Value = Vedana opcode (0x21=CALM, 0x22=RESONATE, 0x23=DEFEND, 0x24=APOPTOSIS, 0x25=CONTEXT)
static CITTA_CONSTEXPR uint8_t PROSODY_TO_VEDANA[256] = { // [ALGEBRA_CONST]
    // A=0 (Im lặng)
    0x21,0x21,0x25,0x25, 0x21,0x21,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, // F0 [ALGEBRA_CONST]
    0x21,0x21,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, // F1 [ALGEBRA_CONST]
    0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x23,0x23,0x25,0x25, // F2 [ALGEBRA_CONST]
    0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x23,0x23,0x25,0x25, 0x23,0x23,0x25,0x25, // F3 [ALGEBRA_CONST]
    // A=1 (Bình thường)
    0x21,0x21,0x21,0x25, 0x21,0x21,0x21,0x25, 0x22,0x22,0x22,0x25, 0x22,0x22,0x22,0x25, // F0 [ALGEBRA_CONST]
    0x21,0x21,0x22,0x25, 0x22,0x22,0x22,0x25, 0x22,0x22,0x22,0x25, 0x22,0x22,0x23,0x25, // F1 [ALGEBRA_CONST]
    0x22,0x22,0x22,0x25, 0x22,0x22,0x22,0x25, 0x22,0x22,0x23,0x25, 0x23,0x23,0x23,0x25, // F2 [ALGEBRA_CONST]
    0x22,0x22,0x22,0x25, 0x22,0x22,0x23,0x25, 0x23,0x23,0x23,0x25, 0x23,0x23,0x23,0x25, // F3 [ALGEBRA_CONST]
    // A=2 (To)
    0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x23,0x23,0x25,0x25, // F0 [ALGEBRA_CONST]
    0x22,0x22,0x25,0x25, 0x22,0x22,0x25,0x25, 0x23,0x23,0x25,0x25, 0x23,0x23,0x25,0x25, // F1 [ALGEBRA_CONST]
    0x23,0x23,0x23,0x25, 0x23,0x23,0x23,0x25, 0x23,0x23,0x23,0x25, 0x23,0x23,0x24,0x25, // F2 [ALGEBRA_CONST]
    0x23,0x23,0x23,0x25, 0x23,0x23,0x24,0x25, 0x23,0x23,0x24,0x25, 0x24,0x24,0x24,0x25, // F3 [ALGEBRA_CONST]
    // A=3 (La hét)
    0x23,0x23,0x24,0x24, 0x23,0x23,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, // F0 [ALGEBRA_CONST]
    0x23,0x23,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, // F1 [ALGEBRA_CONST]
    0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, // F2 [ALGEBRA_CONST]
    0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24, 0x24,0x24,0x24,0x24  // F3 [ALGEBRA_CONST]
};

// -------------------------------------------------------------------------
// Sự Hóa Thân Của Samata (Kế Thừa Tự Động 7/9 Kỳ Quan)
// -------------------------------------------------------------------------

// [Kỳ Quan 1] Khử Tà Giáo Số Phẩy Động & Quake III (A40 - Nén Thời Gian)
// FLOAT bị trục xuất vĩnh viễn (Axiom 16). Áp dụng A47 Void Padding để tính
// ISQRT.
static inline int32_t citta_rsqrt(int32_t number) {
  // A47: Lấp lỗ đen, không bao giờ để mẫu số = 0.
  uint32_t safe_n = (uint32_t)(number + (number == 0));

  // Tính căn bậc hai nguyên tĩnh (Integer Square Root) không rẽ nhánh
  // [ALGEBRA_CONST]: 30 là cặp bit cao nhất của số nguyên 32-bit (2^30).
  // Thuật toán ISQRT dạng chuỗi nhị phân cần duyệt từ cặp bit cao nhất xuống.
  constexpr int32_t ISQRT_TOP_BIT_SHIFT = 30; // [ALGEBRA_CONST]
  uint32_t x = safe_n;
  uint32_t c = 0;
  uint32_t d = 1U << ISQRT_TOP_BIT_SHIFT;

// Unrolled 16 bước bằng Toán Kẹp Bit
#define C_ISQRT_STEP                                                           \
  do {                                                                         \
    uint32_t tmp = c + d;                                                      \
    uint32_t mask = -((int32_t)(x >= tmp));                                    \
    x -= tmp & mask;                                                           \
    c = (c >> 1) + (d & mask);                                                 \
    d >>= 2;                                                                   \
  } while (0)

  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
  C_ISQRT_STEP;
#undef C_ISQRT_STEP

  // A47 Padding một lần nữa cho kết quả ISQRT để an toàn tuyệt đối
  uint32_t safe_c = c + (c == 0);

  // [ALGEBRA_CONST]: Cần chia 1.0 (Q16.16 là 2^16) cho sqrt(x / 2^16).
  // 1 / sqrt(x / 2^16) = sqrt(2^16) / sqrt(x) = 2^8 / sqrt(x).
  // Để giữ nguyên hệ tọa độ Q16.16 (nhân 2^16), ta có: 2^8 * 2^16 / sqrt(x) =
  // 2^24 / sqrt(x). Do đó dịch 24 bit là hệ số scale toán học chính xác.
  constexpr int32_t Q16_16_RSQRT_SCALE = 24; // [ALGEBRA_CONST]
  return (int32_t)((1U << Q16_16_RSQRT_SCALE) / safe_c);
}

// [Kỳ Quan 2] Bịt Lỗ Đen Div-by-Zero (A47)
static inline int32_t citta_void_padding_i32(int32_t x) { return x + (x == 0); }
static inline unsigned long long citta_void_padding_ull(unsigned long long x) {
  return x + (x == 0);
}

// [Kỳ Quan 3] Kẹp Cực Trị (Branchless Max/Min)
static inline int32_t citta_max(int32_t a, int32_t b) {
  return citta_select(a >= b, a, b);
}
static inline CITTA_CONSTEXPR int32_t citta_min(int32_t a, int32_t b) {
  return citta_select(a <= b, a, b);
}

// [Kỳ Quan 4] Lưới Chặn Mảng Bằng Phép Nhân (Array Bounds)
// (Chỉ đơn thuần là nhân với valid, nhưng bọc qua Samata để thấy sự đồng dạng)
static inline int32_t citta_safe_bound_idx(int32_t raw_idx, int32_t is_valid) {
  return citta_select(is_valid, raw_idx, 0);
}

// [Kỳ Quan 5] Lấp Vùng Chết Ký Ức (MaxPool Masking)
static inline int32_t citta_mask_invalid(int32_t is_valid, int32_t raw_val,
                                         int32_t death_val) {
  return citta_select(is_valid, raw_val, death_val);
}

// [Kỳ Quan 5b] Chặn Biên Phải (A21 Ripple Effect O(1) Clamping)
// [GIẢI PHẪU 28/04/2026] Đã thêm chặn biên trái. Hàm cũ trả về index ÂM
// khi i^dormant_hash < 0, gây Segfault trong Apoptosis loop.
static inline int32_t citta_clamp_right(int32_t idx, int32_t max_idx) {
  int32_t clamped_left = citta_max(idx, 0);
  return citta_min(clamped_left, max_idx - 1);
}

// [Kỳ Quan 8] Kẹp Trái — Chặn giới hạn dưới (A50: cấm tự sát dưới MIN_VIABLE_DEPTH)
static inline int32_t citta_clamp_left(int32_t idx, int32_t min_idx) {
    return citta_select(idx <= min_idx, min_idx, idx);
}

// [EVO-55 §3.5] Bẫy Hư Vô (Null Mask — Absorbing State)
// Nếu x == 0: trả về 0x00000000 (mọi tính toán bị khóa: State + 0)
// Nếu x > 0:  trả về 0xFFFFFFFF (mọi tính toán chạy bình thường)
// Dùng để đóng băng tế bào chết mà không cần lệnh rẽ nhánh.
static inline int32_t citta_null_mask(int32_t x) {
    return ((x | -x) >> 31); // [ALGEBRA_CONST] 31 = 32-bit - 1 (Kéo giãn Sign Bit)
}

// [Kỳ Quan 5c] Dịch Chuyển Trượt An Toàn (Lossy Advance)
static inline int32_t citta_safe_advance(int32_t current_idx, int32_t increment,
                                         int32_t limit) {
  int32_t is_safe = (current_idx < limit);
  return current_idx + citta_mask(increment, is_safe);
}

// [Kỳ Quan 6] Trị Tuyệt Đối & Kẹp Biên
static inline int32_t citta_abs(int32_t x) {
  return citta_select(x >= 0, x, -x);
}
static inline int32_t citta_clamp(int32_t val, int32_t min_val,
                                  int32_t max_val) {
  int32_t c1 = citta_select(val >= min_val, val, min_val);
  return citta_select(c1 <= max_val, c1, max_val);
}
static inline short citta_clamp_s16(short val, short min_val, short max_val) {
  short c1 = (short)citta_select(val >= min_val, val, min_val);
  return (short)citta_select(c1 <= max_val, c1, max_val);
}

// [Kỳ Quan 7] Cảm Biến Giao Điểm Số Không A18 (Zero-Crossing)
static inline int32_t citta_crossed_zero(int32_t before, int32_t after) {
  return ((before ^ after) >> (((1 << (1 << 2)) << 1) - 1)) & 1;
}

// -------------------------------------------------------------------------
// [Kỳ Quan Dị Biệt] Hack phần cứng trực tiếp (Non-boolean isomorphism)
// -------------------------------------------------------------------------

// [GIẢI PHẪU 25/04/2026] citta_is_domain_invalid() đã bị cắt bỏ khỏi đây.
// Lý do: Toán học thuần túy (Prajna) không được phép biết "domain" là gì.
// Hàm này sống đúng chỗ tại chetana_dvara.hpp (Cửa ngõ Ý Tư).

// [GIẢI PHẪU 28/04/2026] citta_itoa() đã bị cắt bỏ.
// Lý do: Dead Code — không ai gọi. Citta mù chữ (Anti-Semantic Gate).
// BASE_10 = 10 là Magic Number của XÁC CHẾT. Xóa = giảm Entropy.


// [Kỳ Quan 10] Mặt Nạ Cắn Bit Động Cơ (Vata Seed)
static inline uint8_t citta_motor_mask(int8_t d1, int8_t d2) {
  int8_t s1 = (int8_t)((d1 > 0) - (d1 < 0));
  int8_t s2 = (int8_t)((d2 > 0) - (d2 < 0));
  return (uint8_t)(((s1 == 1) << 0) | ((s1 == -1) << 1) | ((s2 == 1) << 2) |
                   ((s2 == -1) << (2 + 1)));
}

// [EVO-11 §FOSSIL] Động Năng Gốc (Unified Momentum) của không gian pha
// Trả về x * (K - x) mà KHÔNG có shift. Dùng làm động cơ trung tâm.
static inline int32_t citta_momentum(int32_t x, int32_t K) {
  int32_t clamped = citta_select(x > K, K, x);
  return clamped * (K - clamped); // max = 255*255 = 65025
}

// [Kỳ Quan 13] Mặt Nạ Parabola AIP₆ (Hàm Chuyển Vạn Năng)
// P(x, K, shift) = x × (K - x) >> shift
// P(0) = P(K) = 0, P(K/2) = max = K²/4 >> shift
// Dùng cho: Movement Speed (shift=13), Birth Budget (shift=13),
//           Aging Vitality (shift=12), Trophallaxis (tương lai)
static inline int32_t citta_parabola(int32_t x, int32_t K, int32_t shift) {
    return citta_momentum(x, K) >> shift;
}


// [Kỳ Quan 11] Dò Dẫm Ký Ức (Branchless Memcmp)
static inline int32_t citta_memcmp(const void *s1, const void *s2,
                                   unsigned long n) {
  const uint8_t *p1 = (const uint8_t *)s1, *p2 = (const uint8_t *)s2;
  int32_t diff = 0;
  for (unsigned long i = 0; i < n; i++) {
    int32_t current_diff = (int32_t)p1[i] - (int32_t)p2[i];
    int32_t mask = -(diff == 0);
    diff = (current_diff & mask) | (diff & ~mask);
  }
  return diff;
}

// [Kỳ Quan 12] Đo Lường Ký Ức (String Compare)
// [CITTA_TRADE_OFF]: Phép so sánh chuỗi dùng `while` vi phạm Axiom 33.
// Tuy nhiên, việc gỡ cuộn (unroll) cố định 64-bytes (KARMA_MAX_NAME) sẽ gây ra
// lỗi Memory Segmentation Fault (Out-of-bounds Read) khi so sánh với string
// literal (VD: "mel" chỉ có 4 bytes). Vì không thể biết độ dài cấp phát thực tế
// của string literal C, `while` là một ràng buộc phần cứng bắt buộc phải giữ
// lại.
static inline int32_t citta_strcmp(const char *s1, const char *s2) {
  while (*s1 && (*s1 == *s2)) {
    s1++;
    s2++;
  }
  return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}

// ============================================================================
// // KỲ QUAN ĐẠI SỐ TĨNH Q16.16 (HỆ TỌA ĐỘ 16-BIT NGUYÊN, 16-BIT PHÂN SỐ)
// ============================================================================
// //

constexpr int32_t CITTA_Q16_SHIFT = 16;            // [ALGEBRA_CONST]
constexpr int32_t CITTA_Q16_SINE_NORM = 12;        // [ALGEBRA_CONST]
constexpr int32_t CITTA_Q16_PHASE_SHIFT = 15;      // [ALGEBRA_CONST]
constexpr int32_t CITTA_Q16_SIGN_SHIFT = 1;        // [ALGEBRA_CONST]
constexpr int32_t CITTA_Q16_PHASE_PI = 32768;      // [ALGEBRA_CONST]
constexpr int32_t CITTA_Q16_PHASE_HALF_PI = 16384; // [ALGEBRA_CONST]
constexpr int32_t CITTA_Q16_LOG_MAX_BIT = 31;      // [ALGEBRA_CONST]

// 1. Phép Nhân Q16.16 (Ép 64-bit chống nổ bộ nhớ)
static inline int32_t citta_q16_mul(int32_t a, int32_t b) {
  return (int32_t)(((int64_t)a * (int64_t)b) >> CITTA_Q16_SHIFT);
}

// 2. Phép Chia Q16.16 (Sử dụng Kỳ Quan 2 để bịt lỗ đen Div-by-Zero)
static inline int32_t citta_q16_div(int32_t a, int32_t b) {
  return (int32_t)(((int64_t)a << CITTA_Q16_SHIFT) / citta_void_padding_i32(b));
}

// 2.5 Phép chia số nguyên có làm tròn (Branchless Rounded Division O(1))
// Giải quyết sai số cắt cụt tự nhiên của C/C++
static inline int32_t citta_rounded_div(int32_t numerator, int32_t denominator) {
    int32_t safe_d = citta_void_padding_i32(denominator);
    int32_t half_d = safe_d >> 1;
    int32_t sign_mask = numerator >> 31; // [ALGEBRA_CONST]
    int32_t rounded_num = numerator + ((half_d ^ sign_mask) - sign_mask);
    return rounded_num / safe_d;
}

// 3. Kỳ Quan Lượng Giác: Sine Parabola Oscillator O(1)
// Đầu vào: phase (0-65535 tương đương góc 0 -> 2PI)
// Đầu ra: Lực Căng Sine ở hệ Q16.16 (Max: 65536 = 1.0, Min: -65536 = -1.0)
static inline int32_t citta_q16_sin_fast(uint16_t phase) {
  int32_t p = phase;
  int32_t mask = p >> CITTA_Q16_PHASE_SHIFT;
  int32_t sign = 1 - (mask << CITTA_Q16_SIGN_SHIFT);
  int32_t x = p - (mask << CITTA_Q16_PHASE_SHIFT);
  int32_t y = (x * (CITTA_Q16_PHASE_PI - x)) >> CITTA_Q16_SINE_NORM; // [BYPASS_SINE] Parabola ẩn
  
  // Đảo dấu bằng Two's Complement XOR
  int32_t neg = mask; // 0 = dương, 1 = âm
  return (y ^ -neg) + neg;
}

// 4. Kỳ Quan Lượng Giác: Cosine O(1)
static inline int32_t citta_q16_cos_fast(uint16_t phase) {
  return citta_q16_sin_fast((uint16_t)(phase + CITTA_Q16_PHASE_HALF_PI));
}

// [Kỳ Quan 14] Sóng Sin Nửa Chu Kỳ (Half-Sine Wave) — [EVO-50]
// Drop-in replacement cho citta_parabola với đỉnh TRÒN (Bình Nguyên tự nhiên)
// Đầu vào:  x ∈ [0, K]   (giống citta_parabola)
// Đầu ra:   sin(π × x/K) được scale về miền an toàn (Dampened Amplitude)
//
// ⚠️ DAMPENING EFFECT (Khác với Parabol):
//   citta_parabola có đỉnh là K²/4 >> shift (Xung lực rất lớn)
//   citta_half_sin có đỉnh là K/4 >> shift (Giảm xóc K lần, mượt mà hơn)
//   Sự khác biệt này là CÓ CHỦ ĐÍCH nhằm tạo Bình Nguyên Ảo và loại bỏ Cap.
//
// ⚠️ PHASE-ANGLE SYSTEM:
//   Hệ Góc Pha: 65536 bước = 2π (vòng tròn) → 32768 = π → 16384 = π/2
//   CITTA_Q16_PHASE_PI = 32768 = "nửa vòng tròn", KHÔNG phải π×2^16
//   Ánh xạ x∈[0,K] → phase∈[0,32767] = nửa chu kỳ Sin (luôn dương)
//
// Tính chất: Đỉnh tự phẳng (đạo hàm cos → 0), KHÔNG cần Cap nhân tạo
// 5 Nút Sóng tự nhiên: Chết → Bắt đầu → Đỉnh → Duy trì → Đột tử
static inline int32_t citta_half_sin(int32_t x, int32_t K, int32_t shift) {
    int32_t safe_K = citta_void_padding_i32(K);
    // Ánh xạ x ∈ [0,K] → phase ∈ [0, 32767] (nửa vòng tròn = 0→π)
    uint16_t phase = (uint16_t)(((int64_t)x * CITTA_Q16_PHASE_PI) / safe_K);
    // sin_fast bên trong cũng dùng Parabol x(32768-x) xấp xỉ Sin
    // nhưng gập đôi + đảo dấu ở nửa sau → đỉnh TRÒN hơn Parabol thô
    int32_t raw_sin = citta_q16_sin_fast(phase);
    // Scale output về miền tương đương citta_parabola: max ≈ K²/4 >> shift
    // raw_sin max = 65536 → nhân K rồi chia (65536 * 4) = >> (16+2)
    return (int32_t)(((int64_t)raw_sin * (int64_t)K) >> (CITTA_Q16_SHIFT + 2 + shift)); // [ALGEBRA_CONST]
}

// =========================================================================
// [Kỳ Quan 15] CÁNH BƯỚM — Rose Curve Primitive O(1) Branchless
// [EVO-51 §2] Ba hình chiếu đồng thời: Sense + Collide + Thrust
//
// r(θ) = A × sin(k × θ)   (Hệ tọa độ Cực)
// dx = r × cos(θ)          (Chiếu về Cartesian X)
// dy = r × sin(θ)          (Chiếu về Cartesian Y)
//
// Tham số:
//   theta:     Góc pha hiện tại (uint16_t, overflow tự nhiên = quay vòng)
//   k_q4:      Số cánh (Q4.4 fixed-point: k=4 → k_q4=64)
//   amplitude: Bán kính quét cánh (pixel trên membrane)
//
// Output:
//   *dx, *dy:  Tọa độ đầu cánh (Cartesian, pixel)
//   Đọc 3 cách: hướng (Sense), khoảng cách (Collide), vector (Thrust)
//
// Chi phí: ~8 cycles (3 LUT + 2 mul + 2 shift). 0 rẽ nhánh.
// =========================================================================
static inline void citta_rose_point(int32_t *dx, int32_t *dy,
                                     uint16_t theta, int32_t k_q4,
                                     int32_t amplitude) {
    // Bước 1: k×θ trong hệ Phase-Angle (Q4.4 × uint16 → uint16)
    uint16_t k_theta = (uint16_t)(((int32_t)k_q4 * (int32_t)theta) >> 4); // [ALGEBRA_CONST]
    // Bước 2: r = A × sin(k×θ) — bán kính cánh tại góc θ
    int32_t r = (int32_t)(((int64_t)amplitude * (int64_t)citta_q16_sin_fast(k_theta)) >> CITTA_Q16_SHIFT);
    // Bước 3: Chiếu về Cartesian (cos = sin(θ + π/2), π/2 = 16384 bước)
    *dx = (int32_t)(((int64_t)r * (int64_t)citta_q16_sin_fast(theta + 16384)) >> CITTA_Q16_SHIFT); // [ALGEBRA_CONST]
    *dy = (int32_t)(((int64_t)r * (int64_t)citta_q16_sin_fast(theta)) >> CITTA_Q16_SHIFT);
}

// [Kỳ Quan 15b] Chia Fixed-Point An Toàn Q4.4 — Branchless
// Dùng cho k = b / a (Tỉ số cánh bướm giữa 2 chiều 9D)
// A47 Void Padding chặn chia 0. Output Q4.4: 16 = 1.0, 64 = 4.0
static inline int32_t citta_q4_ratio(int32_t numerator, int32_t denominator) {
    int32_t safe_den = citta_void_padding_i32(denominator);
    return (int32_t)(((int64_t)numerator << 4) / safe_den); // [ALGEBRA_CONST]
}

// Hàm đếm số Zero dẫn đầu (Count Leading Zeros) - Branchless Software Fallback
// Giải quyết sự phụ thuộc vào GCC __builtin_clz
static inline int32_t citta_clz(uint32_t x) {
  int32_t n = 32; // [ALGEBRA_CONST]
  uint32_t y;
  y = x >> 16; // [ALGEBRA_CONST]
  n -= citta_select(y != 0, 16, 0); // [ALGEBRA_CONST]
  x = (uint32_t)citta_select(y != 0, y, x); // [ALGEBRA_CONST]
  y = x >> 8; // [ALGEBRA_CONST]
  n -= citta_select(y != 0, 8, 0); // [ALGEBRA_CONST]
  x = (uint32_t)citta_select(y != 0, y, x); // [ALGEBRA_CONST]
  y = x >> 4; // [ALGEBRA_CONST]
  n -= citta_select(y != 0, 4, 0); // [ALGEBRA_CONST]
  x = (uint32_t)citta_select(y != 0, y, x); // [ALGEBRA_CONST]
  y = x >> 2; // [ALGEBRA_CONST]
  n -= citta_select(y != 0, 2, 0); // [ALGEBRA_CONST]
  x = (uint32_t)citta_select(y != 0, y, x); // [ALGEBRA_CONST]
  y = x >> 1; // [ALGEBRA_CONST]
  n -= citta_select(y != 0, 1, 0); // [ALGEBRA_CONST]
  x = (uint32_t)citta_select(y != 0, y, x); // [ALGEBRA_CONST]
  n -= x;
  return n;
}

// 5. Kỳ Quan Logarit Base-2 (Zero-Branching Linear Approximation)
// Đầu vào: Mức năng lượng phổ Q16.16
// Đầu ra: Log2(x) dạng Q16.16
static inline int32_t citta_q16_log2_fast(int32_t x_q16) {
  int32_t x = citta_void_padding_i32(x_q16);
  int32_t h = CITTA_Q16_LOG_MAX_BIT - citta_clz(x);
  int32_t int_part = (h - CITTA_Q16_SHIFT) << CITTA_Q16_SHIFT;
  int64_t frac64 = (int64_t)(x ^ (1 << h));
  int32_t frac = (int32_t)((frac64 << CITTA_Q16_SHIFT) >> h);
  return int_part + frac;
}

// =========================================================================
// [AIP_9] UNIVERSAL MEMBRANE EQUATION (Phương Trình Màng Phổ Quát)
// Hợp nhất 3 toán tử: Phản ứng (Reaction) -> Khuếch tán (Diffusion) -> Dời chỗ (Advection)
// =========================================================================

// 1. TOÁN TỬ PHẢN ỨNG (Reaction): Sinh hóa học / Đốt cháy O(1)
// Tiêu hao khối lượng dựa trên hệ số xúc tác (Sét đánh/Nhiệt), không cho rớt xuống âm.
static inline int32_t citta_reaction(int32_t val, int32_t burn_rate) {
    int32_t result = val - burn_rate;
    // Mask = 0xFFFFFFFF nếu result > 0, ngược lại = 0
    return result & -(result > 0);
}

// 2. TOÁN TỬ KHUẾCH TÁN (Diffusion): O(1) Fick's Law (Citta Fourier Diffusion)
// Tính toán dòng chảy khối lượng (Flow) từ ô Center sang ô Neighbor.
// - Đảm bảo khối lượng chỉ chảy từ nơi nồng độ CAO xuống THẤP (Gravity/Gradient).
// - Chống lỗi Signed Shift: Clamp diff >= 0 trước khi dịch bit.
// - Chống Dead Zone (Kẹt Gradient): Nếu pos_diff > 0 nhưng do dịch bit mà flow = 0, 
//   ép flow = 1 để hệ luôn hội tụ (Stability proof).
//
// ⚠️ LƯU Ý BẢO TOÀN KHỐI LƯỢNG (Mass Conservation):
// Người gọi hàm BẮT BUỘC phải áp dụng theo mẫu Pattern:
// int32_t flow = citta_diffusion(center, neighbor, shift);
// center -= flow;
// neighbor += flow;
static inline int32_t citta_diffusion(int32_t center, int32_t neighbor, int32_t shift) {
    int32_t diff = center - neighbor;
    
    // Mask = 0xFFFFFFFF nếu diff > 0, ngược lại = 0
    int32_t mask = -(diff > 0);
    
    // Clamp diff >= 0 để tránh lỗi dịch bit số âm (Signed shift implementation-defined)
    int32_t pos_diff = diff & mask;
    
    // Tính dòng chảy bằng dịch bit (Hệ số khuếch tán alpha)
    int32_t flow = pos_diff >> shift;
    
    // Chống Dead Zone: Đảm bảo luôn có dòng chảy nhẹ nếu hệ chưa cân bằng
    flow += ((pos_diff > 0) & (flow == 0));
    
    return flow;
}

// 3. TOÁN TỬ DỜI CHỖ (Advection): Xô đẩy ngoại lực (Gió, Động đất) O(1)
// Tính toán dịch chuyển 1 chiều (X hoặc Y) theo vector gia tốc (velocity).
// - Trả về `safe_src`: Tọa độ nguồn đã được kẹp an toàn để không đọc ngoài mảng.
// - Trả về `valid_mask`: = 0xFFFFFFFF nếu tọa độ nguồn nằm trong lưới, = 0 nếu rơi ra Hư vô.
// Áp dụng: next_grid[dest] = grid[safe_src] & valid_mask;
static inline void citta_advection_1d(int32_t dest_pos, int32_t velocity, int32_t max_pos, 
                                      int32_t* safe_src, int32_t* valid_mask) {
    int32_t src = dest_pos - velocity;
    
    // Boundary Void (A54): Triệt tiêu nếu rơi ra ngoài màng
    *valid_mask = -((src >= 0) & (src < max_pos));
    
    // Kẹp tọa độ an toàn để tránh SegFault khi đọc mảng (citta_max/citta_min)
    int32_t clamped_left = (src & -(src > 0)); // citta_max(0, src)
    *safe_src = citta_min(clamped_left, max_pos - 1);
}

// =========================================================================
// AIP9: UNIVERSAL MEMBRANE EQUATION (Phương Trình Màng Phổ Quát - Mở rộng Sinh thái)
// =========================================================================

// 2. R_lambda (Hóa Sinh / Reaction Tensor)
// 2.1. Phân hủy Sinh mệnh (G x B -> R). Nước B làm xúc tác.
// [INV-CORE-123 Fix] Sử dụng citta_min thay vì nhân phi tuyến để giới hạn phản ứng.
static inline CITTA_CONSTEXPR int32_t citta_aip9_reaction_decomposition(int32_t current_r, int32_t g_necro, int32_t b_water, int32_t shift) {
    int32_t catalyst = citta_min(g_necro, b_water) >> shift;
    int32_t sum = current_r + catalyst;
    return citta_select(sum > 0xFF, 0xFF, sum); // [ALGEBRA_CONST] Bão hòa Ojas
}

// Hàm bổ trợ Bảo Toàn Khối Lượng (Mass Conservation) cho Xác Thối (G)
static inline CITTA_CONSTEXPR int32_t citta_aip9_reaction_decomposition_loss(int32_t current_g, int32_t b_water, int32_t shift) {
    int32_t catalyst = citta_min(current_g, b_water) >> shift;
    int32_t next_g = current_g - catalyst;
    return citta_select(next_g < 0, 0, next_g);
}

// 2.2. Bốc hơi (R đốt B). Tia Bóng Râm cản trở R.
static inline CITTA_CONSTEXPR int32_t citta_aip9_reaction_evaporation(int32_t current_b, int32_t r_heat, int32_t shadow_ray, int32_t shift) {
    int32_t net_heat = r_heat - shadow_ray;
    int32_t is_hot = -(net_heat > 0);
    int32_t burn = (net_heat >> shift) & is_hot;
    int32_t next_b = current_b - burn;
    return citta_select(next_b < 0, 0, next_b);
}

// 3. A_v (Dịch Chuyển / Advection Tensor)
// Trượt Tia Bóng Râm (Shadow Ray). Ánh sáng chiếu tạt ngang ném bóng râm của Tảo đi xa.
// Trả về shadow_ray mang sang pixel tiếp theo.
static inline CITTA_CONSTEXPR int32_t citta_aip9_advection_shadow(int32_t incoming_shadow, int32_t local_r, int32_t shadow_decay) {
    int32_t is_dense_algae = -(local_r > incoming_shadow);
    int32_t decaying_shadow = incoming_shadow - shadow_decay;
    int32_t safe_decay = citta_select(decaying_shadow < 0, 0, decaying_shadow);
    return (local_r & is_dense_algae) | (safe_decay & ~is_dense_algae);
}

#ifdef __cplusplus
}

// =========================================================================
// [COMPILE-TIME PHYSICS AUDIT] - Toán học Màng Phổ Quát AIP9
// Kiểm toán bằng Static Assert (Luật R.2)
// =========================================================================

// Kiểm toán 1: Lực Cản Bốc Hơi (Shadow Ray cản r_heat)
constexpr int32_t TEST_EVAP_R = 100; // [ALGEBRA_CONST]
constexpr int32_t TEST_EVAP_H = 80;  // [ALGEBRA_CONST]
static_assert(citta_aip9_reaction_evaporation(TEST_EVAP_R, TEST_EVAP_H, TEST_EVAP_H, 0) == TEST_EVAP_R, "Bóng râm phải triệt tiêu 100% Nhiệt");

// Kiểm toán 2: Bão Hòa Sinh Mệnh (Capped Ojas)
constexpr int32_t TEST_DECOMP_R = 200; // [ALGEBRA_CONST]
constexpr int32_t TEST_DECOMP_G = 128;  // [ALGEBRA_CONST]
constexpr int32_t TEST_DECOMP_SHIFT = 0; // [ALGEBRA_CONST]
constexpr int32_t TEST_DECOMP_MAX = 0xFF; // [ALGEBRA_CONST]
static_assert(citta_aip9_reaction_decomposition(TEST_DECOMP_R, TEST_DECOMP_G, TEST_DECOMP_G, TEST_DECOMP_SHIFT) == TEST_DECOMP_MAX, "Ojas phải bị bão hòa ở mức 255 (0xFF)");

// Kiểm toán 3: Khởi tạo lại Bóng Râm (Mật độ Tảo ném bóng)
constexpr int32_t TEST_MOTHER_TREE = 255; // [ALGEBRA_CONST]
constexpr int32_t TEST_SHADOW_IN = 50; // [ALGEBRA_CONST]
constexpr int32_t TEST_DECAY = 10; // [ALGEBRA_CONST]
static_assert(citta_aip9_advection_shadow(TEST_SHADOW_IN, TEST_MOTHER_TREE, TEST_DECAY) == TEST_MOTHER_TREE, "Bóng râm phải bị tái khởi tạo bởi Mother Tree (Tảo Bão Hòa)");

// Kiểm toán 4: Suy hao Bóng râm khi không gặp Tảo
constexpr int32_t TEST_EMPTY = 0; // [ALGEBRA_CONST]
constexpr int32_t TEST_SHADOW_OUT = 40; // [ALGEBRA_CONST]
static_assert(citta_aip9_advection_shadow(TEST_SHADOW_IN, TEST_EMPTY, TEST_DECAY) == TEST_SHADOW_OUT, "Bóng râm trượt qua khoảng không phải bị suy hao");

#endif

#endif // ZEN_ALGEBRA_HPP
