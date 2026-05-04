// @dukkha: Nhĩ Căn lắng nghe
// bardo_srotra.c — Nhĩ Căn C: PCM → RMS Ojas + Mel Spectrogram
// INV: A45, A33 (Zero Branching), A43 (Topo-Entropy), INV-EARTH-028 (No Hardcode)
// Port từ maya_yantra.js:58-69 + Mel sketch từ sandbox_indriya.md

#include "bardo_shm.h"

// ============================================================================
// 1. INTEGER SQUARE ROOT (Branchless Newton-Raphson trên int32)
// ============================================================================
static int32_t isqrt(int32_t x) {
    x = x & ~(x >> 31);  // max(x, 0)
    int32_t guess = 256;  // initial guess cho range [0, 65535]
    guess = (guess + x / (guess | 1)) >> 1;
    guess = (guess + x / (guess | 1)) >> 1;
    guess = (guess + x / (guess | 1)) >> 1;
    guess = (guess + x / (guess | 1)) >> 1;
    return guess;
}

// ============================================================================
// 2. SROTRA RMS → OJAS
// ============================================================================
int32_t bardo_srotra_compute_ojas(const int16_t* pcm, int32_t n_samples) {
    int32_t n = n_samples | (-(n_samples == 0) & 1);

    int64_t sum_sq = 0;
    for (int32_t i = 0; i < n_samples; ++i) {
        int32_t s = (int32_t)pcm[i];
        sum_sq += s * s;
    }

    int32_t mean_sq = (int32_t)(sum_sq / n);
    int32_t rms = isqrt(mean_sq);

    // ojas = (rms - SROTRA_BASELINE_RMS) / SROTRA_SENSITIVITY
    int32_t ojas = (rms - SROTRA_BASELINE_RMS) / SROTRA_SENSITIVITY;

    // Clamp [TRAUMA_MIN, RESONANCE_MAX] branchless
    int32_t lo = ((-127) - ojas) >> 31;
    int32_t hi = (ojas - 127) >> 31;
    ojas = (ojas & lo & hi) | ((-127) & ~lo) | (127 & ~hi);

    ojas = ojas | (-(n_samples == 0) & ((-127) - ojas));

    return ojas;
}

// ============================================================================
// 3. FFT 512 ĐIỂM — Cooley-Tukey Radix-2 (Fixed-Point Q16)
// ============================================================================
#define FFT_N     SROTRA_CHUNK_SIZE
#define FFT_HALF  (FFT_N / 2)
#define FFT_LOG2  9  // log2(512) — TODO: tính từ FFT_N

// sin(2π·k/512) * 65536, k = 0..255
// Gốc A: sin(2π·k/512) × 2^16. Verify: SIN_TABLE[128] = 65536 = sin(π/2) × Q16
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

static inline int32_t q16_sin(int32_t idx) { return SIN_TABLE[idx & (FFT_HALF - 1)]; }
static inline int32_t q16_cos(int32_t idx) { return SIN_TABLE[(idx + (FFT_HALF >> 1)) & (FFT_HALF - 1)]; }

static int32_t fft_re[FFT_N];
static int32_t fft_im[FFT_N];

static int32_t bit_reverse(int32_t x, int32_t bits) {
    int32_t r = 0;
    for (int32_t i = 0; i < bits; ++i) {
        r = (r << 1) | (x & 1);
        x >>= 1;
    }
    return r;
}

static int32_t power_spectrum[FFT_HALF + 1];

void bardo_srotra_fft(const int16_t* pcm) {
    // 1. Load + Hanning window (Q16)
    for (int32_t i = 0; i < FFT_N; ++i) {
        int32_t j = bit_reverse(i, FFT_LOG2);
        int32_t cos_val = q16_cos(i * FFT_HALF / FFT_N);
        int32_t window = (KARMA_Q16_ONE - cos_val) >> 1;
        fft_re[j] = ((int32_t)pcm[i] * window) >> 16;
        fft_im[j] = 0;
    }

    // 2. Cooley-Tukey Butterfly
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
// MEL_N_FILTERS đã define tại bardo_shm.h (= 40)

// Gốc A: mel_to_bin(hz, 16kHz, 512-pt FFT)
// mel(f) = 2595 × log10(1 + f/700), bin(f) = floor(f × FFT_N / SAMPLE_RATE)
// Config: SROTA_SAMPLE_RATE=16000, FFT_N=512, MEL_N_FILTERS=40
static const int32_t MEL_BINS[MEL_N_FILTERS + 2] = {
      0,   1,   2,   4,   6,   8,   9,  12,  14,  16,
     19,  21,  24,  27,  30,  33,  37,  41,  45,  49,
     54,  59,  64,  69,  75,  81,  88,  95, 102, 110,
    119, 128, 137, 147, 158, 170, 182, 195, 209, 223,
    239, 256,
};

static int32_t mel_energy[MEL_N_FILTERS];

void bardo_srotra_mel(void) {
    for (int32_t m = 0; m < MEL_N_FILTERS; ++m) {
        int32_t left   = MEL_BINS[m];
        int32_t center = MEL_BINS[m + 1];
        int32_t right  = MEL_BINS[m + 2];
        int32_t energy = 0;

        int32_t rise_width = center - left;
        rise_width = rise_width | (-(rise_width == 0) & 1);
        for (int32_t k = left; k < center; ++k) {
            energy += (power_spectrum[k] * (k - left)) / rise_width;
        }

        int32_t fall_width = right - center;
        fall_width = fall_width | (-(fall_width == 0) & 1);
        for (int32_t k = center; k < right; ++k) {
            energy += (power_spectrum[k] * (right - k)) / fall_width;
        }

        mel_energy[m] = energy;
    }
}

// ============================================================================
// 5. API: PCM chunk → Dukkha (1 byte cho f0)
// ============================================================================
int32_t bardo_srotra_process(const int16_t* pcm, int32_t n_samples) {
    int32_t rms_ojas = bardo_srotra_compute_ojas(pcm, n_samples);

    bardo_srotra_fft(pcm);
    bardo_srotra_mel();

    int64_t mel_total = 0;
    for (int32_t m = 0; m < MEL_N_FILTERS; ++m) {
        mel_total += mel_energy[m];
    }
    // Gốc C (probe): >>20 calibration shift cho 16-bit PCM → [0,255]
    // SROTRA_MEL_SHIFT = 20 (SSOT: samsara_matrix.json:BARDO)
    int32_t mel_dukkha = (int32_t)(mel_total >> SROTRA_MEL_SHIFT);
    mel_dukkha = mel_dukkha & ~(mel_dukkha >> 31);
    int32_t mask255 = (255 - mel_dukkha) >> 31;
    mel_dukkha = (mel_dukkha & ~mask255) | (255 & mask255);

    // max(RMS, Mel) branchless
    int32_t a = (rms_ojas + 128) & 0xFF;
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
