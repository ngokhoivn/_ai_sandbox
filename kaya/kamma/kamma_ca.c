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
        int is_queen = kaya_alaya_is_queen(i);
        
        int radius = (int)kaya_alaya_get_radius(i);  // [EVO-11 §FOSSIL]
        int queen_mask = -(is_queen >= 2);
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
                pixel[MEMBRANE_B_PHERO] = citta_select(queen_mask, 255, pixel[MEMBRANE_B_PHERO]);  // Queen (Kênh B)
                pixel[MEMBRANE_G_HURT] = citta_select(hurt_mask, 255, pixel[MEMBRANE_G_HURT]);   // Hurt (Kênh G)
            }
        }
    }
}

// [EVO-46 §8.3] Parabol Decay LUT: f(x) = x - isqrt(x)
static const zen_u8 DECAY_LUT[256] = {
    0, 0, 0, 0, 2, 2, 3, 4, 5, 6, 6, 7, 8, 9, 10, 11, 12, 12, 13, 14, 15, 16, 17, 18, 19, 20, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240
};

// §h.2 — VẬT LÝ MÔI TRƯỜNG (CA + Decay)
void kaya_kamma_water_step();

// [EVO-46 §8.3] Pure C++ Cellular Automata (Diffusion & Parabol Decay)
void kaya_kamma_ca_step() {
    long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
    
    static zen_u32 buffer[CAKKHU_W * CAKKHU_H];
    
    // Nếu mmap chưa sẵn sàng, trỏ thẳng vào buffer nội bộ để múa rỗng (Branchless)
    zen_u32* mem32 = (zen_u32*)(((long)g_membrane_map & valid_mem) | ((long)buffer & ~valid_mem));
    
    for (int y = 1; y < CAKKHU_H - 1; y++) {
        for (int x = 1; x < CAKKHU_W - 1; x++) {
            int idx = y * CAKKHU_W + x;
            zen_u32 c = mem32[idx];
            zen_u32 u = mem32[idx - CAKKHU_W];
            zen_u32 d = mem32[idx + CAKKHU_W];
            zen_u32 l = mem32[idx - 1];
            zen_u32 r = mem32[idx + 1];
            
            zen_u32 rb_sum = (u & 0x00FF00FF) + (d & 0x00FF00FF) + (l & 0x00FF00FF) + (r & 0x00FF00FF);
            zen_u32 ga_sum = ((u >> 8) & 0x00FF00FF) + ((d >> 8) & 0x00FF00FF) + ((l >> 8) & 0x00FF00FF) + ((r >> 8) & 0x00FF00FF);
            
            // [Sửa lỗi Q8] Bảo toàn năng lượng: Mỗi hàng xóm chỉ cho 1/16 năng lượng của nó
            // [GA-001] Discrete Diffusion Contraction. k = 3/4 < 1. Mapping F(c) = c*3/4 + n*1/4.
            // Chênh lệch bị nén lại sau mỗi vòng -> Đảm bảo hội tụ không dao động vĩnh viễn
            zen_u32 rb_in = (rb_sum >> 4) & 0x00FF00FF;
            zen_u32 ga_in = (ga_sum >> 4) & 0x00FF00FF;
            
            zen_u32 c_rb = c & 0x00FF00FF;
            zen_u32 c_ga = (c >> 8) & 0x00FF00FF;
            zen_u32 c_34_rb = c_rb - ((c_rb >> 2) & 0x00FF00FF);
            zen_u32 c_34_ga = c_ga - ((c_ga >> 2) & 0x00FF00FF);
            
            zen_u32 final_rb = (c_34_rb + rb_in) & 0x00FF00FF;
            zen_u32 final_ga = (c_34_ga + ga_in) & 0x00FF00FF;
            
            zen_u32 mixed = final_rb | (final_ga << 8);
            
            // [EVO-12 §FOSSIL] Bypass kênh R (Ojas) khỏi CA Step. Ojas là Ground Truth, không khuếch tán, không bốc hơi.
            zen_u8 ch0 = c & 0xFF;  // Lấy nguyên bản từ Center

            zen_u8 ch1 = DECAY_LUT[(mixed >>  8) & 0xFF];
            zen_u8 ch2 = DECAY_LUT[(mixed >> 16) & 0xFF];
            zen_u8 ch3 = DECAY_LUT[(mixed >> 24) & 0xFF];
            
            buffer[idx] = (zen_u32)ch0 | ((zen_u32)ch1 << 8) | ((zen_u32)ch2 << 16) | ((zen_u32)ch3 << 24);
        }
    }
    
    for (int y = 1; y < CAKKHU_H - 1; y++) {
        int row_start = y * CAKKHU_W + 1;
        int row_len = CAKKHU_W - 2;
        for (int k = 0; k < row_len; k++) {
            mem32[row_start + k] = buffer[row_start + k];
        }
    }
    
    // [INV-EARTH-071] Đã xóa toàn bộ Ghost Gravity memset ở viền. Viền Grid hoàn toàn rỗng.
    
    // Gọi Hệ Tuần Hoàn Nước (Aquifer)
    kaya_kamma_water_step();
}

// Bể chứa Hơi Nước (Mây) toàn cục
static int g_cloud_reserve = 0;

// [EVO-66 §Phase A] Fluid Advection: Nước chảy theo trọng lực, rửa độc
void kaya_kamma_water_step() {
    long valid_w = -(((long)g_water_map != -1) & ((long)g_water_map != 0));
    long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));

    static zen_u8 w_buffer[CAKKHU_W * CAKKHU_H];
    static zen_u8 dummy_w[CAKKHU_W * CAKKHU_H];
    static zen_u32 dummy_rgba[CAKKHU_W * CAKKHU_H];

    zen_u8* w_mem = (zen_u8*)(((long)g_water_map & valid_w) | ((long)dummy_w & ~valid_w));
    zen_u32* rgba_mem = (zen_u32*)(((long)g_membrane_map & valid_mem) | ((long)dummy_rgba & ~valid_mem));

    memset(w_buffer, 0, CAKKHU_W * CAKKHU_H);

    for (int y = 0; y < CAKKHU_H - 1; y++) {
        int shadow_ray = 0;
        int ojas_spill_prev = 0;
        for (int x = 1; x < CAKKHU_W - 1; x++) {
            int idx = y * CAKKHU_W + x;
            zen_u8 water = w_mem[idx];
            
            int has_water_mask = -(water > 0);

            // Tọa độ 3 ô bên dưới
            int d_idx = idx + CAKKHU_W;
            int dl_idx = d_idx - 1;
            int dr_idx = d_idx + 1;

            zen_u8 d_ojas = rgba_mem[d_idx] & 0xFF; // Kênh R (Ojas/Thức ăn cản dòng)
            zen_u8 dl_ojas = rgba_mem[dl_idx] & 0xFF;
            zen_u8 dr_ojas = rgba_mem[dr_idx] & 0xFF;

            // Vật cản tĩnh: Ojas > 100 thì nước không chảy qua được
            int can_go_down = -(d_ojas < 100);
            int can_go_dl = -(dl_ojas < 100);
            int can_go_dr = -(dr_ojas < 100);

            // Branchless Advection Logic (Down -> DownLeft -> DownRight -> Stay)
            int flow_amt = water >> 1; // 50% nước chảy mỗi nhịp
            int remain_amt = water - flow_amt;

            int go_down = (flow_amt & can_go_down) & has_water_mask;
            int go_dl = (flow_amt & ~can_go_down & can_go_dl) & has_water_mask;
            int go_dr = (flow_amt & ~can_go_down & ~can_go_dl & can_go_dr) & has_water_mask;
            int stay = (remain_amt + (flow_amt & ~can_go_down & ~can_go_dl & ~can_go_dr)) & has_water_mask;

            // Cập nhật buffer (Kẹp Clamp 255 branchless)
            int sum_d = w_buffer[d_idx] + go_down;
            w_buffer[d_idx] = (zen_u8)((sum_d | -(sum_d > 255)) & 0xFF);

            int sum_dl = w_buffer[dl_idx] + go_dl;
            w_buffer[dl_idx] = (zen_u8)((sum_dl | -(sum_dl > 255)) & 0xFF);

            int sum_dr = w_buffer[dr_idx] + go_dr;
            w_buffer[dr_idx] = (zen_u8)((sum_dr | -(sum_dr > 255)) & 0xFF);

            int sum_stay = w_buffer[idx] + stay;
            w_buffer[idx] = (zen_u8)((sum_stay | -(sum_stay > 255)) & 0xFF);

            // ════════════════════════════════════════════════════════════
            // [EVO-66 Phase B] DÒNG SUỐI PHÂN HỦY (Aquifer Decomposition)
            // G5: Rửa độc Kênh B. G3: Xúc tác W+G→R. G10: Xác→Ojas.
            // Axiom: A33 (branchless), INV-CORE-127 (bảo toàn), INV-CORE-129
            // ════════════════════════════════════════════════════════════

            // [G5] Khử độc: Nước rửa Kênh B (Mùi hoảng loạn / Queen pheromone)
            int b_phero = (rgba_mem[idx] >> 16) & 0xFF;
            int wash_mask = -(water > WATER_DETOX_THRESHOLD);
            int wash_amt = (water >> WATER_DETOX_SHIFT) & wash_mask;
            int new_b = b_phero - wash_amt;
            new_b = new_b & -(new_b > 0); // Clamp >= 0

            // [G3 + G10] Phân hủy Kênh G (Rác + Xác kiến → Ojas)
            // Kênh G chứa cả Phân (metabolism) lẫn Xác (death_scent)
            int g_necro = (rgba_mem[idx] >> 8) & 0xFF;
            int water_catalyst = (water >> WATER_CATALYST_SHIFT) & wash_mask;
            int g_decomp = citta_min(water_catalyst, g_necro);
            int new_g = g_necro - g_decomp;

            // [GA-002] Unconditional Sink: Phân hủy khô chạy MỌI TICK
            // Bằng chứng vật lý loại bỏ Limit Cycle (Conway Game of Life oscillation)
            int dry_decomp = g_necro >> NECRO_DECAY_SHIFT;
            int dry_actual = citta_min(dry_decomp, new_g);
            new_g = new_g - dry_actual;

            // Tuần hoàn Ojas: Rác/Xác phân hủy → Cỏ tươi mọc lại
            int ojas_gain = g_decomp + dry_actual;

            // ════════════════════════════════════════════════════════════
            // [EVO-69] PHA 3: CÂY MẸ (Mother Tree - Fruiting Body)
            // ════════════════════════════════════════════════════════════
            int g_overflow = -(new_g > TREE_G_THRESHOLD);
            int cur_w = w_buffer[idx];
            int has_aquifer = -(cur_w > TREE_WATER_MIN);
            int is_tree = g_overflow & has_aquifer;
            
            // Cây hút mạnh G và biến thành Ojas
            int tree_decomp = (new_g >> TREE_DECOMP_SHIFT) & is_tree;
            new_g -= tree_decomp;
            ojas_gain += tree_decomp;
            
            // Cây hút Mạch ngầm (Water)
            int tree_water_cost = (TREE_WATER_DRINK) & is_tree;
            
            // Rễ dò nước (Hydrotropism): Hút thêm Ojas nếu quanh đó ẩm
            int safe_y = -(y > 0);
            int safe_x = -(x > 1); // x đã bắt đầu từ 1
            int n_up = w_buffer[idx - (CAKKHU_W & safe_y)];
            int n_left = w_buffer[idx - (1 & safe_x)];
            int neighbor_water = (n_up + w_buffer[idx+1] + w_buffer[idx+CAKKHU_W] + n_left) >> 2;
            int raw_root_boost = (neighbor_water >> TREE_ROOT_SHIFT) & is_tree;
            
            // [GA-003] Saturation Anti-Bloom (Contraction Mapping k <= 15/16)
            // Mật độ Ojas càng cao -> Penalty càng tăng.
            // Eigenvalue < 0 tại bão hòa (Đảm bảo Local Bloom tự tắt)
            int current_ojas = (rgba_mem[idx] & 0xFF) + ojas_spill_prev;
            int ojas_density_penalty = current_ojas >> 4; // Nếu ojas=255 -> trừ 15
            int root_boost = raw_root_boost - ojas_density_penalty;
            root_boost = root_boost & -(root_boost > 0); // Clamp >= 0
            
            ojas_gain += root_boost;

            // ════════════════════════════════════════════════════════════
            // [KỲ QUAN 16] ĐẠI SỐ ĐỐNG CÁT (Allometry - Tán cây vươn ngang)
            // ════════════════════════════════════════════════════════════
            int new_ojas_raw = current_ojas + ojas_gain;
            int right_neighbor_ojas = rgba_mem[idx + 1] & 0xFF;
            
            // Khuếch tán Ojas sang phải (Shift = 2 -> Alpha = 25%)
            int spill_curr = citta_diffusion(new_ojas_raw, right_neighbor_ojas, 2);
            int new_ojas = new_ojas_raw - spill_curr;
            new_ojas = (new_ojas | -(new_ojas > 255)) & 0xFF; // Clamp 255
            ojas_spill_prev = spill_curr; // Lan sang ô x+1

            // ════════════════════════════════════════════════════════════
            // [EVO-69] PHA 1: BỐC HƠI ĐỘNG (Dynamic Evaporation)
            // ════════════════════════════════════════════════════════════
            // Tia bóng râm (Shadow Ray) quét dọc trục X (Khuếch tán bóng mát)
            int current_shade = citta_max(new_ojas, shadow_ray);
            int shade = current_shade >> SHADE_SHIFT;
            
            // Suy hao bóng râm (Max 255, giảm SHADOW_DECAY mỗi pixel)
            shadow_ray = current_shade - SHADOW_DECAY;
            shadow_ray = shadow_ray & -(shadow_ray > 0); // Clamp >= 0

            int dynamic_evap = SOLAR_EVAP_BASE - shade;
            dynamic_evap = dynamic_evap & -(dynamic_evap > 0); // Clamp >= 0

            int water_cost = (wash_amt + g_decomp + tree_water_cost) >> 1;
            int nxt_w = cur_w - water_cost - dynamic_evap;
            w_buffer[idx] = (zen_u8)(nxt_w & -(nxt_w > 0));

            // Tích tụ hơi nước vào Mây (Cộng dồn vào biến toàn cục)
            // LƯU Ý: Phải cộng lượng BỐC HƠI THỰC TẾ (không quá số nước đang có)
            int actual_evap = citta_min(dynamic_evap, cur_w - water_cost);
            actual_evap = actual_evap & -(actual_evap > 0);
            
            g_cloud_reserve += actual_evap;
            int cloud_cap = CLOUD_CAP; // Kẹp cứng từ SSOT — mây không thể tích vô hạn
            g_cloud_reserve = citta_min(g_cloud_reserve, cloud_cap);

            // [EVO-69 Phase 1] Cỏ chịu nhiệt tỉ lệ với mức bốc hơi (nắng gắt = cỏ cháy nhanh)
            int solar_burn = (dynamic_evap >> 2) & -(w_buffer[idx] == 0);
            new_ojas = new_ojas - solar_burn;
            new_ojas = new_ojas & -(new_ojas > 0); // Clamp >= 0

            // Kẹp Ojas không vượt quá 255
            new_ojas = new_ojas | -(new_ojas > 255);
            new_ojas = new_ojas & 0xFF;

            // Ghi ngược 3 kênh R,G,B (giữ nguyên A)
            rgba_mem[idx] = ((zen_u32)(rgba_mem[idx] & 0xFF000000))
                          | ((zen_u32)new_b << 16)
                          | ((zen_u32)new_g << 8)
                          | (zen_u32)new_ojas;
        }
    }

    // ════════════════════════════════════════════════════════════
    // [EVO-69] PHA 2: ĐỔ MƯA KHI MÂY ĐẦY (Rainfall)
    // ════════════════════════════════════════════════════════════
    int do_rain = -(g_cloud_reserve > CLOUD_RAIN_THRESHOLD);
    int rain_amount = (g_cloud_reserve >> RAIN_SHIFT) & do_rain;
    g_cloud_reserve -= rain_amount & do_rain;

    // ════════════════════════════════════════════════════════════
    // [EVO-69] PHA 5: BIỂN CẢ (Ocean Edges - Ectoplasm)
    // ════════════════════════════════════════════════════════════
    // Quét lại bản đồ để:
    // 1. Phun mưa xuống vùng khô nóng (w_buffer == 0)
    // 2. Ép nước tại 4 viền thành biển (255)
    // 3. Phân hủy toàn bộ Xác/Phân trôi ra biển (Cytoproct)
    
    int cloud_prev = g_cloud_reserve;
    for (int y = 0; y < CAKKHU_H; y++) {
        for (int x = 0; x < CAKKHU_W; x++) {
            int idx = y * CAKKHU_W + x;
            
            // Xử lý Biển (Continuous Field)
            zen_u32 pixel = rgba_mem[idx];
            int r_val = pixel & 0xFF;

            // [INV-EARTH-071] Trường Liên Tục (Continuous Topology Field)
            // ocean_factor = min(|R - OCEAN_PIVOT| * 2, 255)
            int diff = r_val - OCEAN_PIVOT;
            int abs_mask = diff >> 31;
            int abs_diff = (diff ^ abs_mask) - abs_mask;
            int ocean_factor = citta_min(abs_diff << 1, 255);

            // Bốc hơi liên tục (không còn nhảy bậc)
            int ocean_evap = (ocean_factor * SOLAR_EVAP_BASE) >> 8;
            g_cloud_reserve += ocean_evap;
            
            // Xử lý Mưa Mù (Stochastic Rain — KHÔNG CÓ CHÚA TRỜI)
            int pseudo_rand = ((x * 197) + (y * 223) + g_cloud_reserve) & 0xFF;
            // Mưa ưu tiên rơi vào đất liền (ocean_factor thấp)
            int is_raining_here = -(pseudo_rand < 64) & -(ocean_factor < 128);
            int rain_drop = (rain_amount >> RAIN_SPREAD_SHIFT) & is_raining_here;
            int nxt_w = w_buffer[idx] + rain_drop;
            w_buffer[idx] = (zen_u8)((nxt_w | -(nxt_w > 255)) & 0xFF);
            
            // Mực nước liên tục (Soft Water Level)
            // Hòa trộn: w = w_natural + (OCEAN_LEVEL - w_natural) * ocean_factor / 256
            int w_natural = w_buffer[idx];
            int w_target = OCEAN_WATER_LEVEL;
            int w_blend = w_natural + (((w_target - w_natural) * ocean_factor) >> 8);
            w_buffer[idx] = (zen_u8)(citta_clamp(w_blend, 0, 255));

            // Cytoproct: Tảo Đỏ / Khuẩn Đại Dương tiêu hóa Rác (Kênh B)
            int g_val = (pixel >> 8) & 0xFF;
            int b_val = (pixel >> 16) & 0xFF;

            // Tảo biển sinh sôi tỉ lệ với ocean_factor
            int ocean_decomp = (g_val * ocean_factor) >> 9;  // (g * of) / 512
            int oc_new_g = g_val - ocean_decomp;
            
            // Hệ quả: Tảo Biển sinh sôi (B tăng)
            int new_b_raw = b_val + ocean_decomp;
            // Tảo cũng bị giới hạn vòng đời
            int algae_decay = (new_b_raw * ocean_factor) >> 11; 
            int final_b = new_b_raw - algae_decay;

            // Ojas trên biển sâu bị diệt tỉ lệ (không còn AND cứng)
            int ojas_suppress = (r_val * ocean_factor) >> 8;
            int final_r = r_val - ojas_suppress;
            final_r = final_r & -(final_r > 0); // Clamp >= 0
            
            rgba_mem[idx] = (pixel & 0xFF000000) | ((zen_u32)((final_b | -(final_b > 255)) & 0xFF) << 16) | ((zen_u32)oc_new_g << 8) | (zen_u32)final_r;
        }
    }

    // [INV-EARTH-071] Blink Damping (Rate Limiter toàn cục)
    int cloud_delta = g_cloud_reserve - cloud_prev;
    int clamped_delta = citta_min(cloud_delta, CLOUD_RATE_LIMIT);
    clamped_delta = citta_max(clamped_delta, -CLOUD_RATE_LIMIT);
    g_cloud_reserve = cloud_prev + clamped_delta;

    // Copy lại vào MMAP
    for (int i = 0; i < CAKKHU_W * CAKKHU_H; i++) {
        w_mem[i] = w_buffer[i];
    }
}

#ifdef __cplusplus
}
#endif
