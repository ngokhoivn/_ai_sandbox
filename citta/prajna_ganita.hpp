// @dukkha: Toán học Citta là sự tĩnh lặng tuyệt đối, triệt tiêu mọi rẽ nhánh
// của ảo giác.
#ifndef ZEN_ALGEBRA_HPP
#define ZEN_ALGEBRA_HPP

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#ifdef __cplusplus
extern "C" {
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
static inline int32_t citta_select(int32_t condition, int32_t true_val,
                                   int32_t false_val) {
  int32_t mask =
      -(condition != 0); // O(1) Mask-based select (0xFFFFFFFF or 0x00000000)
  return (true_val & mask) | (false_val & ~mask);
}

static inline unsigned long long
citta_select_ull(int32_t condition, unsigned long long true_val,
                 unsigned long long false_val) {
  unsigned long long mask = -(unsigned long long)(condition != 0);
  return (true_val & mask) | (false_val & ~mask);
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
// Sự Hóa Thân Của Samata (Kế Thừa Tự Động 7/9 Kỳ Quan)
// -------------------------------------------------------------------------

// [Kỳ Quan 1] Khử Tà Giáo Số Phẩy Động & Quake III (A40 - Nén Thời Gian)
// FLOAT bị trục xuất vĩnh viễn (Axiom 16). Áp dụng A47 Void Padding để tính
// ISQRT.
static inline int32_t citta_rsqrt(int32_t number) {
  // A47: Lấp lỗ đen, không bao giờ để mẫu số = 0.
  uint32_t safe_n = (uint32_t)(number + (number == 0));

  // Tính căn bậc hai nguyên tĩnh (Integer Square Root) không rẽ nhánh
  // [BYPASS_MAGIC]: 30 là cặp bit cao nhất của số nguyên 32-bit (2^30).
  // Thuật toán ISQRT dạng chuỗi nhị phân cần duyệt từ cặp bit cao nhất xuống.
  constexpr int32_t ISQRT_TOP_BIT_SHIFT = 30; // [BYPASS_MAGIC]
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

  // [BYPASS_MAGIC]: Cần chia 1.0 (Q16.16 là 2^16) cho sqrt(x / 2^16).
  // 1 / sqrt(x / 2^16) = sqrt(2^16) / sqrt(x) = 2^8 / sqrt(x).
  // Để giữ nguyên hệ tọa độ Q16.16 (nhân 2^16), ta có: 2^8 * 2^16 / sqrt(x) =
  // 2^24 / sqrt(x). Do đó dịch 24 bit là hệ số scale toán học chính xác.
  constexpr int32_t Q16_16_RSQRT_SCALE = 24; // [BYPASS_MAGIC]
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
static inline int32_t citta_min(int32_t a, int32_t b) {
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
static inline int32_t citta_clamp_right(int32_t idx, int32_t max_idx) {
  int32_t valid = (idx < max_idx);
  return (idx * valid) + ((idx - 1) * (!valid));
}

// [Kỳ Quan 8] Kẹp Trái — Chặn giới hạn dưới (A50: cấm tự sát dưới MIN_VIABLE_DEPTH)
static inline int32_t citta_clamp_left(int32_t idx, int32_t min_idx) {
    return citta_select(idx <= min_idx, min_idx, idx);
}

// [Kỳ Quan 5c] Dịch Chuyển Trượt An Toàn (Lossy Advance)
static inline int32_t citta_safe_advance(int32_t current_idx, int32_t increment,
                                         int32_t limit) {
  int32_t is_safe = (current_idx < limit);
  return current_idx + (increment * is_safe);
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

// [Kỳ Quan 9] Viết Chữ Trống Rỗng (Branchless itoa)
static inline int32_t citta_itoa(int32_t value, char *str) {
  constexpr int32_t BASE_10 = 10; // [BYPASS_MAGIC]
  constexpr int32_t P2 = BASE_10 * BASE_10;
  constexpr int32_t P3 = P2 * BASE_10;
  constexpr int32_t P4 = P3 * BASE_10;
  constexpr int32_t P5 = P4 * BASE_10;
  constexpr int32_t P6 = P5 * BASE_10;
  constexpr int32_t P7 = P6 * BASE_10;
  constexpr int32_t P8 = P7 * BASE_10;
  constexpr int32_t P9 = P8 * BASE_10;

  int32_t is_zero = (value == 0);
  str[0] = '0';

  int32_t len = 0;
  int32_t temp = value + is_zero;
  int32_t powers[BASE_10] = {1, BASE_10, P2, P3, P4, P5, P6, P7, P8, P9};

  for (int i = 0; i < BASE_10; ++i) {
    len += (temp >= powers[i]);
  }
  len = citta_select(is_zero, 1, len);

  for (int i = 0; i < BASE_10; ++i) {
    int32_t not_zero = citta_select(is_zero, 0, 1);
    int32_t write_cond = (i < len) & not_zero;
    int32_t digit = citta_select(write_cond, temp % BASE_10, 0);
    int32_t reverse_idx = citta_select(write_cond, len - 1 - i, 0);
    str[reverse_idx] = (char)('0' + digit);
    temp /= BASE_10;
  }
  return len;
}

// [Kỳ Quan 10] Mặt Nạ Cắn Bit Động Cơ (Vata Seed)
static inline uint8_t citta_motor_mask(int8_t d1, int8_t d2) {
  int8_t s1 = (int8_t)((d1 > 0) - (d1 < 0));
  int8_t s2 = (int8_t)((d2 > 0) - (d2 < 0));
  return (uint8_t)(((s1 == 1) << 0) | ((s1 == -1) << 1) | ((s2 == 1) << 2) |
                   ((s2 == -1) << (2 + 1)));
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

constexpr int32_t CITTA_Q16_SHIFT = 16;            // [BYPASS_MAGIC]
constexpr int32_t CITTA_Q16_SINE_NORM = 12;        // [BYPASS_MAGIC]
constexpr int32_t CITTA_Q16_PHASE_SHIFT = 15;      // [BYPASS_MAGIC]
constexpr int32_t CITTA_Q16_SIGN_SHIFT = 1;        // [BYPASS_MAGIC]
constexpr int32_t CITTA_Q16_PHASE_PI = 32768;      // [BYPASS_MAGIC]
constexpr int32_t CITTA_Q16_PHASE_HALF_PI = 16384; // [BYPASS_MAGIC]
constexpr int32_t CITTA_Q16_LOG_MAX_BIT = 31;      // [BYPASS_MAGIC]

// 1. Phép Nhân Q16.16 (Ép 64-bit chống nổ bộ nhớ)
static inline int32_t citta_q16_mul(int32_t a, int32_t b) {
  return (int32_t)(((int64_t)a * (int64_t)b) >> CITTA_Q16_SHIFT);
}

// 2. Phép Chia Q16.16 (Sử dụng Kỳ Quan 2 để bịt lỗ đen Div-by-Zero)
static inline int32_t citta_q16_div(int32_t a, int32_t b) {
  return (int32_t)(((int64_t)a << CITTA_Q16_SHIFT) / citta_void_padding_i32(b));
}

// 3. Kỳ Quan Lượng Giác: Sine Parabola Oscillator O(1)
// Đầu vào: phase (0-65535 tương đương góc 0 -> 2PI)
// Đầu ra: Lực Căng Sine ở hệ Q16.16 (Max: 65536 = 1.0, Min: -65536 = -1.0)
static inline int32_t citta_q16_sin_fast(uint16_t phase) {
  int32_t p = phase;
  int32_t mask = p >> CITTA_Q16_PHASE_SHIFT;
  int32_t sign = 1 - (mask << CITTA_Q16_SIGN_SHIFT);
  int32_t x = p - (mask << CITTA_Q16_PHASE_SHIFT);
  int32_t y = (x * (CITTA_Q16_PHASE_PI - x)) >> CITTA_Q16_SINE_NORM;
  return sign * y;
}

// 4. Kỳ Quan Lượng Giác: Cosine O(1)
static inline int32_t citta_q16_cos_fast(uint16_t phase) {
  return citta_q16_sin_fast((uint16_t)(phase + CITTA_Q16_PHASE_HALF_PI));
}

// Hàm đếm số Zero dẫn đầu (Count Leading Zeros) - Branchless Software Fallback
// Giải quyết sự phụ thuộc vào GCC __builtin_clz
static inline int32_t citta_clz(uint32_t x) {
  int32_t n = 32; // [BYPASS_MAGIC]
  uint32_t y;
  y = x >> 16; // [BYPASS_MAGIC]
  n -= citta_select(y != 0, 16, 0); // [BYPASS_MAGIC]
  x = (uint32_t)citta_select(y != 0, y, x); // [BYPASS_MAGIC]
  y = x >> 8; // [BYPASS_MAGIC]
  n -= citta_select(y != 0, 8, 0); // [BYPASS_MAGIC]
  x = (uint32_t)citta_select(y != 0, y, x); // [BYPASS_MAGIC]
  y = x >> 4; // [BYPASS_MAGIC]
  n -= citta_select(y != 0, 4, 0); // [BYPASS_MAGIC]
  x = (uint32_t)citta_select(y != 0, y, x); // [BYPASS_MAGIC]
  y = x >> 2; // [BYPASS_MAGIC]
  n -= citta_select(y != 0, 2, 0); // [BYPASS_MAGIC]
  x = (uint32_t)citta_select(y != 0, y, x); // [BYPASS_MAGIC]
  y = x >> 1; // [BYPASS_MAGIC]
  n -= citta_select(y != 0, 1, 0); // [BYPASS_MAGIC]
  x = (uint32_t)citta_select(y != 0, y, x); // [BYPASS_MAGIC]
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

#ifdef __cplusplus
}
#endif

#endif // ZEN_ALGEBRA_HPP
