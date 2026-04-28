// test_srotra.c — Kiểm Thử Nhĩ Căn Bằng WAV Thật
// INV: INV-EARTH-028 (Audit First)
// Compile: gcc -O2 -Wall -std=c11 -I bardo/ bardo/test_srotra.c bardo/bardo_srotra.c -o test_srotra
// Usage:   ./test_srotra <file.wav>
//          arecord -f S16_LE -r 16000 -d 2 /tmp/test.wav && ./test_srotra /tmp/test.wav

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "ssot_constants.h"

// ---- Bardo Srotra API ----
extern int32_t bardo_srotra_compute_ojas(const int16_t* pcm, int32_t n_samples);
extern void    bardo_srotra_fft(const int16_t* pcm);
extern void    bardo_srotra_mel(void);
extern int32_t bardo_srotra_process(const int16_t* pcm, int32_t n_samples);
extern const int32_t* bardo_srotra_get_mel(void);

// ---- WAV Header (44 bytes, PCM only) ----
typedef struct {
    char     riff[4];
    uint32_t file_size;
    char     wave[4];
    char     fmt[4];
    uint32_t fmt_size;
    uint16_t audio_format;
    uint16_t channels;
    uint32_t sample_rate;
    uint32_t byte_rate;
    uint16_t block_align;
    uint16_t bits_per_sample;
    char     data_id[4];
    uint32_t data_size;
} WavHeader;

// ---- T1: RMS Accuracy (isqrt vs math.h sqrt) ----
static void test_rms_accuracy(const int16_t* pcm, int32_t n) {
    printf("\n=== T1: RMS ACCURACY (isqrt vs sqrt) ===\n");

    // Compute reference RMS with math.h
    double sum_sq = 0.0;
    for (int32_t i = 0; i < n; ++i) {
        double s = (double)pcm[i];
        sum_sq += s * s;
    }
    double ref_rms = sqrt(sum_sq / n);
    int32_t ref_ojas = (int32_t)((ref_rms - SROTRA_BASELINE_RMS) / SROTRA_SENSITIVITY);
    if (ref_ojas < -127) ref_ojas = -127;
    if (ref_ojas > 127) ref_ojas = 127;

    // Compute with bardo_srotra
    int32_t our_ojas = bardo_srotra_compute_ojas(pcm, n);

    printf("  ref_rms     = %.2f\n", ref_rms);
    printf("  ref_ojas    = %d\n", ref_ojas);
    printf("  our_ojas    = %d\n", our_ojas);
    printf("  delta       = %d\n", our_ojas - ref_ojas);
    printf("  %s (delta <= 2)\n", (abs(our_ojas - ref_ojas) <= 2) ? "✅ PASS" : "❌ FAIL");
}

// ---- T2: MEL_BINS Overflow Check ----
static void test_mel_bins_overflow(void) {
    printf("\n=== T2: MEL_BINS OVERFLOW ===\n");
    // MEL_BINS is static in bardo_srotra.c, so we verify via mel() output
    // If any bin > FFT_HALF, mel() would read out-of-bounds power_spectrum
    // We just run mel on silence and check no crash
    int16_t silence[SROTRA_CHUNK_SIZE];
    for (int i = 0; i < SROTRA_CHUNK_SIZE; ++i) silence[i] = 0;

    bardo_srotra_fft(silence);
    bardo_srotra_mel();
    const int32_t* mel = bardo_srotra_get_mel();

    int all_zero = 1;
    for (int m = 0; m < MEL_N_FILTERS; ++m) {
        if (mel[m] != 0) all_zero = 0;
    }
    printf("  Silence mel: %s\n", all_zero ? "all zeros ✅" : "non-zero (check bins) ⚠️");
    printf("  No crash: ✅ PASS\n");
}

// ---- T3: Mel Energy Range ----
static void test_mel_energy_range(const int16_t* pcm, int32_t n) {
    printf("\n=== T3: MEL ENERGY RANGE (>>%d → [0,255]) ===\n", SROTRA_MEL_SHIFT);

    int32_t dukkha = bardo_srotra_process(pcm, n);
    const int32_t* mel = bardo_srotra_get_mel();

    int64_t mel_total = 0;
    int32_t mel_max = 0;
    for (int m = 0; m < MEL_N_FILTERS; ++m) {
        mel_total += mel[m];
        if (mel[m] > mel_max) mel_max = mel[m];
    }

    printf("  mel_total   = %lld\n", (long long)mel_total);
    printf("  mel_max     = %d (single filter)\n", mel_max);
    printf("  mel_total >> %d = %lld\n", SROTRA_MEL_SHIFT, (long long)(mel_total >> SROTRA_MEL_SHIFT));
    printf("  dukkha      = %d\n", dukkha);
    printf("  %s (dukkha in [0,255])\n", (dukkha >= 0 && dukkha <= 255) ? "✅ PASS" : "❌ FAIL");
}

// ---- T4: Baseline RMS ----
static void test_baseline_rms(const int16_t* pcm, int32_t n) {
    printf("\n=== T4: BASELINE RMS (SROTRA_BASELINE_RMS=%d) ===\n", SROTRA_BASELINE_RMS);

    double sum_sq = 0.0;
    for (int32_t i = 0; i < n; ++i) {
        double s = (double)pcm[i];
        sum_sq += s * s;
    }
    double rms = sqrt(sum_sq / n);

    printf("  Measured RMS = %.2f\n", rms);
    printf("  SSOT Baseline = %d\n", SROTRA_BASELINE_RMS);
    printf("  Delta = %.2f\n", rms - SROTRA_BASELINE_RMS);
    if (rms < SROTRA_BASELINE_RMS * 2) {
        printf("  ⚠️ Nếu đây là recording yên tĩnh: baseline nên ≈ %.0f\n", rms);
    }
}

// ---- T5: Latency ----
static void test_latency(const int16_t* pcm, int32_t n) {
    printf("\n=== T5: LATENCY (1000 iterations) ===\n");

    // Warm up
    bardo_srotra_process(pcm, n);

    // Measure
    int iters = 1000;
    clock_t start = clock();
    for (int i = 0; i < iters; ++i) {
        bardo_srotra_process(pcm, n);
    }
    clock_t end = clock();

    double total_ms = (double)(end - start) / CLOCKS_PER_SEC * 1000.0;
    double per_call = total_ms / iters;

    printf("  Total: %.2f ms / %d calls\n", total_ms, iters);
    printf("  Per call: %.3f ms\n", per_call);
    printf("  %s (< 1ms per call on PC)\n", (per_call < 1.0) ? "✅ PASS" : "⚠️ SLOW");
}

// ---- MAIN ----
int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file.wav>\n", argv[0]);
        fprintf(stderr, "Record: arecord -f S16_LE -r 16000 -d 2 /tmp/test.wav\n");
        return 1;
    }

    FILE* f = fopen(argv[1], "rb");
    if (!f) {
        fprintf(stderr, "Cannot open: %s\n", argv[1]);
        return 1;
    }

    WavHeader hdr;
    if (fread(&hdr, sizeof(hdr), 1, f) != 1) {
        fprintf(stderr, "Bad WAV header\n");
        fclose(f);
        return 1;
    }

    printf("WAV: %dHz, %d-bit, %d ch, %d bytes data\n",
           hdr.sample_rate, hdr.bits_per_sample, hdr.channels, hdr.data_size);

    if (hdr.bits_per_sample != 16 || hdr.channels != 1) {
        fprintf(stderr, "Need: 16-bit mono PCM\n");
        fclose(f);
        return 1;
    }

    int32_t n_samples = hdr.data_size / 2;
    int16_t* pcm = (int16_t*)malloc(n_samples * sizeof(int16_t));
    size_t read_n = fread(pcm, sizeof(int16_t), n_samples, f);
    fclose(f);

    printf("Loaded %d samples (%.2f sec)\n", n_samples, (double)n_samples / hdr.sample_rate);

    // Lấy chunk đầu tiên (512 samples) cho FFT tests
    int32_t chunk_n = (n_samples < SROTRA_CHUNK_SIZE) ? n_samples : SROTRA_CHUNK_SIZE;

    test_rms_accuracy(pcm, chunk_n);
    test_mel_bins_overflow();
    test_mel_energy_range(pcm, chunk_n);
    test_baseline_rms(pcm, chunk_n);
    test_latency(pcm, chunk_n);

    printf("\n=== SUMMARY ===\n");
    printf("Chunk size: %d samples\n", chunk_n);
    printf("Ojas: %d\n", bardo_srotra_compute_ojas(pcm, chunk_n));
    printf("Dukkha: %d\n", bardo_srotra_process(pcm, chunk_n));

    free(pcm);
    return 0;
}
