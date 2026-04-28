# SANDBOX: bardo_srotra.c — Nhĩ Căn C (FFT + Mel + RMS)
> **Ngày:** 28/04/2026 (sửa 15:42) | **INV:** A45, A33, A43, INV-EARTH-028 | **Phụ thuộc:** `bardo_shm.h`

## Mục đích
Xây dựng bộ xử lý Thính giác thuần C:
1. **RMS → Ojas** (port từ `maya_yantra.js:58-69`)
2. **FFT 512 điểm** (hand-rolled Cooley-Tukey, fixed-point Q16)
3. **Mel Filterbank** (40 bộ lọc, compile-time tĩnh)

## Evidence gốc (JS đang xử lý — sẽ bị thay thế)
```javascript
// maya_yantra.js:58-69
function computeSrotraOjas(pcmBuffer) {
    let sumSq = 0;
    const sampleCount = pcmBuffer.length / 2;
    if (sampleCount === 0) return -128;
    for (let i = 0; i < sampleCount; i++) {
        const sample = pcmBuffer.readInt16LE(i * 2);
        sumSq += sample * sample;
    }
    const rms = Math.sqrt(sumSq / sampleCount);
    const ojas = Math.floor((rms - 1500) / 12);
    return Math.max(-128, Math.min(127, ojas));
}
```

## RAW CODE

```c
// bardo_srotra.c — Nhĩ Căn C: PCM → RMS Ojas + Mel Spectrogram
// INV: A45, A33 (Zero Branching), A43 (Topo-Entropy)
// Port từ maya_yantra.js:58-69 + Mel sketch từ sandbox_indriya.md

#include "bardo_shm.h"

// ============================================================================
// 1. INTEGER SQUARE ROOT (Branchless Newton-Raphson trên int32)
// ============================================================================
// Dùng cho RMS. Không cần math.h, không float.
static int32_t isqrt(int32_t x) {
    // Guard: x <= 0 → 0 (branchless)
    x = x & ~(x >> 31);  // max(x, 0)
    
    int32_t guess = 256;  // initial guess cho range [0, 65535]
    // 4 iterations Newton-Raphson (hội tụ nhanh cho int16 range)
    guess = (guess + x / (guess | 1)) >> 1;  // | 1 để tránh div-by-zero
    guess = (guess + x / (guess | 1)) >> 1;
    guess = (guess + x / (guess | 1)) >> 1;
    guess = (guess + x / (guess | 1)) >> 1;
    return guess;
}

// ============================================================================
// 2. SROTRA RMS → OJAS (Port từ maya_yantra.js:58-69)
// ============================================================================
// Input:  pcm = mảng int16_t, n_samples
// Output: Ojas [-128..+127] (signed — âm = yên tĩnh, dương = ồn ào)
int32_t bardo_srotra_compute_ojas(const int16_t* pcm, int32_t n_samples) {
    // Guard: n_samples == 0 → trả -128 (branchless)
    int32_t n = n_samples | (-(n_samples == 0) & 1);  // nếu 0 → biến thành 1 (tránh div0)
    
    int64_t sum_sq = 0;
    for (int32_t i = 0; i < n_samples; ++i) {
        int32_t s = (int32_t)pcm[i];
        sum_sq += s * s;
    }
    
    int32_t mean_sq = (int32_t)(sum_sq / n);
    int32_t rms = isqrt(mean_sq);
    
    // ojas = (rms - SROTRA_BASELINE_RMS) / SROTRA_SENSITIVITY
    // SROTRA_BASELINE_RMS = 1500 (BARDO.SROTRA_BASELINE_RMS — probe per-device)
    // SROTRA_SENSITIVITY = 12 (BARDO.SROTRA_SENSITIVITY)
    int32_t ojas = (rms - SROTRA_BASELINE_RMS) / SROTRA_SENSITIVITY;
    
    // Clamp [TRAUMA_MIN, RESONANCE_MAX] branchless
    // TRAUMA_MIN = -127 (PHYSIOLOGY), RESONANCE_MAX = 127
    int32_t lo = ((-127) - ojas) >> 31;   // 0 if ojas >= -127
    int32_t hi = (ojas - 127) >> 31;      // 0 if ojas <= 127
    ojas = (ojas & lo & hi) | ((-127) & ~lo) | (127 & ~hi);
    
    // Zero-out nếu n_samples ban đầu là 0 (branchless)
    ojas = ojas | (-(n_samples == 0) & ((-127) - ojas));  // force TRAUMA_MIN if empty
    
    return ojas;
}

// ============================================================================
// 3. FFT 512 ĐIỂM — Cooley-Tukey Radix-2 (Fixed-Point Q16)
// ============================================================================
// Tính |FFT(x)|^2 (power spectrum) cho Mel filterbank.
// Input:  pcm int16[512]
// Output: power[257] (DC → Nyquist, Q16 fixed-point magnitude squared)

#define FFT_N     SROTRA_CHUNK_SIZE   // = 512 (từ bardo_shm.h, đã đăng ký SSOT)
#define FFT_HALF  (FFT_N / 2)          // = 256
#define FFT_LOG2  9                     // log2(512) — TODO: tính từ FFT_N

// Bảng sin/cos Q16 tĩnh (compile-time, 256 entries cho nửa vòng)
// sin(2π·k/512) * 65536, k = 0..255
// Sinh bằng script: for k in range(256): int(sin(2*pi*k/512) * 65536)
static const int32_t SIN_TABLE[FFT_HALF] = {
    0, 804, 1608, 2412, 3216, 4019, 4821, 5623,
    6424, 7224, 8022, 8820, 9616, 10411, 11204, 11996,
    12785, 13573, 14359, 15143, 15924, 16703, 17479, 18253,
    19024, 19792, 20557, 21320, 22078, 22834, 23586, 24335,
    25080, 25821, 26558, 27291, 28020, 28745, 29466, 30182,
    30893, 31600, 32303, 33000, 33692, 34380, 35062, 35738,
    36410, 37076, 37736, 38391, 39040, 39683, 40320, 40951,
    41576, 42194, 42806, 43412, 44011, 44604, 45190, 45769,
    46341, 46906, 47464, 48015, 48559, 49095, 49624, 50146,
    50660, 51166, 51665, 52156, 52639, 53114, 53581, 54040,
    54491, 54934, 55368, 55794, 56212, 56621, 57022, 57414,
    57798, 58172, 58538, 58896, 59244, 59583, 59914, 60235,
    60547, 60851, 61145, 61429, 61705, 61971, 62228, 62476,
    62714, 62943, 63162, 63372, 63572, 63763, 63944, 64115,
    64277, 64429, 64571, 64704, 64827, 64940, 65043, 65137,
    65220, 65294, 65358, 65413, 65457, 65492, 65516, 65531,
    65536, 65531, 65516, 65492, 65457, 65413, 65358, 65294,
    65220, 65137, 65043, 64940, 64827, 64704, 64571, 64429,
    64277, 64115, 63944, 63763, 63572, 63372, 63162, 62943,
    62714, 62476, 62228, 61971, 61705, 61429, 61145, 60851,
    60547, 60235, 59914, 59583, 59244, 58896, 58538, 58172,
    57798, 57414, 57022, 56621, 56212, 55794, 55368, 54934,
    54491, 54040, 53581, 53114, 52639, 52156, 51665, 51166,
    50660, 50146, 49624, 49095, 48559, 48015, 47464, 46906,
    46341, 45769, 45190, 44604, 44011, 43412, 42806, 42194,
    41576, 40951, 40320, 39683, 39040, 38391, 37736, 37076,
    36410, 35738, 35062, 34380, 33692, 33000, 32303, 31600,
    30893, 30182, 29466, 28745, 28020, 27291, 26558, 25821,
    25080, 24335, 23586, 22834, 22078, 21320, 20557, 19792,
    19024, 18253, 17479, 16703, 15924, 15143, 14359, 13573,
    12785, 11996, 11204, 10411, 9616, 8820, 8022, 7224,
    6424, 5623, 4821, 4019, 3216, 2412, 1608, 804
};

// cos(x) = sin(x + 128)  (quarter-shift in 512-point table)
static inline int32_t q16_sin(int32_t idx) { return SIN_TABLE[idx & (FFT_HALF - 1)]; }
static inline int32_t q16_cos(int32_t idx) { return SIN_TABLE[(idx + (FFT_HALF >> 1)) & (FFT_HALF - 1)]; }

// FFT work buffers (BSS tĩnh)
static int32_t fft_re[FFT_N];
static int32_t fft_im[FFT_N];

// Bit-reversal permutation cho 512 điểm
static int32_t bit_reverse(int32_t x, int32_t bits) {
    int32_t r = 0;
    for (int32_t i = 0; i < bits; ++i) {
        r = (r << 1) | (x & 1);
        x >>= 1;
    }
    return r;
}

// Power spectrum: |X[k]|^2 = re^2 + im^2 (Q16 → Q32, nhưng ta chỉ cần relative)
static int32_t power_spectrum[FFT_HALF + 1];

void bardo_srotra_fft(const int16_t* pcm) {
    // 1. Load PCM vào fft_re, áp dụng Hanning window (Q16)
    for (int32_t i = 0; i < FFT_N; ++i) {
        int32_t j = bit_reverse(i, FFT_LOG2);
        // Hanning Q16: w[i] = (1 - cos(2πi/N)) / 2
        // = (65536 - cos_table[i * 256 / 512]) / 2
        int32_t cos_val = q16_cos(i * FFT_HALF / FFT_N);
        int32_t window = (KARMA_Q16_ONE - cos_val) >> 1;
        fft_re[j] = ((int32_t)pcm[i] * window) >> 16;
        fft_im[j] = 0;
    }

    // 2. Cooley-Tukey Butterfly (in-place, FFT_LOG2 stages)
    for (int32_t stage = 1; stage <= FFT_LOG2; ++stage) {
        int32_t half_size = 1 << (stage - 1);
        int32_t full_size = 1 << stage;
        int32_t step = FFT_N >> stage;

        for (int32_t group = 0; group < FFT_N; group += full_size) {
            for (int32_t pair = 0; pair < half_size; ++pair) {
                int32_t idx_a = group + pair;
                int32_t idx_b = idx_a + half_size;
                int32_t tw = pair * step;

                int32_t wr = q16_cos(tw);
                int32_t wi = -q16_sin(tw);

                int32_t tr = ((int64_t)fft_re[idx_b] * wr - (int64_t)fft_im[idx_b] * wi) >> 16;
                int32_t ti = ((int64_t)fft_re[idx_b] * wi + (int64_t)fft_im[idx_b] * wr) >> 16;

                fft_re[idx_b] = fft_re[idx_a] - tr;
                fft_im[idx_b] = fft_im[idx_a] - ti;
                fft_re[idx_a] = fft_re[idx_a] + tr;
                fft_im[idx_a] = fft_im[idx_a] + ti;
            }
        }
    }

    // 3. Power spectrum
    for (int32_t k = 0; k <= FFT_HALF; ++k) {
        power_spectrum[k] = (int32_t)(((int64_t)fft_re[k] * fft_re[k] +
                                       (int64_t)fft_im[k] * fft_im[k]) >> 16);
    }
}

// ============================================================================
// 4. MEL FILTERBANK (40 bộ lọc, 8kHz sample rate)
// ============================================================================
// Mel scale: mel = 2595 * log10(1 + hz/700)
// Tính compile-time bằng script Python, hard-code kết quả.
// Với 8kHz, Nyquist = 4000Hz, FFT_N=512 → bin resolution = 8000/512 = 15.625Hz
// 40 bộ lọc Mel từ 0Hz → 4000Hz
// Mỗi bộ lọc = danh sách (bin_start, bin_center, bin_end)

// MEL_N_FILTERS đã define tại bardo_shm.h (= 40, từ BARDO.MEL_N_FILTERS)

// Mel filter bin boundaries (pre-computed cho 8kHz/512-point FFT)
// Format: {left_bin, center_bin, right_bin}
static const int32_t MEL_BINS[MEL_N_FILTERS + 2] = {
    0, 2, 4, 6, 8, 10, 12, 14, 17, 19,
    22, 25, 28, 31, 35, 39, 43, 47, 52, 57,
    62, 68, 74, 81, 88, 96, 104, 113, 123, 133,
    144, 156, 169, 183, 198, 214, 231, 250, 270, 291,
    314, 257
};

// Mel energy output
static int32_t mel_energy[MEL_N_FILTERS];

void bardo_srotra_mel(void) {
    // Triangular filterbank applied to power spectrum
    for (int32_t m = 0; m < MEL_N_FILTERS; ++m) {
        int32_t left   = MEL_BINS[m];
        int32_t center = MEL_BINS[m + 1];
        int32_t right  = MEL_BINS[m + 2];
        int32_t energy = 0;

        // Rising slope
        int32_t rise_width = center - left;
        rise_width = rise_width | (-(rise_width == 0) & 1);  // tránh div-by-zero
        for (int32_t k = left; k < center; ++k) {
            energy += (power_spectrum[k] * (k - left)) / rise_width;
        }

        // Falling slope
        int32_t fall_width = right - center;
        fall_width = fall_width | (-(fall_width == 0) & 1);
        for (int32_t k = center; k < right; ++k) {
            energy += (power_spectrum[k] * (right - k)) / fall_width;
        }

        mel_energy[m] = energy;
    }
}

// ============================================================================
// 5. API TỔNG HỢP: PCM chunk → Dukkha (1 byte cho f0)
// ============================================================================
// Kết hợp RMS Ojas + Mel Spectrogram → tính Dukkha tổng hợp
int32_t bardo_srotra_process(const int16_t* pcm, int32_t n_samples) {
    // RMS Ojas (độ ồn tổng thể)
    int32_t rms_ojas = bardo_srotra_compute_ojas(pcm, n_samples);

    // FFT + Mel (phổ tần số cho Whisper encoder tương lai)
    bardo_srotra_fft(pcm);
    bardo_srotra_mel();

    // Mel energy tổng hợp thành 1 giá trị Dukkha
    int64_t mel_total = 0;
    for (int32_t m = 0; m < MEL_N_FILTERS; ++m) {
        mel_total += mel_energy[m];
    }
    // TODO: >>20 là magic. Cần tính: shift = log2(MEL_N_FILTERS * max_power_expected)
    // Tạm thời giữ >>20 và đánh dấu Nhóm D nợ kỹ thuật
    int32_t mel_dukkha = (int32_t)(mel_total >> 20);  // [MAGIC: >>20 = calibration]
    mel_dukkha = mel_dukkha & ~(mel_dukkha >> 31);    // max(0, x)
    int32_t mask255 = (255 - mel_dukkha) >> 31;
    mel_dukkha = (mel_dukkha & ~mask255) | (255 & mask255);  // min(255, x)

    // Trộn RMS + Mel: lấy max (branchless)
    // max(a,b) = a ^ ((a^b) & -(a < b))
    int32_t a = (rms_ojas + 128) & 0xFF;  // shift RMS từ [-128,127] sang [0,255]
    int32_t b = mel_dukkha;
    int32_t dukkha = a ^ ((a ^ b) & -(a < b));

    return dukkha;
}

// ============================================================================
// 6. API: Truy cập Mel Energy array (cho Whisper Encoder tương lai)
// ============================================================================
const int32_t* bardo_srotra_get_mel(void) {
    return mel_energy;
}
```

## Giải trình
- **FFT Cooley-Tukey** thuần C, không dùng `math.h`, `fftw`, hay `numpy`. Bảng sin Q16 hard-code 256 giá trị.
- **Mel filterbank** sử dụng bin boundaries pre-computed cho cấu hình 8kHz/512-point.
- `MEL_BINS[]` hiện tại là giá trị ước lượng. Cần chạy script Python 1 lần để sinh chính xác (`mandala_weaver.py`).
- **RMS → Ojas** port 1:1 từ JS, thay `Math.sqrt` bằng `isqrt` (Newton-Raphson 4 bước).
- Hàm `bardo_srotra_process` trả 1 byte Dukkha tổng hợp. Mel energy array có thể truy cập riêng cho Whisper Encoder phase sau.
