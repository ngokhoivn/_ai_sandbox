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
    long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
    static zen_u8 dummy[4] = {0}; // Hứng an toàn 4 kênh RGBA
    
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
                
                int map_idx = py * CAKKHU_W + px;
                zen_u8* pixel = (zen_u8 *)(((long)(g_membrane_map + map_idx * 4) & valid_mem) | ((long)dummy & ~valid_mem));
                
                pixel[MEMBRANE_A_TRAIL] = 255;  // Body Trail (Kênh A)
                pixel[MEMBRANE_B_PHERO] = citta_select(pacemaker_mask, 255, pixel[MEMBRANE_B_PHERO]);  // Pacemaker (Kênh B)
                pixel[MEMBRANE_G_HURT] = citta_select(hurt_mask, 255, pixel[MEMBRANE_G_HURT]);   // Hurt (Kênh G)
            }
        }
    }
}


// [EVO-74] The Dissipative Substrate: Pure C++ PDEs (Branchless)
void kaya_kamma_ca_step() {
    long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
    long valid_w = -(((long)g_water_map != -1) & ((long)g_water_map != 0));
    
    static zen_u32 rgba_buffer[CAKKHU_W * CAKKHU_H];
    static zen_u8 w_buffer[CAKKHU_W * CAKKHU_H];
    
    // Nếu mmap chưa sẵn sàng, trỏ thẳng vào buffer nội bộ
    zen_u32* rgba_mem = (zen_u32*)(((long)g_membrane_map & valid_mem) | ((long)rgba_buffer & ~valid_mem));
    zen_u8* w_mem = (zen_u8*)(((long)g_water_map & valid_w) | ((long)w_buffer & ~valid_w));

    // ════════════════════════════════════════════════════════════
    // PHA 0: TÍNH TOÁN LỰC MÔ-MEN XOẮN QUÁN TÍNH (OCULOMOTOR TORQUE)
    // ════════════════════════════════════════════════════════════
    long sum_x = 0, sum_y = 0, total_r = 0;
    for (int y = 0; y < CAKKHU_H; y++) {
        for (int x = 0; x < CAKKHU_W; x++) {
            int r = rgba_mem[y * CAKKHU_W + x] & 0xFF;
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
            int idx = y * CAKKHU_W + x;
            zen_u32 center = rgba_mem[idx];
            
            int r_c = center & 0xFF;         // Heat
            int g_c = (center >> 8) & 0xFF;  // Morphology
            int b_c = (center >> 16) & 0xFF; // Acoustic
            int a_c = (center >> 24) & 0xFF; // Radio
            int w_c = w_mem[idx];            // Power

            // [EVO-75] Lưới Wrap-around Torus (O(1) Branchless)
            int y_up   = (y - 1 + CAKKHU_H) % CAKKHU_H;
            int y_down = (y + 1) % CAKKHU_H;
            int x_left = (x - 1 + CAKKHU_W) % CAKKHU_W;
            int x_right= (x + 1) % CAKKHU_W;

            // Tọa độ 8 hướng (Moore Neighborhood)
            int up_idx    = y_up * CAKKHU_W + x;
            int down_idx  = y_down * CAKKHU_W + x;
            int left_idx  = y * CAKKHU_W + x_left;
            int right_idx = y * CAKKHU_W + x_right;
            int ul_idx    = y_up * CAKKHU_W + x_left;
            int ur_idx    = y_up * CAKKHU_W + x_right;
            int dl_idx    = y_down * CAKKHU_W + x_left;
            int dr_idx    = y_down * CAKKHU_W + x_right;

            zen_u32 up = rgba_mem[up_idx];
            zen_u32 down = rgba_mem[down_idx];
            zen_u32 left = rgba_mem[left_idx];
            zen_u32 right = rgba_mem[right_idx];
            zen_u32 ul = rgba_mem[ul_idx];
            zen_u32 ur = rgba_mem[ur_idx];
            zen_u32 dl = rgba_mem[dl_idx];
            zen_u32 dr = rgba_mem[dr_idx];

            // Tách các Kênh của 8 Láng giềng
            int r_sum = (up & 0xFF) + (down & 0xFF) + (left & 0xFF) + (right & 0xFF)
                      + (ul & 0xFF) + (ur & 0xFF) + (dl & 0xFF) + (dr & 0xFF);
            int b_sum = ((up >> 16) & 0xFF) + ((down >> 16) & 0xFF) + ((left >> 16) & 0xFF) + ((right >> 16) & 0xFF)
                      + ((ul >> 16) & 0xFF) + ((ur >> 16) & 0xFF) + ((dl >> 16) & 0xFF) + ((dr >> 16) & 0xFF);
            int w_sum = w_mem[up_idx] + w_mem[down_idx] + w_mem[left_idx] + w_mem[right_idx]
                      + w_mem[ul_idx] + w_mem[ur_idx] + w_mem[dl_idx] + w_mem[dr_idx];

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
            w_buffer[idx] = (zen_u8)(new_w & -(new_w > 0));

            // Đóng gói 4 Kênh vào Màng (RGBA)
            rgba_buffer[idx] = ((zen_u32)new_a << 24) 
                             | ((zen_u32)new_b << 16) 
                             | ((zen_u32)new_g << 8) 
                             | (zen_u32)new_r;
        }
    }

    // ════════════════════════════════════════════════════════════
    // PHA 2: CHỐT TRẠNG THÁI & SACCADIC ADVECTION (COMMIT)
    // ════════════════════════════════════════════════════════════
    for (int y = 0; y < CAKKHU_H; y++) {
        for (int x = 0; x < CAKKHU_W; x++) {
            int idx = y * CAKKHU_W + x;
            
            // Ojas (Kênh R) là Ánh sáng chiếu thẳng từ Thấu kính, KHÔNG BỊ TRÔI!
            zen_u32 new_r = rgba_buffer[idx] & 0xFF;
            
            // G, B, A, W là hệ sinh thái ngập trong Dịch kính -> Trôi theo Advection
            int src_x = (x + flow_x + CAKKHU_W) % CAKKHU_W;
            int src_y = (y + flow_y + CAKKHU_H) % CAKKHU_H;
            int src_idx = src_y * CAKKHU_W + src_x;
            
            zen_u32 trift_center = rgba_buffer[src_idx];
            zen_u32 new_gba = trift_center & 0xFFFFFF00;
            
            rgba_mem[idx] = new_gba | new_r;
            w_mem[idx] = w_buffer[src_idx];
        }
    }
}

#ifdef __cplusplus
}
#endif
