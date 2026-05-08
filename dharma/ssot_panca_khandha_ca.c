// @dukkha: Môi trường chỉ tuân theo vật lý, không có ý chí.
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "dharma/ssot_mmap_bridge.h"
#include "dharma/ssot_ganita.h"          // [GA-001..004] Toán học Khí quyển Nhiệt động
#include "khandha/vijnana/cytoplasm_dich_bao.h"
extern void *memset(void *dest, int val, unsigned long len);

// §h.1 — CƠ BẮP (Vẽ thân xác lên Màng)
void kamma_render(int state) { (void)state; }

// [EVO-76] Holographic Projection: Bơm Điểm Kỳ Dị (Singularity Pump)
void kamma_render_membrane(int active_cells) {
    long valid_mem = -(((long)g_loka_map != -1) & ((long)g_loka_map != 0));
    static zen_u8 dummy[LOKA_CHANNELS] = {0}; 
    
    for (int i = 0; i < active_cells; i++) {
        unsigned short cx, cy;
        alaya_get_coords(i, &cx, &cy);
        
        int mass = alaya_get_mass(i);
        int tension = alaya_get_tension(i);
        int is_pacemaker = alaya_is_pacemaker(i);
        
        int is_alive_mask = -(mass > 0);
        int is_dead_mask = ~is_alive_mask;
        
        int px = citta_formula_coord_clamp((int)cx, CAKKHU_W);
        int py = citta_formula_coord_clamp((int)cy, CAKKHU_H);
        
        int map_idx = (py * CAKKHU_W + px) * LOKA_CHANNELS;
        zen_u8* pixel = (zen_u8 *)(((long)(g_loka_map + map_idx) & valid_mem) | ((long)dummy & ~valid_mem));
        
        // [EVO-77 Ontology Lock] Sinh vật sống chiếm không gian vật lý mỏng (32). Xác chết đặc (255).
        // SỬA: Loka là màng lưu trữ tự nhiên. Xác chết chỉ được ném xuống màng 1 lần duy nhất lúc Apoptosis.
        zen_u8 g_alive = citta_formula_loka_render_mask(is_alive_mask, 32, pixel[LOKA_G_RUPA]);
        pixel[LOKA_G_RUPA] = g_alive;
        
        pixel[LOKA_A_PHERO] = citta_formula_loka_render_mask(is_alive_mask, (zen_u8)tension, pixel[LOKA_A_PHERO]);
        
        int pacemaker_mask = -(is_pacemaker >= 1);
        pixel[LOKA_W_SPAWN] = citta_formula_loka_render_mask(pacemaker_mask, 255, pixel[LOKA_W_SPAWN]);
    }
}


// [EVO-74] The Dissipative Substrate: Pure C++ PDEs (Branchless)
void kamma_ca_step() {
    long valid_mem = -(((long)g_loka_map != -1) & ((long)g_loka_map != 0));
    
    static zen_u8 buffer_read[LOKA_SIZE];
    static zen_u8 buffer_write[LOKA_SIZE];
    
    // Nếu mmap chưa sẵn sàng, trỏ thẳng vào buffer nội bộ
    zen_u8* loka_mem = (zen_u8*)(((long)g_loka_map & valid_mem) | ((long)buffer_read & ~valid_mem));

    // ════════════════════════════════════════════════════════════
    // PHA 0: TÍNH TOÁN LỰC MÔ-MEN XOẮN QUÁN TÍNH (OCULOMOTOR TORQUE)
    // ════════════════════════════════════════════════════════════
    long sum_x = 0, sum_y = 0, total_r = 0;
    for (int y = 0; y < CAKKHU_H; y++) {
        for (int x = 0; x < CAKKHU_W; x++) {
            int r = loka_mem[(y * CAKKHU_W + x) * LOKA_CHANNELS + LOKA_R_OJAS];
            sum_x += x * r;
            sum_y += y * r;
            total_r += r;
        }
    }
    
    int fovea_x = CAKKHU_W / 2;
    int fovea_y = CAKKHU_H / 2;
    
    // [INV-CORE-108] O(1) Branchless centroid
    long safe_total_r = total_r | (1 & -(total_r <= 0));
    int has_r_mask = -(total_r > 0);
    int cx = ((sum_x / safe_total_r) & has_r_mask) | (fovea_x & ~has_r_mask);
    int cy = ((sum_y / safe_total_r) & has_r_mask) | (fovea_y & ~has_r_mask);
    
    int saccade_dx = cx - fovea_x;
    int saccade_dy = cy - fovea_y;
    
    // [GA-005] GA_SACCADE_THRESHOLD = 10, GA_SACCADE_MAX_FLOW = 1
    // Branchless flow (1, 0, or -1)
    int flow_x = citta_formula_oculomotor_flow(saccade_dx);
    int flow_y = citta_formula_oculomotor_flow(saccade_dy);

    // [MỚI] CỘNG HƯỞNG ĐỘNG ĐẤT TỪ GIA TỐC KẾ NGOẠI VI (Scale Normalization O(1))
    static int dummy_weather[2] = {0, 0};
    long valid_weather = -((long)g_weather_map != 0);
    int* weather = (int*)(((long)g_weather_map & valid_weather) | ((long)dummy_weather & ~valid_weather));
    
    int weather_drift_x = weather[0] >> 4; // Chuẩn hóa tỷ lệ: Gió tạt không đè bẹp Mắt
    int weather_drift_y = weather[1] >> 4;
    flow_x += weather_drift_x;
    flow_y += weather_drift_y;

    // ════════════════════════════════════════════════════════════
    // PHA 1: TRƯỜNG NHIỆT ĐỘNG (PDEs SOLVER O(1))
    // ════════════════════════════════════════════════════════════
    for (int y = 0; y < CAKKHU_H; y++) {
        for (int x = 0; x < CAKKHU_W; x++) {
            int idx = (y * CAKKHU_W + x) * LOKA_CHANNELS;
            
            int r_c = loka_mem[idx + LOKA_R_OJAS];         // Heat
            int g_c = loka_mem[idx + LOKA_G_RUPA];  // Morphology
            int b_c = loka_mem[idx + LOKA_B_WATER]; // Acoustic
            int a_c = loka_mem[idx + LOKA_A_PHERO]; // Radio
            int w_c = loka_mem[idx + LOKA_W_SPAWN];            // Power

            // [EVO-75] Lưới Wrap-around Torus (O(1) Branchless)
            int y_up   = (y - 1 + CAKKHU_H) % CAKKHU_H;
            int y_down = (y + 1) % CAKKHU_H;
            int x_left = (x - 1 + CAKKHU_W) % CAKKHU_W;
            int x_right= (x + 1) % CAKKHU_W;

            // Tọa độ 8 hướng (Moore Neighborhood)
            int up_idx    = (y_up * CAKKHU_W + x) * LOKA_CHANNELS;
            int down_idx  = (y_down * CAKKHU_W + x) * LOKA_CHANNELS;
            int left_idx  = (y * CAKKHU_W + x_left) * LOKA_CHANNELS;
            int right_idx = (y * CAKKHU_W + x_right) * LOKA_CHANNELS;
            int ul_idx    = (y_up * CAKKHU_W + x_left) * LOKA_CHANNELS;
            int ur_idx    = (y_up * CAKKHU_W + x_right) * LOKA_CHANNELS;
            int dl_idx    = (y_down * CAKKHU_W + x_left) * LOKA_CHANNELS;
            int dr_idx    = (y_down * CAKKHU_W + x_right) * LOKA_CHANNELS;

            // Tách các Kênh của 8 Láng giềng
            int r_sum = loka_mem[up_idx+LOKA_R_OJAS] + loka_mem[down_idx+LOKA_R_OJAS] + loka_mem[left_idx+LOKA_R_OJAS] + loka_mem[right_idx+LOKA_R_OJAS]
                      + loka_mem[ul_idx+LOKA_R_OJAS] + loka_mem[ur_idx+LOKA_R_OJAS] + loka_mem[dl_idx+LOKA_R_OJAS] + loka_mem[dr_idx+LOKA_R_OJAS];
            int b_sum = loka_mem[up_idx+LOKA_B_WATER] + loka_mem[down_idx+LOKA_B_WATER] + loka_mem[left_idx+LOKA_B_WATER] + loka_mem[right_idx+LOKA_B_WATER]
                      + loka_mem[ul_idx+LOKA_B_WATER] + loka_mem[ur_idx+LOKA_B_WATER] + loka_mem[dl_idx+LOKA_B_WATER] + loka_mem[dr_idx+LOKA_B_WATER];
            int w_sum = loka_mem[up_idx+LOKA_W_SPAWN] + loka_mem[down_idx+LOKA_W_SPAWN] + loka_mem[left_idx+LOKA_W_SPAWN] + loka_mem[right_idx+LOKA_W_SPAWN]
                      + loka_mem[ul_idx+LOKA_W_SPAWN] + loka_mem[ur_idx+LOKA_W_SPAWN] + loka_mem[dl_idx+LOKA_W_SPAWN] + loka_mem[dr_idx+LOKA_W_SPAWN];
            int g_sum = loka_mem[up_idx+LOKA_G_RUPA] + loka_mem[down_idx+LOKA_G_RUPA] + loka_mem[left_idx+LOKA_G_RUPA] + loka_mem[right_idx+LOKA_G_RUPA]
                      + loka_mem[ul_idx+LOKA_G_RUPA] + loka_mem[ur_idx+LOKA_G_RUPA] + loka_mem[dl_idx+LOKA_G_RUPA] + loka_mem[dr_idx+LOKA_G_RUPA];

            int a_sum = loka_mem[up_idx+LOKA_A_PHERO] + loka_mem[down_idx+LOKA_A_PHERO] + loka_mem[left_idx+LOKA_A_PHERO] + loka_mem[right_idx+LOKA_A_PHERO]
                      + loka_mem[ul_idx+LOKA_A_PHERO] + loka_mem[ur_idx+LOKA_A_PHERO] + loka_mem[dl_idx+LOKA_A_PHERO] + loka_mem[dr_idx+LOKA_A_PHERO];

            int a_left = loka_mem[left_idx + LOKA_A_PHERO];
            int a_right = loka_mem[right_idx + LOKA_A_PHERO];
            int a_up = loka_mem[up_idx + LOKA_A_PHERO];
            int a_down = loka_mem[down_idx + LOKA_A_PHERO];
            int grad_a_x = a_right - a_left;
            int grad_a_y = a_down - a_up;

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
            // [EVO-77 Ontology Lock] Tách Cõi Vô Cơ (Môi trường) và Cõi Hữu Cơ (Xác chết)
            // Chỉ G > 128 mới được coi là Biomass phân hủy được. G <= 128 là Môi trường/Cơ thể sống.
            int is_organic_mask = -(g_c > 128); // 0xFFFFFFFF nếu xác chết, 0 nếu vô cơ
            
            // Tảo (B) ăn G nhưng chỉ kích hoạt nếu đó là Xác chết
            int b_eats_g = (diff_g >> PATHOGEN_INCUBATION_SHIFT) & is_organic_mask;
            int b_dampens_r = diff_b >> 2; 
            int a_neutralizes_b = diff_a >> MACROPHAGE_EAT_SHIFT;
            int exothermic_heat = a_neutralizes_b;

            // [MỚI] 1. ÁNH SÁNG THANH TẨY
            int r_evaporates_g = diff_r >> 3; // R đốt G (Mặt trời nung chảy Xác)
            int r_dries_b = diff_r >> 2;      // R diệt B (Mặt trời thiêu rụi Tảo)

            // [MỚI] 2. PHÂN HỦY SINH NHIỆT 
            // Phân hủy sinh nhiệt chỉ xảy ra với xác chết hữu cơ
            int g_decay_total = (diff_g >> 4) & is_organic_mask;  // Lượng Xác ủ bị phân hủy
            int g_decays_r = g_decay_total >> 1; // Chỉ 50% biến thành Nhiệt, 50% thất thoát vào cõi Hư Vô (Entropy Sink)

            // [MỚI] 3. XUNG ĐỘNG & BÙN LẦY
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
        }
    }

    // ════════════════════════════════════════════════════════════
    // PHA 2: CHỐT TRẠNG THÁI & SACCADIC ADVECTION (COMMIT)
    // ════════════════════════════════════════════════════════════
    for (int y = 0; y < CAKKHU_H; y++) {
        for (int x = 0; x < CAKKHU_W; x++) {
            int idx = (y * CAKKHU_W + x) * LOKA_CHANNELS;
            
            // Ojas (Kênh R) là Ánh sáng chiếu thẳng từ Thấu kính, KHÔNG BỊ TRÔI!
            zen_u8 new_r = buffer_write[idx + LOKA_R_OJAS];
            
            // G, B, A, W là hệ sinh thái ngập trong Dịch kính -> Trôi theo Advection
            int src_x = (x + flow_x + CAKKHU_W) % CAKKHU_W;
            int src_y = (y + flow_y + CAKKHU_H) % CAKKHU_H;
            int src_idx = (src_y * CAKKHU_W + src_x) * LOKA_CHANNELS;
            
            loka_mem[idx + LOKA_R_OJAS] = new_r;
            loka_mem[idx + LOKA_G_RUPA] = buffer_write[src_idx + LOKA_G_RUPA];
            loka_mem[idx + LOKA_B_WATER] = buffer_write[src_idx + LOKA_B_WATER];
            loka_mem[idx + LOKA_A_PHERO] = buffer_write[src_idx + LOKA_A_PHERO];
            loka_mem[idx + LOKA_W_SPAWN] = buffer_write[src_idx + LOKA_W_SPAWN];
        }
    }
}

#ifdef __cplusplus
}
#endif
