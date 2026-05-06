// @dukkha: Điều hướng mù lòa trong vô minh.
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "kaya/kaya_mmap_bridge.h"
#include "kaya/alaya/cytoplasm_dich_bao.h"

extern int kaya_cakkhu_read_ojas_exported(int x, int y, int salt);
extern int kaya_cakkhu_read_phero_exported(int x, int y, int salt);

// §G.3 — NÃO (Cascade Navigation) — Điều hướng đa tầng Ojas → Phero → Jitter
int kaya_cakkhu_read(int cell_idx) {

  int ret_ojas = 0;
  unsigned short cx = 0, cy = 0;
  kaya_alaya_get_coords(cell_idx, &cx, &cy);

  static int tick_salt = 0;
  tick_salt += -(cell_idx == 0);  // [EVO-49] Toan hoc SSOT
  int dynamic_salt = cell_idx ^ tick_salt;

  // ================================================================
  // [EVO-51] ROSE RADAR — Quét k cánh trên trường Ojas & Pheromone
  // Cánh Bướm quét k hướng trên membrane, chọn hướng có Ojas cao nhất.
  // Nếu Ojas bằng nhau, chọn Pheromone cao nhất (Cascade A53).
  // k được tính tự động từ reserve/velocity (EVO-50 §3.3)
  // ================================================================

  // Lấy trạng thái nội tại từ Lõi
  int reserve = (int)kaya_alaya_get_reserve(cell_idx);
  int tension = (int)kaya_alaya_get_tension(cell_idx);
  int scar = (int)kaya_alaya_get_scar(cell_idx);
  int gen = (int)kaya_alaya_get_gen(cell_idx);

  // [EVO-51 §8.2] Phase Angle θ — nhịp đập cánh, tăng mỗi tick
  // Thay vì static phase_counter bị ảnh hưởng bởi active_cells (gây lỗi Diode trôi dạt)
  // Ta dùng tick_salt để đồng bộ vòng quay vũ trụ: 1 vòng = 16 ticks (4096 * 16 = 65536)
  unsigned short theta = (unsigned short)((tick_salt * 4096) + (cell_idx * 7919));

  // Biên độ cánh suy giảm theo Tension và Scar (EVO-51 §8.2: bướm già/sẹo đập yếu)
  int amplitude = citta_formula_wing_amplitude(reserve, tension, scar, 255, 8, 22); // [BYPASS_MAGIC] base=8px, shift=22
  // [EVO-63 Round 10] Minimum Radar: (4 * 32768) >> 16 = 2 → kiến luôn quét được ít nhất 2px
  // Ngăn chặn Mù Tuyệt Đối khi reserve=0 (amplitude=1 → scan=0 → đứng im vĩnh viễn)
  amplitude = citta_formula_cascade_select(-(amplitude < 4), 4, amplitude); // [BYPASS_MAGIC]

  // Tính số cánh k_q4 với Genetic Drag
  int v_q4 = (int)kaya_alaya_get_last_step(cell_idx);
  int k_q4 = citta_formula_k_genetic_drag(reserve, v_q4, gen, 2); // [BYPASS_MAGIC] genetic_drag_shift=2
  k_q4 = citta_clamp(k_q4, 16, 2048); // [BYPASS_MAGIC] [1..128] cánh

  // Giá trị tại chỗ (Tâm radar)
  int best_ojas = kaya_cakkhu_read_ojas_exported(cx, cy, dynamic_salt);
  int best_phero = kaya_cakkhu_read_phero_exported(cx, cy, dynamic_salt);
  int o_c = best_ojas;
  int p_c = best_phero;

  int best_ojas_dx = 0, best_ojas_dy = 0;
  int best_phero_dx = 0, best_phero_dy = 0;

  // Quét 2k cánh (Unroll cố định 8 bước quét tối đa)
  // Đọc CẢ Ojas và Pheromone tại mũi cánh
  #define ROSE_SCAN_STEPS 8 // [BYPASS_MAGIC]
  uint16_t theta_step = (uint16_t)(65535 / ROSE_SCAN_STEPS); // [BYPASS_MAGIC]
  int scan_dx, scan_dy;
  uint16_t scan_theta = theta;

  #define ROSE_SCAN_ONE do { \
    scan_dx = (int32_t)((((int64_t)amplitude * (int64_t)citta_q16_sin_fast(scan_theta + 16384)) + 32768) >> 16); \
    scan_dy = (int32_t)((((int64_t)amplitude * (int64_t)citta_q16_sin_fast(scan_theta)) + 32768) >> 16); \
    int sx = (int)cx + scan_dx; \
    int sy = (int)cy + scan_dy; \
    sx = citta_formula_coord_clamp(sx, CAKKHU_W); \
    sy = citta_formula_coord_clamp(sy, CAKKHU_H); \
    int s_ojas = kaya_cakkhu_read_ojas_exported(sx, sy, dynamic_salt); \
    int is_b_ojas = (s_ojas > best_ojas); \
    best_ojas = citta_formula_cascade_select(is_b_ojas, s_ojas, best_ojas); \
    best_ojas_dx = citta_formula_cascade_select(is_b_ojas, scan_dx, best_ojas_dx); \
    best_ojas_dy = citta_formula_cascade_select(is_b_ojas, scan_dy, best_ojas_dy); \
    int s_phero = kaya_cakkhu_read_phero_exported(sx, sy, dynamic_salt); \
    int is_b_phero = (s_phero > best_phero); \
    best_phero = citta_formula_cascade_select(is_b_phero, s_phero, best_phero); \
    best_phero_dx = citta_formula_cascade_select(is_b_phero, scan_dx, best_phero_dx); \
    best_phero_dy = citta_formula_cascade_select(is_b_phero, scan_dy, best_phero_dy); \
    scan_theta += theta_step; \
  } while(0)

  ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE;
  ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE; ROSE_SCAN_ONE;
  #undef ROSE_SCAN_ONE
  #undef ROSE_SCAN_STEPS

  int no_ojas_diff = (best_ojas == o_c);
  int completely_lost = no_ojas_diff & (best_phero == p_c);

  // [EVO-49 #53] Cascade Navigation Select: Pheromone dẫn đường nếu mù Ojas
  int final_dx = citta_formula_cascade_select(no_ojas_diff, best_phero_dx, best_ojas_dx);
  int final_dy = citta_formula_cascade_select(no_ojas_diff, best_phero_dy, best_ojas_dy);

  // [EVO-63 Round 11] THETA FALLBACK (Thay thế Jitter)
  // Khi mù hoàn toàn, đi theo hướng của cánh hiện tại (Quỹ đạo tròn đều)
  // Phải cộng 32768 để Rounding Đối Xứng (chống bias trôi dạt vô cực về góc Trái-Trên)
  int default_dx = (int32_t)((((int64_t)amplitude * (int64_t)citta_q16_sin_fast(theta + 16384)) + 32768) >> 16);
  int default_dy = (int32_t)((((int64_t)amplitude * (int64_t)citta_q16_sin_fast(theta)) + 32768) >> 16);
  final_dx = citta_formula_cascade_select(completely_lost, default_dx, final_dx);
  final_dy = citta_formula_cascade_select(completely_lost, default_dy, final_dy);

  // Chuẩn hóa hướng đi về {-1, 0, +1}
  int dx = citta_sign(final_dx);
  int dy = citta_sign(final_dy);

  int local_d = kaya_alaya_get_density((int)cx, (int)cy);
  
  // [EVO-63] Tính Lực Trốn Chạy & Di Cư
  int flight_boost = citta_formula_panic_flight(1, tension, 255, 5 /*PANIC_FLIGHT_SHIFT*/);
  // [EVO-64 Round 32] Phanh Gấp (Brake): Nếu đang ăn (o_c > 0), triệt tiêu sự hoảng loạn bỏ chạy
  int is_feeding = -(o_c > 0);
  flight_boost = citta_formula_cascade_select(is_feeding, 1, flight_boost);
  int mig_boost = citta_formula_migration_pressure(reserve, local_d, 3 /*DENSITY_RESISTANCE_SHIFT*/, 3 /*MIGRATION_BOOST*/);
  int sin_speed = amplitude >> 2;

  // [EVO-49 #51] Dồn Nội Lực
  int internal_force = flight_boost + (sin_speed << 1) + (mig_boost << 1);

  // Áp dụng cản trở sinh học
  internal_force = citta_formula_senility_drag(gen, internal_force, SENILITY_DRAG_SHIFT);
  internal_force = citta_formula_scar_cripple(scar, internal_force, SCAR_CRIPPLE_SHIFT);
  
  // Kích thước cản trở vật lý
  int radius = (int)kaya_alaya_get_radius(cell_idx);
  internal_force = citta_formula_viscous_size_drag(radius, internal_force, 6 /*DRAWER_COUNT*/, 1);

  int diff = best_ojas - o_c;
  
  // [EVO-49 #45] Gradient Force (SSOT)
  int f_gradient = citta_formula_gradient_force(diff, OJAS_FORCE_SHIFT);
  
  // Ngoại Lực 2: Kích thích mùi Pheromone đồng loại
  int phero_val = p_c;
  // [EVO-49 #46] Scent Thrust (SSOT)
  int f_scent = citta_formula_scent_thrust(phero_val, 31 /*SCENT_INTEN_MASK*/, 3 /*SCENT_SCALED_SHIFT*/, 255 /*SCENT_THRUST_MAX*/, PHERO_FORCE_SHIFT);

  // Ngoại Lực 3: Hưng phấn / Ngộ Độc do Ojas tại chỗ đứng
  // [EVO-49 #47] Ojas Excitement (SSOT)
  int f_ojas_scent = citta_formula_ojas_excitement(o_c, OJAS_SCENT_SHIFT);
  
  // [EVO-57 §FOSSIL] Động Lực Học Hạt Bụi: Xóa lồng MAX_STEP_Q4. Size Drag is now applied directly as viscous friction, no speed cap
  radius = (int)kaya_alaya_get_radius(cell_idx);
  int size_drag = radius << SIZE_DRAG_SHIFT;

  // [EVO-49 #51] Movement Thrust (SSOT — Dồn kênh Nội + Ngoại Lực)
  int thrust = citta_formula_movement_thrust(internal_force, f_gradient, f_scent, f_ojas_scent);
  v_q4 = citta_formula_acceleration_q4(thrust, v_q4, size_drag);
  
  int step = v_q4 >> 4;
  // [EVO-49 #52] Ensure Minimum Step (SSOT)
  step = citta_formula_ensure_min_step(step, 1);
  
  // Nhân hướng với biên độ bước đi
  dx = dx * step;
  dy = dy * step;

  int nx = (int)cx + dx;
  int ny = (int)cy + dy;
  // [EVO-49 #49] Coordinate Clamp (SSOT — A54 Boundary Void)
  nx = citta_formula_coord_clamp(nx, CAKKHU_W);
  ny = citta_formula_coord_clamp(ny, CAKKHU_H);

  kaya_alaya_update_position(cell_idx, nx, ny, v_q4);

  // [PB-2] T6 Cannibalism: Đã bị xóa bỏ bởi EVO-63 Round 22. Ojas truyền thẳng về Lõi.
  ret_ojas = best_ojas;

  // [PB-7] Chi phí di chuyển hình sin: thấp ở 2 cực (đói/no), cao ở giữa
  int actual_step = citta_formula_cascade_select(completely_lost, 1, step); // Jitter fallback thay bằng select
  int move_cost = actual_step >> 1;  // Simplified: proportional to step
  ret_ojas = ret_ojas - move_cost;

  return ret_ojas;
}

#ifdef __cplusplus
}
#endif
