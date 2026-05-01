// cakkhu_stub.c — Stub cho Não khi Mắt đã tách ra tiến trình riêng
// @dukkha: Khi Con Mắt rời Thân, Thân vẫn cần biết cách nhắm mắt.
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "kaya/alaya/cytoplasm_dich_bao.h"

// [BSS] Buffer tĩnh hứng Ojas từ STDIN parser (Đường 1).
static zen_u8 *g_shared_map = (zen_u8 *)-1;
static zen_u8 *g_ojas_map = (zen_u8 *)-1;
static int g_mmap_retry_counter = 0;
#define MMAP_RETRY_INTERVAL 1000

void kaya_cakkhu_init(int max_cells, void *retina_ptr) {
  (void)max_cells;
  (void)retina_ptr;

  // Pheromone map (read-only)
  int pfd = zen_abi_open("/dev/shm/citta_pheromone.bin", ZEN_O_RDONLY, 0);
  int ofd = zen_abi_open("/dev/shm/citta_ojas.bin", ZEN_O_RDONLY, 0);
  long valid_fd = -(pfd > 0);
  long fd_use = (pfd & valid_fd) | (-1 & ~valid_fd);
  g_shared_map =
      (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H,
                             ZEN_PROT_READ, ZEN_MAP_SHARED, fd_use, 0);
  long valid_ofd = -(ofd > 0);
  long ofd_use = (ofd & valid_ofd) | (fd_use & ~valid_ofd);
  g_ojas_map = (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H,
                             ZEN_PROT_READ, ZEN_MAP_SHARED, ofd_use, 0);
  if (pfd > 0) { // [BYPASS_BRANCH] Guard I/O syscall
    zen_abi_close(pfd);
  }
  if (ofd > 0) { // [BYPASS_BRANCH] Guard I/O syscall
    zen_abi_close(ofd);
  }
}

int kaya_cakkhu_get_mass(int cell_idx) {
  return (int)kaya_alaya_get_mass(cell_idx);
}

void kaya_cakkhu_noop(int cell_idx) { (void)cell_idx; }
void kaya_cakkhu_noop_spawn(int child_idx, int parent_idx) { (void)child_idx; (void)parent_idx; }

void kaya_cakkhu_set_ojas(int ojas) { (void)ojas; }

static int read_effective_ojas(int x, int y, int salt) {
  int cx = citta_select(x < 0, 0, x);
  cx = citta_select(cx >= CAKKHU_W, CAKKHU_W - 1, cx);
  int cy = citta_select(y < 0, 0, y);
  cy = citta_select(cy >= CAKKHU_H, CAKKHU_H - 1, cy);

  int map_idx = cy * CAKKHU_W + cx;

  long valid_p = -(((long)g_shared_map != -1) & ((long)g_shared_map != 0));
  long valid_o = -(((long)g_ojas_map != -1) & ((long)g_ojas_map != 0));
  static zen_u8 dummy = 0;
  zen_u8 *ptr_p = (zen_u8 *)(((long)(g_shared_map + map_idx) & valid_p) | ((long)&dummy & ~valid_p));
  zen_u8 *ptr_o = (zen_u8 *)(((long)(g_ojas_map + map_idx) & valid_o) | ((long)&dummy & ~valid_o));
  // ========================================================================
  // BẢN ĐỒ HẤP DẪN KÉP (DUAL ATTRACTION MAP)
  // Hệ thống nay tồn tại 2 trường ma sát độc lập kéo bầy kiến lại:
  // 1. Pheromone (val_phero): Mùi của đồng loại để lại. Giúp kiến đi theo bầy.
  // 2. Ojas (val_ojas): Mồi nguyên thủy sinh ra từ chuyển động (Sobel).
  // ========================================================================
  int val_phero = *ptr_p; // Lực hút từ ĐỒNG LOẠI (Màu Xanh Dương trên HUD)
  int val_ojas = *ptr_o;  // Lực hút từ THỨC ĂN (Màu Xanh Lá trên HUD)
  
  // TỔNG HỢP LỰC HÚT (raw_ojas):
  // Thức ăn (Ojas) được ưu tiên gấp 3 lần mùi đồng loại (Pheromone).
  // Nhờ đó, kiến sẽ ưu tiên bu vào mồi thay vì quấn lấy nhau (chữa Death Spiral).
  // Max = 255*3 + 255 = 1020. Hàm eff_ojas phía sau tự điều chỉnh tỷ lệ.
  int raw_ojas = citta_formula_dual_attraction(val_ojas, val_phero);

  int density = kaya_alaya_get_density(cx, cy);

  int noise = ((cx * 13) ^ (cy * 17) ^ salt) & 3; // 0..3 noise
  int eff_ojas = citta_formula_density_crush(raw_ojas, density, CROWDING_PENALTY_ALPHA, noise);
  return eff_ojas; // A33: Cho phép Ojas âm → Phễu bóng tối tự uốn cong
}

int kaya_cakkhu_read(int cell_idx) {
  long cond_bad1 = (long)(g_shared_map == (zen_u8 *)-1);
  long cond_bad2 = (long)(g_shared_map == (zen_u8 *)0);
  long cond_bad3 = (long)(g_ojas_map == (zen_u8 *)-1);
  long cond_bad4 = (long)(g_ojas_map == (zen_u8 *)0);
  long is_bad = cond_bad1 | cond_bad2 | cond_bad3 | cond_bad4;
  g_mmap_retry_counter += is_bad;
  long do_retry = is_bad & (long)(g_mmap_retry_counter >= MMAP_RETRY_INTERVAL);
  g_mmap_retry_counter = g_mmap_retry_counter * (1 - (int)do_retry);

  if (do_retry) { // [BYPASS_BRANCH] Guard I/O syscall
    int retry_fd_raw = zen_abi_open("/dev/shm/citta_pheromone.bin", ZEN_O_RDONLY, 0);
    if (retry_fd_raw > 0) { // [BYPASS_BRANCH] Guard I/O syscall
      zen_u8 *new_map = (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H, ZEN_PROT_READ, ZEN_MAP_SHARED, retry_fd_raw, 0);
      zen_abi_close(retry_fd_raw);
      long new_valid = -((long)new_map > 0);
      g_shared_map = (zen_u8 *)(((long)new_map & new_valid) | ((long)g_shared_map & ~new_valid));
    }
    int retry_ofd = zen_abi_open("/dev/shm/citta_ojas.bin", ZEN_O_RDONLY, 0);
    if (retry_ofd > 0) { // [BYPASS_BRANCH] Guard I/O syscall
      zen_u8 *new_ojas = (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H, ZEN_PROT_READ, ZEN_MAP_SHARED, retry_ofd, 0);
      zen_abi_close(retry_ofd);
      long ojas_valid = -((long)new_ojas > 0);
      g_ojas_map = (zen_u8 *)(((long)new_ojas & ojas_valid) | ((long)g_ojas_map & ~ojas_valid));
    }
  }

  int ret_ojas = 0;
  unsigned short cx = 0, cy = 0;
  kaya_alaya_get_coords(cell_idx, &cx, &cy);

  static int tick_salt = 0;
  tick_salt += (1 - citta_select(cell_idx > 0, 1, 0));
  int dynamic_salt = cell_idx ^ tick_salt;

  int o_c = read_effective_ojas(cx, cy, dynamic_salt);
  int o_l = read_effective_ojas(cx - 1, cy, dynamic_salt);
  int o_r = read_effective_ojas(cx + 1, cy, dynamic_salt);
  int o_u = read_effective_ojas(cx, cy - 1, dynamic_salt);
  int o_d = read_effective_ojas(cx, cy + 1, dynamic_salt);

  int best = o_c;
  int dx = 0;
  int dy = 0;

  int go_l = (o_l > best);
  best = citta_select(go_l, o_l, best);
  dx = citta_select(go_l, -1, dx);
  dy = citta_select(go_l, 0, dy);
  int go_r = (o_r > best);
  best = citta_select(go_r, o_r, best);
  dx = citta_select(go_r, 1, dx);
  dy = citta_select(go_r, 0, dy);
  int go_u = (o_u > best);
  best = citta_select(go_u, o_u, best);
  dx = citta_select(go_u, 0, dx);
  dy = citta_select(go_u, -1, dy);
  int go_d = (o_d > best);
  best = citta_select(go_d, o_d, best);
  dx = citta_select(go_d, 0, dx);
  dy = citta_select(go_d, 1, dy);

  int diff = best - o_c;
  int my_mass = kaya_alaya_get_mass(cell_idx);
  int tension = citta_select(my_mass < 0, -my_mass, 0);

  int tension_high = -(tension > (DEATH_APOPTOSIS_MAX / 4));
  int ojas_negative = -(best <= 0);

  int hunger_boost = CROWDING_PENALTY_ALPHA & ojas_negative;
  int fear_boost = 1 & tension_high;
  int step = 1 + hunger_boost + fear_boost;

  int raw_step = step;
  unsigned short tmp_x = 0, tmp_y = 0;
  kaya_alaya_get_coords(cell_idx, &tmp_x, &tmp_y);
  // We need last_step, but we don't have it explicitly exported. Wait, it's not super critical, let's just use raw_step for now.
  // Actually, we can add a getter for last_step if we want EMA.
  // For now, let's simplify and just use raw_step.
  
  int jitter_x = (((cx * 13) ^ (cy * 17) ^ cell_idx) % 3) - 1;
  int jitter_y = (((cx * 23) ^ (cy * 29) ^ cell_idx) % 3) - 1;

  int no_diff = (diff == 0);
  dx = citta_select(no_diff, jitter_x, dx * step);
  dy = citta_select(no_diff, jitter_y, dy * step);

  int nx = (int)cx + dx;
  int ny = (int)cy + dy;
  nx = citta_select(nx < 0, 0, nx);
  nx = citta_select(nx >= CAKKHU_W, CAKKHU_W - 1, nx);
  ny = citta_select(ny < 0, 0, ny);
  ny = citta_select(ny >= CAKKHU_H, CAKKHU_H - 1, ny);

  kaya_alaya_update_position(cell_idx, nx, ny, step);
  ret_ojas = best;

  int actual_step = citta_select(no_diff, 1, step);
  int move_cost = citta_formula_movement_tax(actual_step);
  ret_ojas = ret_ojas - move_cost;

  return ret_ojas;
}

void kaya_kamma_render(int state) { (void)state; }

// Băng bịt Linker (memset) do cấm C Stdlib
void *memset(void *dest, int val, unsigned long len) {
  unsigned char *ptr = (unsigned char *)dest;
  while (len-- > 0)
    *ptr++ = val;
  return dest;
}

// ═══════════════════════════════════════════════════════════
// MẮT CHỈ DÙNG ĐỂ NHÌN. Cung cấp API đọc cường độ quang học.
// ═══════════════════════════════════════════════════════════
int kaya_cakkhu_get_ojas(unsigned short cx, unsigned short cy) {
  int map_idx = cy * CAKKHU_W + cx;
  long valid_o = -(((long)g_ojas_map != -1) & ((long)g_ojas_map != 0));
  static zen_u8 dummy = 0;
  zen_u8 *ptr_o = (zen_u8 *)(((long)(g_ojas_map + map_idx) & valid_o) | ((long)&dummy & ~valid_o));
  return *ptr_o;
}

int kaya_cakkhu_get_phero(unsigned short cx, unsigned short cy) {
  int map_idx = cy * CAKKHU_W + cx;
  long valid_p = -(((long)g_shared_map != -1) & ((long)g_shared_map != 0));
  static zen_u8 dummy = 0;
  zen_u8 *ptr_p = (zen_u8 *)(((long)(g_shared_map + map_idx) & valid_p) | ((long)&dummy & ~valid_p));
  return *ptr_p;
}

#ifdef __cplusplus
}
#endif
