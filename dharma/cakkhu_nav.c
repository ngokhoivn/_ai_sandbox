// @dukkha: Điều hướng mù lòa trong vô minh.
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "dharma/ssot_mmap_bridge.h"
#include "khandha/vijnana/cytoplasm_dich_bao.h"
#include "cakkhu_nadi.h"

extern int indriya_cakkhu_read_ojas_exported(int x, int y, int salt);
extern int indriya_cakkhu_read_phero_exported(int x, int y, int salt);

static int nav_tick_salt = 0;

// §G.3a — CHỈ ĐỌC OJAS MÙ (Không quét, không di chuyển)
int indriya_cakkhu_read_ojas(int cell_idx) {
  unsigned short cx = 0, cy = 0;
  alaya_get_coords(cell_idx, &cx, &cy);
  nav_tick_salt += -(cell_idx == 0);
  int dynamic_salt = cell_idx ^ nav_tick_salt;
  return indriya_cakkhu_read_ojas_exported(cx, cy, dynamic_salt);
}

// §G.3b — NHẬN INTENT TỪ CITTA ĐỂ DI CHUYỂN (INV-EARTH-001)
void kamma_execute_movement(int cell_idx, int amplitude, int internal_force) {
  unsigned short cx = 0, cy = 0;
  alaya_get_coords(cell_idx, &cx, &cy);
  int dynamic_salt = cell_idx ^ nav_tick_salt;
  unsigned short theta = (unsigned short)((nav_tick_salt * 4096) + (cell_idx * 7919));

  // Lấy reserve, gen CHỈ cho tính k_q4 (Radar scan)
  int reserve = (int)alaya_get_reserve(cell_idx);
  int gen = (int)alaya_get_gen(cell_idx);
  int v_q4 = (int)alaya_get_last_step(cell_idx);
  int k_q4 = citta_formula_k_genetic_drag(reserve, v_q4, gen, 2);
  // [EVO-83] Dead Zone Breaker (Symmetry Breaking):
  // Khi k quá lớn (trên 64 ~ hình tròn 8 cánh), sinh vật rơi vào Mode Collapse đứng im.
  // Cần ép k rớt về mốc bất đối xứng (16 ~ 2 cánh) để mọc mũi giáo giả thoát lầy.
  k_q4 = citta_formula_cascade_select(k_q4 > 64, 16, k_q4);
  k_q4 = citta_clamp(k_q4, 16, 2048);

  // ==== RADAR QUÉT ====
  int best_ojas = indriya_cakkhu_read_ojas_exported(cx, cy, dynamic_salt);
  int best_phero = indriya_cakkhu_read_phero_exported(cx, cy, dynamic_salt);
  int o_c = best_ojas;
  int p_c = best_phero;
  int best_ojas_dx = 0, best_ojas_dy = 0;
  int best_phero_dx = 0, best_phero_dy = 0;

  #define ROSE_SCAN_STEPS 8 // [ALGEBRA_CONST]
  uint16_t theta_step = (uint16_t)(65535 / ROSE_SCAN_STEPS); // [ALGEBRA_CONST]
  int scan_dx, scan_dy;
  uint16_t scan_theta = theta;

  #define ROSE_SCAN_ONE do { \
    citta_rose_point(&scan_dx, &scan_dy, scan_theta, k_q4, amplitude); \
    int sx = (int)cx + scan_dx; \
    int sy = (int)cy + scan_dy; \
    sx = citta_formula_coord_clamp(sx, CAKKHU_W); \
    sy = citta_formula_coord_clamp(sy, CAKKHU_H); \
    int s_ojas = indriya_cakkhu_read_ojas_exported(sx, sy, dynamic_salt); \
    int is_b_ojas = (s_ojas > best_ojas); \
    best_ojas = citta_formula_cascade_select(is_b_ojas, s_ojas, best_ojas); \
    best_ojas_dx = citta_formula_cascade_select(is_b_ojas, scan_dx, best_ojas_dx); \
    best_ojas_dy = citta_formula_cascade_select(is_b_ojas, scan_dy, best_ojas_dy); \
    int s_phero = indriya_cakkhu_read_phero_exported(sx, sy, dynamic_salt); \
    int is_b_phero = (s_phero > best_phero); \
    best_phero = citta_formula_cascade_select(is_b_phero, s_phero, best_phero); \
    best_phero_dx = citta_formula_cascade_select(is_b_phero, scan_dx, best_phero_dx); \
    best_phero_dy = citta_formula_cascade_select(is_b_phero, scan_dy, best_phero_dy); \
    scan_theta += theta_step; \
  } while(0)

  #define CARDINAL_SCAN_ONE do { \
    scan_dx = (int32_t)((((int64_t)amplitude * (int64_t)citta_q16_sin_fast(scan_theta + 16384)) + 32768) >> 16); \
    scan_dy = (int32_t)((((int64_t)amplitude * (int64_t)citta_q16_sin_fast(scan_theta)) + 32768) >> 16); \
    int sx = (int)cx + scan_dx; \
    int sy = (int)cy + scan_dy; \
    sx = citta_formula_coord_clamp(sx, CAKKHU_W); \
    sy = citta_formula_coord_clamp(sy, CAKKHU_H); \
    int s_ojas = indriya_cakkhu_read_ojas_exported(sx, sy, dynamic_salt); \
    int is_b_ojas = (s_ojas > best_ojas); \
    best_ojas = citta_formula_cascade_select(is_b_ojas, s_ojas, best_ojas); \
    best_ojas_dx = citta_formula_cascade_select(is_b_ojas, scan_dx, best_ojas_dx); \
    best_ojas_dy = citta_formula_cascade_select(is_b_ojas, scan_dy, best_ojas_dy); \
    int s_phero = indriya_cakkhu_read_phero_exported(sx, sy, dynamic_salt); \
    int is_b_phero = (s_phero > best_phero); \
    best_phero = citta_formula_cascade_select(is_b_phero, s_phero, best_phero); \
    best_phero_dx = citta_formula_cascade_select(is_b_phero, scan_dx, best_phero_dx); \
    best_phero_dy = citta_formula_cascade_select(is_b_phero, scan_dy, best_phero_dy); \
    scan_theta += 16384; \
  } while(0)

  // 8 điểm quét Rose Curve
  ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE;
  ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE;
  
  // 4 điểm quét Cardinal (Tránh Blind Wedge Collapse)
  scan_theta = theta;
  CARDINAL_SCAN_ONE; CARDINAL_SCAN_ONE; CARDINAL_SCAN_ONE; CARDINAL_SCAN_ONE;

  #undef ROSE_SCAN_ONE
  #undef CARDINAL_SCAN_ONE
  #undef ROSE_SCAN_STEPS

  // ==== CHỌN HƯỚNG ====
  int no_ojas_diff = (best_ojas == o_c);
  int completely_lost = no_ojas_diff & (best_phero == p_c);

  int final_dx = citta_formula_cascade_select(no_ojas_diff, best_phero_dx, best_ojas_dx);
  int final_dy = citta_formula_cascade_select(no_ojas_diff, best_phero_dy, best_ojas_dy);

  int default_dx = (int32_t)((((int64_t)amplitude * (int64_t)citta_q16_sin_fast(theta + 16384)) + 32768) >> 16);
  int default_dy = (int32_t)((((int64_t)amplitude * (int64_t)citta_q16_sin_fast(theta)) + 32768) >> 16);
  final_dx = citta_formula_cascade_select(completely_lost, default_dx, final_dx);
  final_dy = citta_formula_cascade_select(completely_lost, default_dy, final_dy);

  int dx = citta_sign(final_dx);
  int dy = citta_sign(final_dy);

  // ==== NGOẠI LỰC ====
  int diff = best_ojas - o_c;
  
  // [EVO-49 #45] Gradient Force (SSOT)
  int f_gradient = citta_formula_gradient_force(diff, OJAS_FORCE_SHIFT);
  
  // [EVO-49 #46] Scent Thrust (SSOT)
  int f_scent = citta_formula_scent_thrust(p_c, 31 /*SCENT_INTEN_MASK*/, 3 /*SCENT_SCALED_SHIFT*/, 255 /*SCENT_THRUST_MAX*/, PHERO_FORCE_SHIFT);

  // [EVO-66 #47] Heat Agitation (SSOT)
  int f_heat_agitation = citta_formula_heat_agitation(o_c, HEAT_AGITATION_SHIFT);
  
  int radius = (int)alaya_get_radius(cell_idx);
  int size_drag = radius << SIZE_DRAG_SHIFT;

  int thrust = citta_formula_movement_thrust(internal_force, f_gradient, f_scent, f_heat_agitation);
  v_q4 = citta_formula_acceleration_q4(thrust, v_q4, size_drag);
  
  int step = v_q4 >> 4;
  step = citta_formula_ensure_min_step(step, 1);
  
  dx = dx * step;
  dy = dy * step;

  int nx = (int)cx + dx;
  int ny = (int)cy + dy;
  nx = citta_formula_coord_clamp(nx, CAKKHU_W);
  ny = citta_formula_coord_clamp(ny, CAKKHU_H);

  alaya_update_position(cell_idx, nx, ny, v_q4);

  // [EVO-77 §5, §9] Field-Based Differential Drive Mixer with Bounded Instability
  int32_t throttle = (v_q4 * dy); 
  int32_t yaw = (v_q4 * dx);
  
  // Normalization O(1) để giữ hình thái Vector (Không bị bẹp gí ở Max)
  int32_t abs_t = citta_abs(throttle);
  int32_t abs_y = citta_abs(yaw);
  int32_t max_mag = citta_max(abs_t, abs_y);
  // Cấm IF/ELSE, dùng Masking cho max_mag > 1
  int32_t gt_1 = -(max_mag > 1);
  max_mag = (max_mag & gt_1) | (1 & ~gt_1);
  
  // Scale về ngưỡng an toàn [0..127]
  throttle = (throttle * 127) / max_mag;
  yaw = (yaw * 127) / max_mag;

  int32_t motor_l = throttle + yaw;
  int32_t motor_r = throttle - yaw;
  
  // Deadband Cơ Học (Kháng quán tính tĩnh): Lực < 20 thì không đủ thắng ma sát bánh răng
  int32_t abs_l = citta_abs(motor_l);
  int32_t abs_r = citta_abs(motor_r);
  int32_t is_l_move = -(abs_l > 20);
  int32_t is_r_move = -(abs_r > 20);
  motor_l = motor_l & is_l_move; 
  motor_r = motor_r & is_r_move;
  
  // Bắn ra UART (Scale ngược lên uint8_t 0-255 với Center=128)
  kamma_motor_emit(motor_l + 128, motor_r + 128);

}

#ifdef __cplusplus
}
#endif
