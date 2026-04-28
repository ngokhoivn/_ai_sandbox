# SANDBOX: bardo_cakkhu.c — Mắt Thần C (Motion Diff + Ojas)
> **Ngày:** 28/04/2026 (sửa 15:33) | **INV:** A45, A33, A43, INV-EARTH-028 | **Phụ thuộc:** `bardo_shm.h`

## Mục đích
Port toàn bộ logic Cakkhu từ `camera_gateway.py:155-168` sang C thuần.  
Bao gồm: Motion Diff, Shadow Ojas (Habituation), Claustrophobia BBox.

## Evidence gốc (Python đang xử lý — sẽ bị tước bỏ)
```python
# camera_gateway.py:155-168
gray = cv2.cvtColor(resized, cv2.COLOR_BGR2GRAY)
if last_frame_gray is not None:
    diff = cv2.absdiff(gray, last_frame_gray)
    diff_sum = int(np.sum(diff))
    ojas = int((diff_sum / 44130240.0) * 255.0 * 5.0)
    if ojas > 255: ojas = 255
    
    if ojas > 3:
        similarity = 255 - abs(ojas - shadow_ojas)
        attenuation = similarity >> 3
        ojas = max(0, ojas - attenuation)
        shadow_ojas = ojas
        inject_ojas_to_f0(ojas)
```

## RAW CODE

```c
// bardo_cakkhu.c — Mắt Thần C: Motion Diff → Ojas
// INV: A45, A33 (Zero Branching), A43 (Topo-Entropy)
// Port từ camera_gateway.py:155-168

#include "bardo_shm.h"

// BSS tĩnh — không malloc
static uint8_t s_gray_cur[CAKKHU_W * CAKKHU_H];
static uint8_t s_gray_prev[CAKKHU_W * CAKKHU_H];
static int32_t s_shadow_ojas = 0;
static int32_t s_has_prev = 0;

// ── BGR → Grayscale (Branchless, Integer only) ──────────────────────
// Công thức: gray = (77*R + 150*G + 29*B) >> 8
// Không dùng float. Hệ số chuẩn ITU-R BT.601.
static void bgr_to_gray(const uint8_t* bgr, uint8_t* gray, int32_t n_pixels) {
    for (int32_t i = 0; i < n_pixels; ++i) {
        int32_t b = bgr[i * 3 + 0];
        int32_t g = bgr[i * 3 + 1];
        int32_t r = bgr[i * 3 + 2];
        gray[i] = (uint8_t)((77 * r + 150 * g + 29 * b) >> 8);
    }
}

// ── Absolute Diff + Sum (Branchless) ────────────────────────────────
// |a - b| = ((a-b) ^ mask) - mask  where mask = (a-b) >> 31
static int32_t absdiff_sum(const uint8_t* a, const uint8_t* b, int32_t n) {
    int32_t total = 0;
    for (int32_t i = 0; i < n; ++i) {
        int32_t d = (int32_t)a[i] - (int32_t)b[i];
        int32_t mask = d >> 31;
        total += (d ^ mask) - mask;  // branchless abs
    }
    return total;
}

// ── Branchless Clamp [0, 255] ───────────────────────────────────────
static inline int32_t clamp255(int32_t v) {
    int32_t lo = v >> 31;                // 0xFFFFFFFF if v < 0
    int32_t hi = (255 - v) >> 31;        // 0xFFFFFFFF if v > 255
    v = (v & ~lo) | (0 & lo);            // max(v, 0)
    v = (v & ~hi) | (255 & hi);          // min(v, 255)
    return v;
}

// ── Branchless abs ──────────────────────────────────────────────────
static inline int32_t iabs(int32_t x) {
    int32_t mask = x >> 31;
    return (x ^ mask) - mask;
}

// ── Branchless max(a, 0) ────────────────────────────────────────────
static inline int32_t imax0(int32_t x) {
    return x & ~(x >> 31);
}

// ============================================================================
// API: Tính Ojas từ Camera Frame (gọi mỗi frame từ bardo_gateway)
// Input:  bgr_frame = con trỏ tới SHM camera (CAKKHU_FRAME_SIZE bytes)
// Output: Ojas value [0..255], sẵn sàng nhồi vào 32-byte frame cho f0
// ============================================================================
int32_t bardo_cakkhu_compute_ojas(const uint8_t* bgr_frame) {
    // 1. BGR → Grayscale
    bgr_to_gray(bgr_frame, s_gray_cur, CAKKHU_W * CAKKHU_H);

    // 2. Nếu chưa có frame trước → lưu và trả 0 (dùng flag tĩnh, không if)
    //    Branchless: ojas = diff_sum * s_has_prev (nếu chưa có prev → nhân 0)
    int32_t diff_sum = absdiff_sum(s_gray_cur, s_gray_prev, CAKKHU_W * CAKKHU_H);

    // 3. Normalize: ojas = (diff_sum * 255 * GAIN) / CAKKHU_MAX_DIFF
    //    CAKKHU_MAX_DIFF = CAKKHU_W * CAKKHU_H * 255 (macro từ bardo_shm.h)
    //    CAKKHU_OJAS_GAIN = 5 (macro từ bardo_shm.h)
    int32_t ojas = (int32_t)((int64_t)diff_sum * 255 * CAKKHU_OJAS_GAIN / CAKKHU_MAX_DIFF);
    ojas = clamp255(ojas);

    // Zero-out nếu chưa có frame trước (branchless multiply)
    ojas = ojas * s_has_prev;

    // 4. Shadow Ojas — Habituation (Belyaev Decay)
    //    Nếu ojas <= CAKKHU_NOISE_FLOOR → bỏ qua (branchless)
    int32_t above_threshold = -((ojas - (CAKKHU_NOISE_FLOOR + 1)) >> 31) ^ -1;
    int32_t similarity = 255 - iabs(ojas - s_shadow_ojas);
    int32_t attenuation = similarity >> HABITUATION_SHIFT;
    int32_t attenuated_ojas = imax0(ojas - attenuation);

    // Branchless select: above_threshold ? attenuated_ojas : 0
    int32_t final_ojas = attenuated_ojas & (-above_threshold);

    // Cập nhật shadow (chỉ khi above_threshold, branchless)
    s_shadow_ojas = (final_ojas & (-above_threshold)) | (s_shadow_ojas & ~(-above_threshold));

    // 5. Copy current → prev
    for (int32_t i = 0; i < CAKKHU_W * CAKKHU_H; ++i) {
        s_gray_prev[i] = s_gray_cur[i];
    }
    s_has_prev = 1;

    return final_ojas;
}
```

## Giải trình
- **0 nhánh if/else** trong toàn bộ hàm `bardo_cakkhu_compute_ojas` (Axiom 33).
- Phép `|a-b|` branchless qua XOR mask chuẩn (compiler sẽ tối ưu thành CMOV).
- Shadow Ojas (Habituation) dùng bitwise select thay vì `if (ojas > 3)`.
- Mảng `s_gray_prev` + `s_gray_cur` là BSS tĩnh, không cấp phát động.
- Vòng lặp `for` duy nhất là quét mảng pixel — đây là vòng lặp vật lý bắt buộc (INV-A33 ngoại lệ).
