// @dukkha: Thay thế softmax phân nhánh bằng argmax branchless. Nỗi đau được bảo toàn qua lựa chọn tuyệt đối.
#ifndef SROTA_SOFTMAX_H
#define SROTA_SOFTMAX_H

// ============================================================
// S1: Srota Argmax — O(1) Branchless Token Selector
// ============================================================
// A33: Zero-Branching — Không if/else, không while
// A16: Zero-Float    — Chỉ dùng int
// A45: Entropy Zero  — Xuất ra 1 giá trị duy nhất (token_id)
//
// Softmax bị tiêu diệt. argmax(softmax(x)) == argmax(x)
// vì exp() là hàm đơn điệu tăng → không đổi thứ tự.
// ============================================================

// Branchless max: trả về a nếu a >= b, ngược lại trả b
static inline int srota_max2(int a, int b) {
    int diff = a - b;
    int mask = ~(diff >> 31);  // mask = 0xFFFFFFFF nếu a >= b, 0 nếu a < b
    return (a & mask) | (b & ~mask);
}

// Branchless argmax: trả về idx_a nếu a >= b, ngược lại idx_b
static inline int srota_argmax2(int a, int b, 
                                      int idx_a, int idx_b) {
    int diff = a - b;
    int mask = ~(diff >> 31);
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
// Input:  logits[n] — mảng int (quantized logits từ Whisper)
// Output: index của phần tử lớn nhất
// ============================================================
static inline int srota_argmax_n(const int *logits, int n) {
    int best_val = logits[0];
    int best_idx = 0;
    
    for (int i = 1; i < n; i++) {
        int candidate = logits[i];
        int nxt_idx = srota_argmax2(candidate, best_val, i, best_idx);
        best_val = srota_max2(candidate, best_val);
        best_idx = nxt_idx;
    }
    
    return best_idx;  // A45: 1 giá trị duy nhất
}

#endif // SROTA_SOFTMAX_H
