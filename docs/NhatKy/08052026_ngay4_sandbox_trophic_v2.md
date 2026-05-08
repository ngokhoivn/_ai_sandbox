# Sandbox: Trophic Cascade Phase 2 (Đóng 6 Lỗ Hổng Sinh Thái)
*Ngày 08/05/2026*

Sau khi phân tích Ma trận EVO-76, phát hiện 6 Lỗ hổng (Missing Links) ở mức độ "Chữ Thập ⬛" trong Code hiện tại. Bản vá này cấy ghép toàn bộ 6 mũi tên `⬆️` `⬇️` còn sót lại vào Lò Sinh Tử.

## 1. RAW DIFF: `kaya/kaya_ganita.h`

Sửa đổi Kênh R (Truyền nhiệt) để hấp thụ Gradient từ Kênh A (Lỗ hổng 6: A hút R). Gỡ bỏ `cataract_shadow` để nhường quyền bốc hơi cho Pha 2.

```c
// [NEW] kaya_ganita.h
// 1. Kênh R: Truyền Nhiệt (Heat Diffusion)
static inline int citta_formula_pde_heat_diffusion(int r_sum, int r_c, int grad_a_x, int grad_a_y) {
    int laplacian_r = r_sum - (r_c << 3);
    
    // Lỗ hổng 6 (A hút R): Khuếch tán bị uốn cong bởi Từ trường Pheromone
    int anisotropic_drift = (grad_a_x + grad_a_y) >> ANISOTROPIC_SHIFT; 
    
    int heat_diffused = r_c + (laplacian_r >> LAPLACIAN_R_SHIFT) + anisotropic_drift - HEAT_DECAY;
    heat_diffused = (heat_diffused | -(heat_diffused > 255)) & 0xFF;
    return heat_diffused & -(heat_diffused > 0);
}
```

## 2. RAW DIFF: `kaya/kamma/kamma_ca.c`

Khởi tạo các phản ứng bạo liệt: Ánh sáng Thanh Tẩy và Nổ Cytokine.

```c
            // ----------------------------------------------------
            // PHA 1: KHUẾCH TÁN (DIFFUSION)
            // [INV-THERMO-074] Thermodynamics PDEs (laplacian & HEAT_DECAY) moved to kaya_ganita.h
            // ----------------------------------------------------
            int diff_r = citta_formula_pde_heat_diffusion(r_sum, r_c, grad_a_x, grad_a_y);
            int diff_a = citta_formula_pde_phero_diffusion(a_sum, a_c);
            int diff_g = citta_formula_pde_morphology_diffusion(g_sum, g_c, grad_a_x, grad_a_y);
            int diff_b = citta_formula_pde_pathogen_diffusion(b_sum, b_c);
            int diff_w = citta_formula_pde_cytokine_diffusion(w_sum, w_c);

            // ----------------------------------------------------
            // PHA 2: CHUỖI THỨC ĂN (TROPHIC CASCADE V2)
            // ----------------------------------------------------
            // [CŨ] B ăn G, B dập R, A diệt B
            int b_eats_g = diff_g >> PATHOGEN_INCUBATION_SHIFT;
            int b_dampens_r = diff_b >> 2; 
            int a_neutralizes_b = diff_a >> MACROPHAGE_EAT_SHIFT;
            int exothermic_heat = a_neutralizes_b;

            // [MỚI] 1. ÁNH SÁNG THANH TẨY (Lỗ hổng 1 & 2)
            int r_evaporates_g = diff_r >> 3; // R đốt G (Mặt trời nung chảy Xác)
            int r_dries_b = diff_r >> 2;      // R diệt B (Mặt trời thiêu rụi Tảo)

            // [MỚI] 2. PHÂN HỦY SINH NHIỆT (Lỗ hổng 3)
            int g_decay_total = diff_g >> 4;  // Lượng Xác ủ bị phân hủy
            int g_decays_r = g_decay_total >> 1; // Chỉ 50% biến thành Nhiệt, 50% thất thoát vào cõi Hư Vô (Entropy Sink)


            // [MỚI] 3. XUNG ĐỘNG & BÙN LẦY (Lỗ hổng 4 & 5)
            int w_breaks_g = diff_w >> 2;     // W bẻ gãy G (Phân bào xới đất)
            int b_damps_w = diff_b >> 2;      // B làm loãng W (Tảo cản Xung động)

            // ----------------------------------------------------
            // CÂN BẰNG KHỐI LƯỢNG (MASS CONSERVATION)
            // ----------------------------------------------------
            // R = R - B_che_khuất + Nhiệt_Trung_Hòa(A+B) + Nhiệt_Ủ_Rác(G)
            int new_r = diff_r - b_dampens_r + exothermic_heat + g_decays_r;
            new_r &= -(new_r > 0);
            new_r = (new_r | -(new_r > 255)) & 0xFF; // Kẹp 255

            // G = G - B_ăn_G - R_đốt_G - W_phá_G - G_tự_phân_hủy
            int new_g = diff_g - b_eats_g - r_evaporates_g - w_breaks_g - g_decay_total;
            new_g &= -(new_g > 0);

            // B = B + B_ăn_G - A_diệt_B - R_đốt_B
            int new_b = diff_b + b_eats_g - a_neutralizes_b - r_dries_b;
            new_b &= -(new_b > 0);
            new_b = (new_b | -(new_b > 255)) & 0xFF;

            // A = A - A_diệt_B
            int new_a = diff_a - a_neutralizes_b;
            new_a &= -(new_a > 0);
            
            // W = W - B_dập_W
            int new_w = diff_w - b_damps_w;
            new_w &= -(new_w > 0);

            // Đóng gói 5 Kênh vào Màng
            buffer_write[idx + LOKA_R_OJAS] = (zen_u8)new_r;
            buffer_write[idx + LOKA_G_RUPA] = (zen_u8)new_g;
            buffer_write[idx + LOKA_B_WATER] = (zen_u8)new_b;
            buffer_write[idx + LOKA_A_PHERO] = (zen_u8)new_a;
            buffer_write[idx + LOKA_W_SPAWN] = (zen_u8)new_w;
```
