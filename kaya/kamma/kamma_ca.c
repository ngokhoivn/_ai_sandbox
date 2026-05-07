// @dukkha: Môi trường chỉ tuân theo vật lý, không có ý chí.
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "kaya/kaya_mmap_bridge.h"
#include "kaya/kaya_ganita.h"          // [GA-001..004] Toán học Khí quyển Nhiệt động
#include "kaya/alaya/cytoplasm_dich_bao.h"
extern void *memset(void *dest, int val, unsigned long len);

// §h.1 — CƠ BẮP (Vẽ thân xác lên Màng)
void kaya_kamma_render(int state) { (void)state; }

// [EVO-46 §8.2] Holographic Projection: C++ trực tiếp in hình lên Màng
void kaya_kamma_render_membrane(int active_cells) {
    long valid_mem = -(((long)g_loka_map != -1) & ((long)g_loka_map != 0));
    static zen_u8 dummy[LOKA_CHANNELS] = {0}; // Hứng an toàn 5 kênh
    
    for (int i = 0; i < active_cells; i++) {
        unsigned short cx, cy;
        kaya_alaya_get_coords(i, &cx, &cy);
        int mass = kaya_alaya_get_mass(i);
        int is_pacemaker = kaya_alaya_is_pacemaker(i);
        
        int radius = (int)kaya_alaya_get_radius(i);  // [EVO-11 §FOSSIL]
        int pacemaker_mask = -(is_pacemaker >= 1);
        int hurt_mask = -(mass <= 0);
        
        // [EVO-11 §FOSSIL] Vẽ vùng vuông bán kính radius lên Màng (Bounded iteration, max 9x9)
        for (int ry = -radius; ry <= radius; ry++) {
            for (int rx = -radius; rx <= radius; rx++) {
                int px = (int)cx + rx;
                int py = (int)cy + ry;
                // [EVO-49 #49] Coordinate Clamp (SSOT)
                px = citta_formula_coord_clamp(px, CAKKHU_W);
                py = citta_formula_coord_clamp(py, CAKKHU_H);
                
                int map_idx = (py * CAKKHU_W + px) * LOKA_CHANNELS;
                zen_u8* pixel = (zen_u8 *)(((long)(g_loka_map + map_idx) & valid_mem) | ((long)dummy & ~valid_mem));
                
                pixel[LOKA_G_RUPA] = 255;  // Body Trail (Hình)
                pixel[LOKA_A_PHERO] = citta_formula_loka_render_mask(pacemaker_mask, 255, pixel[LOKA_A_PHERO]);  // Pacemaker (Mùi)
                pixel[LOKA_R_OJAS] = citta_formula_loka_render_mask(hurt_mask, 255, pixel[LOKA_R_OJAS]);   // Hurt (Nhiệt)
            }
        }
    }
}


// [EVO-74] The Dissipative Substrate: Pure C++ PDEs (Branchless)
void kaya_kamma_ca_step() {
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
    int flow_x = (saccade_dx > 10) - (saccade_dx < -10);
    int flow_y = (saccade_dy > 10) - (saccade_dy < -10);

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

            // 1. Kênh R (Truyền Nhiệt - Heat Diffusion)
            int laplacian_r = r_sum - (r_c << 3);  // r_c * 8
            int heat_diffused = r_c + (laplacian_r >> LAPLACIAN_R_SHIFT);
            int cataract_shadow = g_c >> CATARACT_SHADOW_SHIFT; // ID 18 chan ID 6
            int new_r = heat_diffused - HEAT_DECAY - cataract_shadow;
            new_r = (new_r | -(new_r > 255)) & 0xFF;
            new_r = new_r & -(new_r > 0);

            // TÍNH KÊNH A TRƯỚC ĐỂ LẤY KHỐI LƯỢNG THỰC BÀO
            // 4. Kênh A (Bạch Cầu - Tiêu biến)
            int new_a = a_c - RADIO_DECAY;
            new_a = (new_a | -(new_a > 255)) & 0xFF;
            new_a = new_a & -(new_a > 0);

            // 3. Kênh G (Hình Thái - Ruồi Bay phân rã)
            int phagocytosis_eat = new_a << MACROPHAGE_EAT_SHIFT; // ID 7 an ID 11
            int new_g = g_c - MORPH_DECAY - phagocytosis_eat;
            new_g = (new_g | -(new_g > 255)) & 0xFF;
            new_g = new_g & -(new_g > 0);

            // 2. Kênh B (Ổ Viêm - Mầm Bệnh Lây Lan)
            int pathogen_spawn = g_c >> PATHOGEN_INCUBATION_SHIFT; // ID 12 no tu ID 11
            int new_b = (b_sum >> 3) - ACOUSTIC_DAMP + pathogen_spawn;
            new_b = (new_b | -(new_b > 255)) & 0xFF;
            new_b = new_b & -(new_b > 0);

            // 5. Kênh W (Cytokine - Hóa ứng động nhớt)
            int laplacian_w = w_sum - (w_c << 3);
            int new_w = w_c + (laplacian_w >> LAPLACIAN_W_SHIFT); // Nhớt hơn nhiệt nên khuếch tán chậm hơn
            new_w = (new_w | -(new_w > 255)) & 0xFF;
            new_w = new_w & -(new_w > 0);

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
