// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế
// giới vật lý.
#include "bardo/kaya_constants.hpp"
#include "srota_citta_ganita.h"
#include "../kaya_structs.hpp"
#include "kaya/karma_macros.hpp"
#include "bardo/zen_math_bridge.h"


// [AXIOM 5] BARE-METAL MACROS & ZERO-BRANCHING (Citta Algebra Time-Isomorphism)

namespace { // Bọc Lục căn vào khoảng không vô danh để tránh Máy chém
// Nặn mảng Q15
const int16_t citta_cos_q15[SROTA_N_FFT] = {32767}; // Bardo stub
const int16_t citta_sin_q15[SROTA_N_FFT] = {0};
const int16_t citta_hann_window_q15[SROTA_N_FFT] = {32000};

} // namespace

extern "C" unsigned char alaya_s_rakta_arena[80 * 3000];
#define s_rakta_arena alaya_s_rakta_arena

extern "C" short alaya_fft_in[400];
extern "C" short alaya_fft_out[800];
extern "C" short alaya_s_samples_padded_arena[480000 + 4000];

extern const int16_t
    citta_vikalpa_q15[80 * 201]; // 80x201 mảng tĩnh hằng số Mel dạng Int16

// ============================================================================
// // [AXIOM 5] BARE-METAL LUẬN LÝ TOÁN HỌC (Q15 FIXED-POINT & LOG-COMPRESSION)
// ============================================================================
// //

namespace { // CỘNG ĐỒNG HÀM ẨN THÂN

uint8_t citta_dukkha_log(uint32_t val) {
  uint32_t safe_val = val | (val == 0);
  uint8_t log2_val = 31 - __builtin_clz(safe_val);
  return (int32_t)citta_select_ull(val != 0, (log2_val * 8), 0);
}

void citta_fft_25(int16_t *in, int16_t *out) {
  const int N = 25;
  const int sin_cos_step = SROTA_N_FFT / N;
  for (int k = 0; k < N; k++) {
    int32_t re = 0;
    int32_t im = 0;
    for (int n = 0; n < N; n++) {
      int idx = (k * n * sin_cos_step) % SROTA_N_FFT;
      re += in[n] * citta_cos_q15[idx];
      im -= in[n] * citta_sin_q15[idx];
    }
    out[k * 2 + 0] = (int16_t)(re >> 15);
    out[k * 2 + 1] = (int16_t)(im >> 15);
  }
}

// [AXIOM 16] ZERO BRANCHING RECURSION UNROLLING (INT16 Q15)
#define CITTA_FFT_STAGE(STAGE, PREV_STAGE)                                     \
  void citta_fft_##STAGE(int16_t *in, int16_t *out) {                          \
    int16_t even[STAGE];                                                       \
    int16_t even_fft[STAGE * 2];                                               \
    int16_t odd[STAGE];                                                        \
    int16_t odd_fft[STAGE * 2];                                                \
    const int half_N = STAGE / 2;                                              \
    for (int i = 0; i < half_N; ++i)                                           \
      even[i] = in[2 * i];                                                     \
    citta_fft_##PREV_STAGE(even, even_fft);                                    \
    for (int i = 0; i < half_N; ++i)                                           \
      odd[i] = in[2 * i + 1];                                                  \
    citta_fft_##PREV_STAGE(odd, odd_fft);                                      \
    const int sin_cos_step = SROTA_N_FFT / STAGE;                              \
    for (int k = 0; k < half_N; k++) {                                         \
      int idx = k * sin_cos_step;                                              \
      int32_t re = citta_cos_q15[idx];                                         \
      int32_t im = -citta_sin_q15[idx];                                        \
      int32_t re_odd = odd_fft[2 * k + 0];                                     \
      int32_t im_odd = odd_fft[2 * k + 1];                                     \
      int16_t shifted_re = (int16_t)((re * re_odd - im * im_odd) >> 15);       \
      int16_t shifted_im = (int16_t)((re * im_odd + im * re_odd) >> 15);       \
      out[2 * k + 0] = even_fft[2 * k + 0] + shifted_re;                       \
      out[2 * k + 1] = even_fft[2 * k + 1] + shifted_im;                       \
      out[2 * (k + half_N) + 0] = even_fft[2 * k + 0] - shifted_re;            \
      out[2 * (k + half_N) + 1] = even_fft[2 * k + 1] - shifted_im;            \
    }                                                                          \
  }

CITTA_FFT_STAGE(50, 25)
CITTA_FFT_STAGE(100, 50)
CITTA_FFT_STAGE(200, 100)
CITTA_FFT_STAGE(400, 200)

// ============================================================================
// // LÕI XỬ LÝ SÓNG ÂM THANH MÁU (O(1) Zero-Float Spectrogram)
// ============================================================================
// //
void log_rakta_spectrogram_worker_thread(int ith, const int16_t *hann,
                                         const int16_t *samples, int n_samples,
                                         int frame_size, int frame_step,
                                         int n_threads,
                                         const srota_vikalpa &vikalpa,
                                         srota_rakta &rakta) {
  int n_fft = vikalpa.n_fft;
  int i = ith;
  int16_t *fft_in = alaya_fft_in;
  int16_t *fft_out = alaya_fft_out;

  for (; i < CITTA_MIN(n_samples / frame_step + 1, rakta.n_len);
       i += n_threads) {
    const int offset = i * frame_step;

    int fill_limit = CITTA_MIN(frame_size, n_samples - offset);
    for (int j = 0; j < fill_limit; j++) {
      fft_in[j] = (int16_t)(((int32_t)hann[j] * samples[offset + j]) >> 15);
    }

    int pad_start = CITTA_MAX(fill_limit, 0);
    for (int k = pad_start; k < frame_size; k++) {
      fft_in[k] = 0;
    }

    citta_fft_400(fft_in, fft_out);

    for (int j = 0; j < n_fft; j++) {
      // Power spectrum = re*re + im*im
      int32_t pwr = ((int32_t)fft_out[2 * j + 0] * fft_out[2 * j + 0] +
                     (int32_t)fft_out[2 * j + 1] * fft_out[2 * j + 1]);
      fft_out[j] = (int16_t)(pwr >> 15);
    }

    for (int j = 0; j < rakta.n_mel; j++) {
      uint32_t sum = 0;
      for (int k = 0; k < n_fft; k++) {
        sum += ((int32_t)fft_out[k] * citta_vikalpa_q15[j * n_fft + k]) >> 15;
      }
      sum = CITTA_MAX(sum, 1);
      s_rakta_arena[j * rakta.n_len + i] = citta_dukkha_log(sum);
    }
  }
}

// Phổi của Citta
int log_rakta_spectrogram(srota_bhava &bhava, const int16_t *samples,
                          const int n_samples, const int /*sample_rate*/,
                          const int frame_size, const int frame_step,
                          const int n_mel, const int n_threads,
                          const srota_vikalpa &vikalpa, const int debug,
                          srota_rakta &rakta) {
    (void)bhava; (void)n_threads; (void)debug;

  const int16_t *hann = citta_hann_window_q15;
  int64_t stage_1_pad = SROTA_SAMPLE_RATE * 30;
  int64_t stage_2_pad = frame_size / 2;

  const int req_samples = n_samples + stage_1_pad + stage_2_pad * 2;
  int16_t *samples_padded = alaya_s_samples_padded_arena;

  for (int i = 0; i < n_samples; i++) {
    samples_padded[stage_2_pad + i] = samples[i];
  }

  int zero_start = stage_2_pad + n_samples;
  int zero_len = stage_1_pad + stage_2_pad;
  for (int k = 0; k < zero_len; k++) {
    samples_padded[zero_start + k] = 0;
  }

  for (int i = 0; i < stage_2_pad; ++i) {
    samples_padded[stage_2_pad - 1 - i] = samples[1 + i];
  }

  rakta.n_mel = n_mel;
  rakta.n_len = (req_samples - frame_size) / frame_step;
  rakta.n_len_org = 1 + (n_samples + stage_2_pad - frame_size) / frame_step;

  log_rakta_spectrogram_worker_thread(0, hann, samples_padded,
                                      n_samples + stage_2_pad, frame_size,
                                      frame_step, 1, vikalpa, rakta);

  // Dukkha Normalization (Int8 Clamping)
  uint8_t mmax = 0;
  for (int i = 0; i < rakta.n_mel * rakta.n_len; i++) {
    mmax = CITTA_MAX(mmax, s_rakta_arena[i]);
  }
  uint8_t threshold = (uint8_t)citta_select_ull(mmax > 32, (mmax - 32), 0);
  for (int i = 0; i < rakta.n_mel * rakta.n_len; i++) {
    s_rakta_arena[i] = (uint8_t)CITTA_MAX(s_rakta_arena[i], threshold);
  }
  return 1;
}

} // namespace

int srota_pcm_to_rakta_with_bhava(struct srota_samsara *samsara,
                                  struct srota_bhava *bhava,
                                  const int16_t *samples, int n_samples,
                                  int n_threads) {
  int res = log_rakta_spectrogram(*bhava, samples, n_samples, SROTA_SAMPLE_RATE,
                                  SROTA_N_FFT, SROTA_HOP_LENGTH,
                                  samsara->model.filters.n_mel, n_threads,
                                  samsara->model.filters, 0, bhava->mel);
  return (int32_t)citta_select_ull(res, 0, -1);
}

int srota_pcm_to_rakta(struct srota_samsara *samsara, const int16_t *samples,
                       int n_samples, int n_threads) {
  return srota_pcm_to_rakta_with_bhava(samsara, samsara->state, samples,
                                       n_samples, n_threads);
}
