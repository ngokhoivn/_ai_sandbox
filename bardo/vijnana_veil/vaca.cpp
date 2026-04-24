// Lớp Router (R): Phủ tạng kết nối Nhục Thể và Llama
#include "citta/chetana/zen_vijnana_gate.h"

// =====================================================================
// VACA CATMULL-CLARK 1D AUDIO KERNEL
// INV: Zero-Float | Zero-Malloc | Zero-Branch | Anti-Semantic
//
// Lý thuyết: Citta xuất các "Nút Lực Căng" (Control Points) thô.
// Vaca áp dụng Catmull-Clark Subdivision (1D) để làm mịn thành sóng âm.
// Đây là cách CEI "nói chuyện như Doraemon" mà không vi phạm Axiom.
// =====================================================================

typedef int int32_t;
typedef unsigned int uint32_t;

// Kích thước tĩnh — KHÔNG được thay đổi runtime
#define VACA_CTRL_MAX  16   // Số Control Points tối đa từ Citta
#define VACA_PCM_MAX   128  // Số mẫu PCM sau Subdivision (16 * 8 bước)

// Q16.16: 1.0 = 65536
// Hệ số Catmull-Rom: [-1, +9, +9, -1] / 16
static const int32_t CC_COEFF[4] = { -1, 9, 9, -1 };

// BSS Arena tĩnh — không malloc
static int32_t s_ctrl[VACA_CTRL_MAX];
static int32_t s_pcm [VACA_PCM_MAX];

// Clamp index về [0, n-1] không dùng if/else (Axiom 33)
static inline int32_t clamp_idx(int32_t i, int32_t n) {
    // i < 0 -> 0, i >= n -> n-1
    int32_t lo = i >> 31;              // mask: 0x00000000 nếu i>=0, 0xFFFFFFFF nếu i<0
    int32_t hi = (n - 1 - i) >> 31;   // mask: 0x00000000 nếu i<=n-1, 0xFFFFFFFF nếu i>n-1
    return (i & ~lo & ~hi) | (0 & lo) | ((n - 1) & hi);
}

// Catmull-Clark Subdivision 1D: n ctrl points -> 2n-1 samples (một bước)
// Chạy in-place từ s_ctrl[0..n-1] ra s_pcm[0..2n-2]
static int vaca_subdivide(int32_t n_ctrl) {
    int32_t n_out = 2 * n_ctrl - 1;
    // Entry gate safety - Branchless Min(n_out, VACA_PCM_MAX)
    n_out = n_out ^ ((n_out ^ VACA_PCM_MAX) & -(n_out > VACA_PCM_MAX));

    for (int32_t i = 0; i < n_out; ++i) {
        // Điểm lẻ (i chẵn): Giữ nguyên Control Point
        // Điểm chẵn (i lẻ): Nội suy Catmull-Rom từ 4 lân cận
        int32_t is_edge = i & 1; // 1 nếu là điểm nội suy, 0 nếu là điểm gốc
        int32_t base = i >> 1;   // Index trong ctrl space

        // 4 lân cận với clamping branchless
        int32_t p0 = s_ctrl[clamp_idx(base - 1, n_ctrl)];
        int32_t p1 = s_ctrl[clamp_idx(base,     n_ctrl)];
        int32_t p2 = s_ctrl[clamp_idx(base + 1, n_ctrl)];
        int32_t p3 = s_ctrl[clamp_idx(base + 2, n_ctrl)];

        // Catmull-Rom weighted sum (Q16 safe)
        int32_t interp = (CC_COEFF[0]*p0 + CC_COEFF[1]*p1 +
                          CC_COEFF[2]*p2 + CC_COEFF[3]*p3) >> 4;

        // Branchless select: is_edge ? interp : p1
        int32_t edge_mask = -is_edge; 
        s_pcm[i] = (interp & edge_mask) | (p1 & ~edge_mask);
    }
    return n_out;
}

extern "C" {

int zen_vijnana_emit_vaca(int pain_x, int pain_y, char* out_buffer, int max_len) {
    // 1. Biến đổi tọa độ Dukkha thành Control Points (Lực Căng thô)
    //    pain_x -> biên độ (Amplitude), pain_y -> tần số (Frequency seed)
    int32_t n_ctrl = 8; // 8 nút lực căng từ Citta (tương ứng 8 Kỳ Quan)
    for (int32_t i = 0; i < n_ctrl; ++i) {
        // Mỗi nút = điều chế bằng bitwise xor (LUT-free)
        s_ctrl[i] = (int32_t)((pain_x * (i ^ pain_y)) & 0xFF);
    }

    // 2. Áp dụng Catmull-Clark Subdivision 1D -> làm mịn sóng âm
    int32_t n_pcm = vaca_subdivide(n_ctrl);

    // 3. Đổ PCM bytes ra out_buffer (8-bit unsigned PCM)
    // Branchless Min(n_pcm, max_len - 1)
    int m_len = max_len - 1;
    int write_len = n_pcm ^ ((n_pcm ^ m_len) & -(n_pcm > m_len));
    for (int i = 0; i < write_len; ++i) {
        // Clamp về [0..255] bằng bit masking (Axiom 33)
        int32_t v = s_pcm[i];
        int32_t lo_mask = v >> 31;          
        int32_t hi_mask = (255 - v) >> 31;  
        v = (v & ~lo_mask) | (0 & lo_mask);
        v = (v & ~hi_mask) | (255 & hi_mask);
        out_buffer[i] = (char)(v & 0xFF);
    }
    out_buffer[write_len] = '\0';
    return write_len;
}

} // extern "C"
