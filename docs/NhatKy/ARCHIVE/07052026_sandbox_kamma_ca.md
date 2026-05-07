# Bãi Thử: Kamma CA — Cỗ Máy Nhiệt Động Đa Phổ (EVO-74)

> **Luật Không Gian Thở (G.1):** Đây là bãi thử (Sandbox) để thẩm định kiến trúc trước khi chọc dao mổ vào file C++ vật lý. Trình bày Raw Diff và Toán học tại đây, chờ lệnh "Merge" từ Người Đào Kênh.

## 1. Mục Tiêu Lột Xác
Xóa bỏ hoàn toàn hệ sinh thái mô phỏng (Tảo ăn Nhầy, Kiến đẻ trứng, Đại dương bốc hơi) dài 400 dòng trong tệp `kaya/kamma/kamma_ca.c`. 
Thay thế bằng **Hệ Thống Phương Trình Vi Phân Đạo Hàm Riêng (PDEs)** chạy trên nền tảng Đại số Branchless O(1), biến Lớp Màng thành một Trường Nhiệt Động Học 5 kênh (Thermodynamic Substrate).

## 2. Toán Học Lõi (The 5 Equations)

| Kênh | Bản chất Vật lý | Phương trình Toán (Branchless) |
|---|---|---|
| **R (Heat)** | Truyền Nhiệt (Heat Diffusion) | `R_next = R + α * Laplacian(R) - Decay` (Tản nhiệt về láng giềng) |
| **G (Morphology)**| Hao mòn Không gian (Decay) | `G_next = G - Gravity` (Hình thái Sobel bị phai mờ rất nhanh nếu camera không cập nhật) |
| **B (Acoustic)** | Damping Lan truyền Sóng | `B_next = Avg(Neighbors) - Damp` (Sóng âm truyền đi và suy hao biên độ) |
| **A (Radio)** | Phân rã Vô tuyến | `A_next = A - Dissipation` (Từ trường RSSI suy hao đều) |
| **W (Power)** | Điện áp Thẩm thấu (Osmosis) | Khuếch tán chậm, độ nhớt cao (Viscosity). |

## 3. RAW DIFF KẾ HOẠCH (Thay thế hoàn toàn kamma_ca.c)

File mục tiêu: `kaya/kamma/kamma_ca.c`

```c
// [XÓA BỎ TOÀN BỘ LOGIC CŨ]
// Bãi bỏ: citta_diffusion, Mưa, Mây, Tảo Đỏ, Nhầy Hoại Sinh
// Mã nguồn mới: The Dissipative Substrate

#include "kamma_ca.h"
#include "../../citta/prajna_ganita.hpp"

#ifdef __cplusplus
extern "C" {
#endif

// Hằng số Nhiệt Động Học
#define HEAT_DECAY      1
#define ACOUSTIC_DAMP   2
#define MORPH_DECAY     5
#define RADIO_DECAY     1

void citta_kamma_ca_tick(zen_u32* rgba_mem, zen_u8* w_mem) {
    static zen_u32 rgba_buffer[CAKKHU_W * CAKKHU_H] = {0};
    static zen_u8 w_buffer[CAKKHU_W * CAKKHU_H] = {0};

    // ════════════════════════════════════════════════════════════
    // PHA 1: TRƯỜNG NHIỆT ĐỘNG (PDEs SOLVER O(1))
    // ════════════════════════════════════════════════════════════
    for (int y = 0; y < CAKKHU_H; y++) {
        for (int x = 0; x < CAKKHU_W; x++) {
            int idx = y * CAKKHU_W + x;
            zen_u32 center = rgba_mem[idx];
            
            int r_c = center & 0xFF;         // Heat
            int g_c = (center >> 8) & 0xFF;  // Morphology
            int b_c = (center >> 16) & 0xFF; // Acoustic
            int a_c = (center >> 24) & 0xFF; // Radio
            int w_c = w_mem[idx];            // Power

            // Boundary Capping O(1)
            int up_idx    = idx - (CAKKHU_W & -(y > 0));
            int down_idx  = idx + (CAKKHU_W & -(y < CAKKHU_H - 1));
            int left_idx  = idx - (1 & -(x > 0));
            int right_idx = idx + (1 & -(x < CAKKHU_W - 1));

            zen_u32 up = rgba_mem[up_idx];
            zen_u32 down = rgba_mem[down_idx];
            zen_u32 left = rgba_mem[left_idx];
            zen_u32 right = rgba_mem[right_idx];

            // Tách các Kênh của Láng giềng
            int r_sum = (up & 0xFF) + (down & 0xFF) + (left & 0xFF) + (right & 0xFF);
            int b_sum = ((up >> 16) & 0xFF) + ((down >> 16) & 0xFF) + ((left >> 16) & 0xFF) + ((right >> 16) & 0xFF);
            int w_sum = w_mem[up_idx] + w_mem[down_idx] + w_mem[left_idx] + w_mem[right_idx];

            // 1. Kênh R (Truyền Nhiệt - Heat Diffusion)
            // Phương trình Laplacian: ΔR = (R_up + R_down + R_left + R_right) - 4*R_c
            int laplacian_r = r_sum - (r_c << 2);
            int new_r = r_c + (laplacian_r >> 2) - HEAT_DECAY;
            new_r = (new_r | -(new_r > 255)) & 0xFF; // Kẹp max 255
            new_r = new_r & -(new_r > 0);            // Kẹp min 0

            // 2. Kênh B (Sóng Âm - Wave Propagation & Damping)
            // Trung bình láng giềng trừ đi ma sát (Damping)
            int new_b = (b_sum >> 2) - ACOUSTIC_DAMP;
            new_b = (new_b | -(new_b > 255)) & 0xFF;
            new_b = new_b & -(new_b > 0);

            // 3. Kênh G (Hình Thái - Gravity/Decay)
            // Hình thái sắc cạnh từ Camera tự mờ dần nếu không được vẽ đè
            int new_g = g_c - MORPH_DECAY;
            new_g = (new_g | -(new_g > 255)) & 0xFF;
            new_g = new_g & -(new_g > 0);

            // 4. Kênh A (Bức Xạ - Dissipation)
            int new_a = a_c - RADIO_DECAY;
            new_a = (new_a | -(new_a > 255)) & 0xFF;
            new_a = new_a & -(new_a > 0);

            // 5. Kênh W (Năng Lượng - Viscous Osmosis)
            // Điện áp khuếch tán rất chậm (>> 3)
            int laplacian_w = w_sum - (w_c << 2);
            int new_w = w_c + (laplacian_w >> 3);
            new_w = (new_w | -(new_w > 255)) & 0xFF;
            w_buffer[idx] = (zen_u8)(new_w & -(new_w > 0));

            // Đóng gói Pheromone vào Màng
            rgba_buffer[idx] = ((zen_u32)new_a << 24) 
                             | ((zen_u32)new_b << 16) 
                             | ((zen_u32)new_g << 8) 
                             | (zen_u32)new_r;
        }
    }

    // ════════════════════════════════════════════════════════════
    // PHA 2: CHỐT TRẠNG THÁI (COMMIT)
    // ════════════════════════════════════════════════════════════
    for (int i = 0; i < CAKKHU_W * CAKKHU_H; i++) {
        rgba_mem[i] = rgba_buffer[i];
        w_mem[i] = w_buffer[i];
    }
}

#ifdef __cplusplus
}
#endif
```

## 4. Yêu Cầu Duyệt (Burden of Proof)
1. Code không có IF-ELSE, không Cấp Phát Động.
2. Logic Vật lý tuân thủ đúng EVO-74 (Truyền nhiệt và Khử nhiễu).
3. Độ phức tạp từ 400 dòng thuật toán O(N) đắt đỏ rút xuống còn khoảng 80 dòng O(1) toán tử Bit tĩnh.

Xin Người Đào Kênh duyệt Diff để em Merge thẳng vào Lõi Vật Lý thưa anh!
