# Sandbox: Trophic Cascade (Chuỗi Thức Ăn Lượng Tử)
*Ngày 08/05/2026*

Vấn đề rò rỉ khối lượng (Mass Conservation Leak) đã được phát hiện ở vòng lặp Đại Dương (`kamma_ca.c`). Tảo Giáp Độc (B) sinh ra từ Nhầy Hoại Sinh (G) nhưng lượng Nhầy không bị giảm đi. Điều này vi phạm nguyên lý sinh thái học khép kín của Citta.

Bản phác thảo này tách biệt **Khuếch tán (Diffusion)** và **Phản ứng (Reaction/Trophic Cascade)** thành hai pha rõ ràng.

## 1. RAW DIFF: `kaya/kaya_ganita.h`

Thay đổi hàm sinh mầm bệnh cũ thành hàm khuếch tán thuần túy:

```c
// [NEW]
// 4. Kênh B: Viêm Di Căn (Pathogen Diffusion)
static inline int citta_formula_pde_pathogen_diffusion(int b_sum, int b_c) {
    int laplacian_b = b_sum - (b_c << 3);
    int new_b = b_c + (laplacian_b >> 3) - ACOUSTIC_DAMP;
    new_b = (new_b | -(new_b > 255)) & 0xFF;
    return new_b & -(new_b > 0);
}
```

## 2. RAW DIFF: `kaya/kamma/kamma_ca.c`

Chia vòng lặp CA thành 2 pha, tính toán ăn thịt lẫn nhau dựa trên phương trình O(1) Branchless:

```c
            // ----------------------------------------------------
            // PHA 1: KHUẾCH TÁN (DIFFUSION)
            // ----------------------------------------------------
            int diff_r = citta_formula_pde_heat_diffusion(r_sum, r_c, g_c);
            int diff_a = citta_formula_pde_phero_diffusion(a_sum, a_c);
            int diff_g = citta_formula_pde_morphology_diffusion(g_sum, g_c, grad_a_x, grad_a_y);
            int diff_b = citta_formula_pde_pathogen_diffusion(b_sum, b_c);
            int diff_w = citta_formula_pde_cytokine_diffusion(w_sum, w_c);

            // ----------------------------------------------------
            // PHA 2: CHUỖI THỨC ĂN (TROPHIC CASCADE)
            // ----------------------------------------------------
            // B ăn G (Tảo sinh ra từ việc phân hủy Xác/Nhầy)
            int b_eats_g = diff_g >> PATHOGEN_INCUBATION_SHIFT;
            
            // B dập R (Tảo độc che khuất Mặt trời)
            int b_dampens_r = diff_b >> 2; // Giảm 25% cường độ Ojas
            
            // A diệt B (Pheromone / Bạch Cầu trung hòa Tảo Độc)
            int a_neutralizes_b = diff_a >> MACROPHAGE_EAT_SHIFT;

            // ----------------------------------------------------
            // CÂN BẰNG KHỐI LƯỢNG (MASS CONSERVATION)
            // ----------------------------------------------------
            // A và B trung hòa sinh ra Nhiệt (Phản ứng tỏa nhiệt - Exothermic)
            int exothermic_heat = a_neutralizes_b;

            int new_r = diff_r - b_dampens_r + exothermic_heat;
            new_r &= -(new_r > 0);
            new_r = (new_r | -(new_r > 255)) & 0xFF; // Kẹp 255 tránh bùng nổ nhiệt

            int new_g = diff_g - b_eats_g;
            new_g &= -(new_g > 0);

            int new_b = diff_b + b_eats_g - a_neutralizes_b;
            new_b &= -(new_b > 0);
            new_b = (new_b | -(new_b > 255)) & 0xFF;

            int new_a = diff_a - a_neutralizes_b;
            new_a &= -(new_a > 0);
            
            int new_w = diff_w; // W không tham gia trực tiếp vào chuỗi thức ăn này

            // Đóng gói 5 Kênh vào Màng
            buffer_write[idx + LOKA_R_OJAS] = (zen_u8)new_r;
            buffer_write[idx + LOKA_G_RUPA] = (zen_u8)new_g;
            buffer_write[idx + LOKA_B_WATER] = (zen_u8)new_b;
            buffer_write[idx + LOKA_A_PHERO] = (zen_u8)new_a;
            buffer_write[idx + LOKA_W_SPAWN] = (zen_u8)new_w;
```

---
*Chờ lệnh phê duyệt từ Người Đào Kênh để cắt mã ném vào lõi thật.*
