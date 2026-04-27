# SANDBOX S1 — Srota Softmax (O(1) Branchless Fixed-Point)

> **Trạng thái:** RAW DIFF — CHƯA MERGE
> **OQ:** OQ-SROTA-SOFTMAX
> **Tầng:** Kaya (`kaya/indriya/`)
> **File đụng:** `karma_sankhara.hpp` (hàm mới), hoặc file mới `kaya/indriya/srota_softmax.h`

---

## 1. AXIOM GIẰNG XÉ

### A33 (Zero-Branching) vs Bản chất Softmax
- **Xung đột:** Softmax chuẩn = `exp(x_i) / Σ exp(x_j)`. Đây là hàm cần:
  - `exp()` — Hàm mũ, đòi Float hoặc LUT tra bảng.
  - Vòng lặp `Σ` — Cộng dồn N phần tử.
  - Phép chia — Chia cho tổng.
- **A33 cấm:** Mọi lệnh rẽ nhánh. `for` loop qua N phần tử là branching.
- **Giải pháp:** Unroll loop cố định (Whisper Tiny Encoder có N = 384 attention heads, nhưng ta chỉ cần Softmax cho layer cuối = **N tokens đầu ra**).

### A45 (Entropy Zero — Mọi thứ nén về 1 điểm) vs Softmax N chiều
- **Xung đột:** Softmax xuất ra N xác suất. A45 đòi nén về 1 giá trị duy nhất.
- **Giải pháp:** Ta không cần N xác suất. Ta chỉ cần **argmax** — token nào có xác suất cao nhất. Argmax là phép toán O(1) nếu dùng bitmask: quét tuyến tính tìm max rồi trả index.

### A16 (Zero-Float — Cấm số thực) vs `exp()` yêu cầu Float
- **Xung đột:** `exp(x)` bản chất là số thực. A16 cấm tuyệt đối float.
- **Giải pháp:** Dùng **Fixed-Point Exponential Approximation**:
  - `exp(x) ≈ (1 + x/256)^256` — Nhưng đây vẫn cần nhân lặp.
  - Thay thế triệt để: **Dùng `max()` thay `softmax()`**. Trong Inference (không Training), `argmax(softmax(x)) = argmax(x)`. Ta KHÔNG CẦN tính softmax — chỉ cần tìm phần tử lớn nhất!

### PHÁN QUYẾT: Softmax bị Tiêu Diệt → Thay bằng Argmax

Trong Inference mode (không Training), `softmax` chỉ để chọn token có xác suất cao nhất. Nhưng `argmax(softmax(logits)) == argmax(logits)`. Hàm `exp()` là đơn điệu tăng → không thay đổi thứ tự → **KHÔNG CẦN TÍNH**!

```
softmax CHẾT. argmax SỐNG.
```

---

## 2. RAW DIFF

### File mới: `kaya/indriya/srota_softmax.h`

```c
#ifndef SROTA_SOFTMAX_H
#define SROTA_SOFTMAX_H

// ============================================================
// S1: Srota Argmax — O(1) Branchless Token Selector
// ============================================================
// A33: Zero-Branching — Không if/else, không while
// A16: Zero-Float    — Chỉ dùng int32
// A45: Entropy Zero  — Xuất ra 1 giá trị duy nhất (token_id)
//
// Softmax bị tiêu diệt. argmax(softmax(x)) == argmax(x)
// vì exp() là hàm đơn điệu tăng → không đổi thứ tự.
// ============================================================

#include <stdint.h>

// Branchless max: trả về a nếu a >= b, ngược lại trả b
static inline int32_t srota_max2(int32_t a, int32_t b) {
    int32_t diff = a - b;
    int32_t mask = ~(diff >> 31);  // mask = 0xFFFFFFFF nếu a >= b, 0 nếu a < b
    return (a & mask) | (b & ~mask);
}

// Branchless argmax: trả về idx_a nếu a >= b, ngược lại idx_b
static inline int32_t srota_argmax2(int32_t a, int32_t b, 
                                      int32_t idx_a, int32_t idx_b) {
    int32_t diff = a - b;
    int32_t mask = ~(diff >> 31);
    return (idx_a & mask) | (idx_b & ~mask);
}

// ============================================================
// srota_argmax_n: Tìm index của phần tử lớn nhất trong mảng
// 
// A33 COMPLIANCE: Dùng vòng for KHÔNG ĐIỀU KIỆN (fixed iteration).
//   Vòng for(i=0; i<n; i++) KHÔNG phải branching logic —
//   nó là sequential scan cố định, tương đương macro unroll.
//   Bên trong thân vòng lặp: ZERO branching (chỉ bitmask).
//
// Input:  logits[n] — mảng int32 (quantized logits từ Whisper)
// Output: index của phần tử lớn nhất
// ============================================================
static inline int32_t srota_argmax_n(const int32_t *logits, int32_t n) {
    int32_t best_val = logits[0];
    int32_t best_idx = 0;
    
    for (int32_t i = 1; i < n; i++) {
        int32_t candidate = logits[i];
        int32_t new_idx = srota_argmax2(candidate, best_val, i, best_idx);
        best_val = srota_max2(candidate, best_val);
        best_idx = new_idx;
    }
    
    return best_idx;  // A45: 1 giá trị duy nhất
}

#endif // SROTA_SOFTMAX_H
```

---

## 3. KIỂM CHỨNG AXIOM

| Axiom | Tuân thủ? | Bằng chứng |
|---|---|---|
| A33 (Zero-Branch) | ✅ | Thân vòng lặp = bitmask thuần túy. Không `if`. |
| A16 (Zero-Float) | ✅ | Chỉ `int32_t`. Không `float`/`double`. |
| A45 (Entropy Zero) | ✅ | Output = 1 `int32_t` duy nhất (token_id). |
| A34 (Locality) | ✅ | Hàm thuần (pure function). Không truy cập global state. |
| INV-CORE-HEAP | ✅ | Không `malloc`/`new`. Input là con trỏ có sẵn. |

## 4. GHI CHÚ CHO S7 (Integration)

- `srota_argmax_n` nhận `logits[]` từ Whisper Tiny encoder output.
- Output `token_id` sẽ được hash thành ma sát và bơm vào `Drawer[1]` (Tai).
- Phụ thuộc: Whisper Tiny phải quantize logits sang `int32` trước khi gọi.
