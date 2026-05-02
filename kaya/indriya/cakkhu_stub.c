// cakkhu_stub.c — Stub cho Não khi Mắt đã tách ra tiến trình riêng
// @dukkha: Khi Con Mắt rời Thân, Thân vẫn cần biết cách nhắm mắt.
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "kaya/alaya/cytoplasm_dich_bao.h"

#define KAYA_ZENO_SCAR_FLOOR 63 // Proxy for C++ physiology constant

// [BSS] Buffer tĩnh hứng Ojas từ STDIN parser (Đường 1).
static zen_u8 *g_shared_map = (zen_u8 *)-1;
static zen_u8 *g_ojas_map = (zen_u8 *)-1;
static zen_u8 *g_scent_map = (zen_u8 *)-1;  // [PB-6] Bản đồ mùi kiến riêng
static zen_u8 *g_grazing_map = (zen_u8 *)-1; // [EVO-42] Bản đồ Áp Lực Chăn Thả (R/W)
static zen_u8 *g_courtship_map = (zen_u8 *)-1; // [SEXUAL] Bản đồ mùi sinh dục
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

  // [PB-6] Bản đồ mùi kiến — C++ ghi (trail + death), C++ đọc (gradient)
  int sfd = zen_abi_open("/dev/shm/citta_ant_scent.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
  long valid_sfd = -(sfd > 0);
  long sfd_use = (sfd & valid_sfd) | (-1 & ~valid_sfd);
  zen_abi_ftruncate(sfd_use, CAKKHU_W * CAKKHU_H);
  g_scent_map =
      (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H,
                             ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, sfd_use, 0);

  // [SEXUAL] Bản đồ Courtship Pheromone
  int cfd = zen_abi_open("/dev/shm/citta_courtship.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
  long valid_cfd = -(cfd > 0);
  long cfd_use = (cfd & valid_cfd) | (-1 & ~valid_cfd);
  zen_abi_ftruncate(cfd_use, CAKKHU_W * CAKKHU_H);
  g_courtship_map =
      (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H,
                             ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, cfd_use, 0);

  // [EVO-42] Bản đồ Grazing Pressure
  int gfd = zen_abi_open("/dev/shm/citta_grazing.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
  long valid_gfd = -(gfd > 0);
  long gfd_use = (gfd & valid_gfd) | (-1 & ~valid_gfd);
  zen_abi_ftruncate(gfd_use, CAKKHU_W * CAKKHU_H);
  g_grazing_map =
      (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H,
                             ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, gfd_use, 0);

  if (pfd > 0) { // [BYPASS_BRANCH] Guard I/O syscall
    zen_abi_close(pfd);
  }
  if (ofd > 0) { // [BYPASS_BRANCH] Guard I/O syscall
    zen_abi_close(ofd);
  }
  if (sfd > 0) { // [BYPASS_BRANCH] Guard I/O syscall
    zen_abi_close(sfd);
  }
  if (cfd > 0) { // [BYPASS_BRANCH] Guard I/O syscall
    zen_abi_close(cfd);
  }
  if (gfd > 0) { // [BYPASS_BRANCH] Guard I/O syscall
    zen_abi_close(gfd);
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
  // BẢN ĐỒ HẤP DẪN KÉP (DUAL ATTRACTION MAP) + Bipolar Scent
  // ========================================================================
  int val_phero = *ptr_p; // Lực hút từ camera trail (Pheromone)
  int val_ojas = *ptr_o;  // Lực hút từ THỨC ĂN (Ojas)
  
  // [PB-6] Đọc cực tính mùi kiến từ bản đồ riêng
  long valid_s = -(((long)g_scent_map != -1) & ((long)g_scent_map != 0));
  zen_u8 *ptr_s = (zen_u8 *)(((long)(g_scent_map + map_idx) & valid_s) | ((long)&dummy & ~valid_s));
  int val_scent = *ptr_s;

  int scent_signed = citta_formula_bipolar_scent(val_scent, SCENT_DEATH_MASK, SCENT_INTEN_MASK);
  int raw_ojas = (val_ojas * CITTA_FORMULA_OJAS_WEIGHT) + val_phero + scent_signed;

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

  // [PB-7] Step đã được tính sẵn bởi C++ metabolism (sin_speed + migration)
  // và ghi vào mass. Đọc trực tiếp.
  int my_mass = kaya_alaya_get_mass(cell_idx);
  int step = citta_select(my_mass > 0, my_mass, 1);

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

  // [PB-2] T6 Cannibalism: Gọi hàm Toán SSOT kiểm tra chết đói
  int new_density = kaya_alaya_get_density(nx, ny);
  ret_ojas = citta_formula_t6_cannibalism(best, new_density, KAYA_ZENO_SCAR_FLOOR, T6_PENALTY);

  // [PB-7] Chi phí di chuyển hình sin: thấp ở 2 cực (đói/no), cao ở giữa
  int actual_step = citta_select(no_diff, 1, step);
  int move_cost = actual_step >> 1;  // Simplified: proportional to step
  ret_ojas = ret_ojas - move_cost;

  // [EVO-42] Tăng áp lực chăn thả tại vị trí TƯƠNG LAI (nơi sắp đến)
  {
    long valid_g = -(((long)g_grazing_map != -1) & ((long)g_grazing_map != 0));
    int graz_idx = (int)ny * CAKKHU_W + (int)nx;
    static zen_u8 dummy_g = 0;
    zen_u8 *graz_ptr = (zen_u8 *)(((long)(g_grazing_map + graz_idx) & valid_g) | ((long)&dummy_g & ~valid_g));
    int cur_g = *graz_ptr;
    // Áp lực tăng theo mật độ: càng đông ăn càng nhanh cạn
    int inc = GRAZING_INC + (new_density >> 2);
    int new_g = cur_g + inc;
    new_g = citta_select(new_g > GRAZING_MAX, GRAZING_MAX, new_g);
    *graz_ptr = (zen_u8)new_g;
  }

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
  int raw = *ptr_o;
  
  // [EVO-42] Đọc áp lực chăn thả (branchless)
  long valid_g = -(((long)g_grazing_map != -1) & ((long)g_grazing_map != 0));
  zen_u8 *ptr_g = (zen_u8 *)(((long)(g_grazing_map + map_idx) & valid_g) | ((long)&dummy & ~valid_g));
  int grazing = *ptr_g;
  
  // effective_ojas = raw - grazing (cho phép ÂM = Ngộ Độc)
  return raw - grazing;
}

int kaya_cakkhu_get_phero(unsigned short cx, unsigned short cy) {
  int map_idx = cy * CAKKHU_W + cx;
  long valid_p = -(((long)g_shared_map != -1) & ((long)g_shared_map != 0));
  static zen_u8 dummy = 0;
  zen_u8 *ptr_p = (zen_u8 *)(((long)(g_shared_map + map_idx) & valid_p) | ((long)&dummy & ~valid_p));
  return *ptr_p;
}

// [PB-7] Đọc necromone tại vị trí (cx,cy) từ bản đồ mùi kiến
int kaya_cakkhu_get_scent(unsigned short cx, unsigned short cy) {
  int map_idx = cy * CAKKHU_W + cx;
  long valid_s = -(((long)g_scent_map != -1) & ((long)g_scent_map != 0));
  static zen_u8 dummy = 0;
  zen_u8 *ptr_s = (zen_u8 *)(((long)(g_scent_map + map_idx) & valid_s) | ((long)&dummy & ~valid_s));
  return *ptr_s;
}

void kaya_cakkhu_set_scent(int cell_idx, unsigned char val) {
  long valid = -(((long)g_scent_map != -1) & ((long)g_scent_map != 0));
  if (!valid) return; // [BYPASS_BRANCH] Guard pointer
  unsigned short cx = 0, cy = 0;
  kaya_alaya_get_coords(cell_idx, &cx, &cy);
  int map_idx = (int)cy * CAKKHU_W + (int)cx;

  // [EVO-39] Chiến trường Scent (Subtraction)
  int cur = g_scent_map[map_idx];
  int cur_polarity  = cur & SCENT_DEATH_MASK;
  int cur_intensity = cur & SCENT_INTEN_MASK;
  int new_polarity  = val & SCENT_DEATH_MASK;
  int new_intensity = val & SCENT_INTEN_MASK;

  // Cùng cực thì cộng dồn, khác cực thì trừ nhau
  int same_pole = -(cur_polarity == new_polarity);
  int added  = cur_intensity + new_intensity;
  int subbed = cur_intensity - new_intensity;

  int result = citta_select(same_pole, added, subbed);

  // Nếu kết quả < 0 -> phe đối lập thắng -> lật cực tính
  int flipped = -(result < 0);
  int abs_result = citta_select(flipped, -result, result);
  abs_result = citta_select(abs_result > SCENT_INTEN_MASK,
                            SCENT_INTEN_MASK, abs_result);

  int final_pole = citta_select(flipped, new_polarity, cur_polarity);

  g_scent_map[map_idx] = (zen_u8)(final_pole | abs_result);
}

void kaya_cakkhu_decay_scent(int decay_rate) {
  long valid = -(((long)g_scent_map != -1) & ((long)g_scent_map != 0));
  if (!valid) return; // [BYPASS_BRANCH] Guard pointer
  for (int i = 0; i < CAKKHU_W * CAKKHU_H; ++i) {
    g_scent_map[i] = (zen_u8)citta_formula_pheromone_decay(
        g_scent_map[i], decay_rate,
        SCENT_INTEN_MASK,
        SCENT_DEATH_MASK);
  }
}

// [SEXUAL] Các hàm điều khiển Courtship Pheromone
int kaya_cakkhu_get_courtship(unsigned short cx, unsigned short cy) {
  long valid = -(((long)g_courtship_map != -1) & ((long)g_courtship_map != 0));
  unsigned short x = cx & (CAKKHU_W - 1);
  unsigned short y = cy & (CAKKHU_H - 1);
  int c_val = (int)g_courtship_map[y * CAKKHU_W + x];
  return c_val & valid;
}

void kaya_cakkhu_set_courtship(int cell_idx, unsigned char val) {
  long valid = -(((long)g_courtship_map != -1) & ((long)g_courtship_map != 0));
  unsigned short x = 0, y = 0;
  kaya_alaya_get_coords(cell_idx, &x, &y);
  x = x & (CAKKHU_W - 1);
  y = y & (CAKKHU_H - 1);
  g_courtship_map[y * CAKKHU_W + x] = (zen_u8)(((long)val & valid) | ((long)g_courtship_map[y * CAKKHU_W + x] & ~valid));
}

void kaya_cakkhu_decay_courtship(int decay_rate) {
  long valid = -(((long)g_courtship_map != -1) & ((long)g_courtship_map != 0));
  if (!valid) return; // [BYPASS_BRANCH] Guard pointer
  for (int i = 0; i < CAKKHU_W * CAKKHU_H; ++i) {
    g_courtship_map[i] = (zen_u8)citta_formula_pheromone_decay(
        g_courtship_map[i], decay_rate,
        SCENT_INTEN_MASK,
        SCENT_DEATH_MASK);
  }
}

#ifdef __cplusplus
}
#endif
