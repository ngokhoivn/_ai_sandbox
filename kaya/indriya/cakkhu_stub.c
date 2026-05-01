// cakkhu_stub.c — Stub cho Não khi Mắt đã tách ra tiến trình riêng
// @dukkha: Khi Con Mắt rời Thân, Thân vẫn cần biết cách nhắm mắt.
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"

// [BSS] Buffer tĩnh hứng Ojas từ STDIN parser (Đường 1).
static zen_u8 *g_shared_map = (zen_u8 *)-1;
static zen_u8 *g_ojas_map = (zen_u8 *)-1;
static int g_mmap_retry_counter = 0;
#define MMAP_RETRY_INTERVAL 1000

typedef struct {
  unsigned short x;
  unsigned short y;
  short mass;
  unsigned char is_queen;
  unsigned char last_step;   // Quán tính: vận tốc frame trước (0..4)
} CakkhuState;

static CakkhuState *cakkhu_retina = 0; // [BYPASS_BSS] mmap vào SHM
static int g_retina_shm_size = 0;

static short *g_density_map = 0;
// A34+A44: DRAWER_COUNT / INSTINCT_COUNT = 6/3 = 2
// Cân bằng: density = raw_ojas/ALPHA. Tại ojas=128: density=64=2^DRAWER_COUNT



void kaya_cakkhu_init(int max_cells, void *retina_ptr) {
  // [INV-KAYA-014] mmap retina vào SHM — Kính quan sát, không can thiệp đàn
  // kiến
  (void)retina_ptr;
  g_retina_shm_size = max_cells * sizeof(CakkhuState);
  int fd =
      zen_abi_open("/dev/shm/bardo_cakkhu.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
  if (fd > 0) { // [BYPASS_BRANCH] Guard I/O
    zen_abi_ftruncate(fd, g_retina_shm_size);
    cakkhu_retina = (CakkhuState *)zen_abi_mmap(0, g_retina_shm_size,
                                                ZEN_PROT_READ | ZEN_PROT_WRITE,
                                                ZEN_MAP_SHARED, fd, 0);
    zen_abi_close(fd);
  }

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

  // Density map (private, read-write)
  g_density_map = (short *)zen_abi_mmap(
      0, CAKKHU_W * CAKKHU_H * sizeof(short),
      ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_ANONYMOUS | ZEN_MAP_PRIVATE, -1,
      0);

  // Init retina positions (scatter) with Avalanche Hash to break linear
  // correlation
  for (int i = 0; i < max_cells; ++i) {
    unsigned int hash_x = (unsigned int)i * 2654435761U;
    hash_x ^= hash_x >> 16;
    unsigned int rx = hash_x % (unsigned int)CAKKHU_W;

    unsigned int hash_y =
        ((unsigned int)i + (unsigned int)max_cells) * 19349663U;
    hash_y ^= hash_y >> 16;
    unsigned int ry = hash_y % (unsigned int)CAKKHU_H;

    cakkhu_retina[i].x = (unsigned short)rx;
    cakkhu_retina[i].y = (unsigned short)ry;
    cakkhu_retina[i].mass = 0;
    cakkhu_retina[i].is_queen = 0; // [INV-EARTH-032] Tẩy rửa SHM persist từ session cũ
    cakkhu_retina[i].last_step = 0;
  }
}

// [G8] Spawn Queen: Đọc landmark coordinates từ SHM, scatter cells theo cụm
// Return: số segments (= số Queen). 0 nếu SHM không tồn tại → fallback.
int kaya_spawn_from_shm(int max_cells) {
  int fd = zen_abi_open("/dev/shm/queen_spawn.bin", ZEN_O_RDONLY, 0);
  if (fd <= 0) return 0;  // [BYPASS_BRANCH] Không có SHM → fallback

  // Đọc N (u8)
  unsigned char n_buf[1];
  zen_abi_read(fd, n_buf, 1);
  int n_queens = (int)n_buf[0];

  // Giới hạn: max ZENO_SCAR_FLOOR Queen, tối thiểu 1
  int safe_n = citta_select(n_queens > 63, 63, n_queens);
  safe_n = citta_select(safe_n < 1, 1, safe_n);

  int seg_size = max_cells / safe_n;

  // Đọc tọa độ và scatter cells quanh mỗi centroid
  for (int q = 0; q < safe_n; ++q) {
    unsigned short coords[2];
    zen_abi_read(fd, coords, 4);
    int cx = (int)coords[0];
    int cy = (int)coords[1];

    int start = q * seg_size;

    // Root cell (Queen) = đặt đúng tại centroid
    cakkhu_retina[start].x = (unsigned short)cx;
    cakkhu_retina[start].y = (unsigned short)cy;
    cakkhu_retina[start].mass = 1;

    // Worker cells = ĐÃ BỊ XÓA (G9v2). Worker phải được sinh ra qua S6 Birth Gate.
  }

  zen_abi_close(fd);
  return safe_n;
}
static short citta_clamp_density(int val) {
  int temp = citta_select(val > 32767, 32767, val);
  return (short)citta_select(temp < -32767, -32767, temp);
}

void kaya_cakkhu_register(int cell_idx) {
  long valid_d = -((long)g_density_map > 0);
  long valid_r = -((long)cakkhu_retina > 0);
  long valid = valid_d & valid_r;
  int x = (int)(((long)cakkhu_retina[cell_idx].x & valid) | (0 & ~valid));
  int y = (int)(((long)cakkhu_retina[cell_idx].y & valid) | (0 & ~valid));
  short mass =
      (short)(((long)cakkhu_retina[cell_idx].mass & valid) | (0 & ~valid));
  int idx = y * CAKKHU_W + x;
  g_density_map[idx] = citta_clamp_density((int)g_density_map[idx] + mass);
}

void kaya_cakkhu_set_mass(int cell_idx, short mass) {
  long valid_r = -((long)cakkhu_retina > 0);
  short old = cakkhu_retina[cell_idx].mass;
  cakkhu_retina[cell_idx].mass =
      (short)(((long)mass & valid_r) | ((long)old & ~valid_r));
}

void kaya_cakkhu_set_queen(int cell_idx, int is_queen) {
  long valid_r = -((long)cakkhu_retina > 0);
  unsigned char old = cakkhu_retina[cell_idx].is_queen;
  cakkhu_retina[cell_idx].is_queen =
      (unsigned char)(((long)is_queen & valid_r) | ((long)old & ~valid_r));
}

void kaya_cakkhu_clear_all_queens() {
  long valid_r = -((long)cakkhu_retina > 0);
  if (!valid_r) return; // [BYPASS_BRANCH] Guard pointer
  // O(N) is safe here because it's in Kaya layer and executed once per tick
  for (int i = 0; i < g_retina_shm_size / (int)sizeof(CakkhuState); ++i) {
    cakkhu_retina[i].is_queen = 0;
  }
}

int kaya_cakkhu_get_mass(int cell_idx) {
  long valid_r = -((long)cakkhu_retina > 0);
  return (int)(((long)cakkhu_retina[cell_idx].mass & valid_r) | (0 & ~valid_r));
}

void kaya_cakkhu_unregister(int cell_idx) {
  long valid_d = -((long)g_density_map > 0);
  long valid_r = -((long)cakkhu_retina > 0);
  long valid = valid_d & valid_r;
  int x = (int)(((long)cakkhu_retina[cell_idx].x & valid) | (0 & ~valid));
  int y = (int)(((long)cakkhu_retina[cell_idx].y & valid) | (0 & ~valid));
  short mass =
      (short)(((long)cakkhu_retina[cell_idx].mass & valid) | (0 & ~valid));
  int idx = y * CAKKHU_W + x;
  g_density_map[idx] = citta_clamp_density((int)g_density_map[idx] - mass);

  // Báo cho Python HUD biết cell đã chết bằng cách set mass = 0
  cakkhu_retina[cell_idx].mass = (short)(((long)0 & valid) | ((long)cakkhu_retina[cell_idx].mass & ~valid));
  cakkhu_retina[cell_idx].is_queen = (unsigned char)(((long)0 & valid) | ((long)cakkhu_retina[cell_idx].is_queen & ~valid)); // [INV-EARTH-032] Lột vương miện khi Tử
}

void kaya_cakkhu_noop(int cell_idx) { (void)cell_idx; }
void kaya_cakkhu_noop_spawn(int child_idx, int parent_idx) { (void)child_idx; (void)parent_idx; }

void kaya_cakkhu_swap_coords(int a_idx, int b_idx) {
  long valid_r = -((long)cakkhu_retina > 0);
  if (!valid_r) return; // [BYPASS_BRANCH] Guard pointer
  unsigned short tmp_x = cakkhu_retina[a_idx].x;
  unsigned short tmp_y = cakkhu_retina[a_idx].y;
  cakkhu_retina[a_idx].x = cakkhu_retina[b_idx].x;
  cakkhu_retina[a_idx].y = cakkhu_retina[b_idx].y;
  cakkhu_retina[b_idx].x = tmp_x;
  cakkhu_retina[b_idx].y = tmp_y;
}

void kaya_cakkhu_spawn_child(int child_idx, int parent_idx) {
  long valid_r = -((long)cakkhu_retina > 0);
  if (!valid_r) return; // [BYPASS_BRANCH] Guard pointer

  int px = (int)cakkhu_retina[parent_idx].x;
  int py = (int)cakkhu_retina[parent_idx].y;

  unsigned int hash_x = (unsigned int)child_idx * 2654435761U;
  hash_x ^= hash_x >> 16;
  int dx = (int)(hash_x % 11) - 5;

  unsigned int hash_y = ((unsigned int)child_idx + 19349663U) * 19349663U;
  hash_y ^= hash_y >> 16;
  int dy = (int)(hash_y % 11) - 5;

  int nx = px + dx;
  int ny = py + dy;
  nx = citta_select(nx < 0, 0, nx);
  nx = citta_select(nx >= CAKKHU_W, CAKKHU_W - 1, nx);
  ny = citta_select(ny < 0, 0, ny);
  ny = citta_select(ny >= CAKKHU_H, CAKKHU_H - 1, ny);

  cakkhu_retina[child_idx].x = (unsigned short)nx;
  cakkhu_retina[child_idx].y = (unsigned short)ny;
  cakkhu_retina[child_idx].mass = 1; // [G10 Fix] Đảm bảo child có mass = 1 để hiển thị và tạo áp suất
  cakkhu_retina[child_idx].is_queen = 0; // [INV-EARTH-032] Tẩy vương miện khi Đầu Thai
  cakkhu_retina[child_idx].last_step = 0;
}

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

  long valid_d = -((long)g_density_map > 0);
  static short dummy_d = 0;
  short *dptr = (short *)(((long)(g_density_map + map_idx) & valid_d) |
                          ((long)&dummy_d & ~valid_d));
  int density = *dptr;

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

  // CHỈ mở file và mmap khi thực sự cần retry (tránh rò rỉ FD + mmap vô ích)
  if (do_retry) { // [BYPASS_BRANCH] Guard I/O syscall — Chống rò rỉ FD
    int retry_fd_raw =
        zen_abi_open("/dev/shm/citta_pheromone.bin", ZEN_O_RDONLY, 0);
    if (retry_fd_raw > 0) { // [BYPASS_BRANCH] Guard I/O syscall
      zen_u8 *new_map = (zen_u8 *)zen_abi_mmap(
          0, CAKKHU_W * CAKKHU_H, ZEN_PROT_READ,
          ZEN_MAP_SHARED, retry_fd_raw, 0);
      zen_abi_close(retry_fd_raw);
      // Chỉ cập nhật g_shared_map nếu mmap thành công
      long new_valid = -((long)new_map > 0);
      g_shared_map = (zen_u8 *)(((long)new_map & new_valid) |
                                ((long)g_shared_map & ~new_valid));
    }
    int retry_ofd = zen_abi_open("/dev/shm/citta_ojas.bin", ZEN_O_RDONLY, 0);
    if (retry_ofd > 0) { // [BYPASS_BRANCH] Guard I/O syscall
      zen_u8 *new_ojas = (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H, ZEN_PROT_READ, ZEN_MAP_SHARED, retry_ofd, 0);
      zen_abi_close(retry_ofd);
      long ojas_valid = -((long)new_ojas > 0);
      g_ojas_map = (zen_u8 *)(((long)new_ojas & ojas_valid) | ((long)g_ojas_map & ~ojas_valid));
    }
  }

  // A33: Branchless safe check. Nếu cakkhu_retina chưa khởi tạo thì trả về 0
  // Ojas
  long valid_retina = -((long)cakkhu_retina > 0);
  int ret_ojas = 0;
  unsigned short cx =
      (unsigned short)(((long)cakkhu_retina[cell_idx].x & valid_retina) |
                       (0 & ~valid_retina));
  unsigned short cy =
      (unsigned short)(((long)cakkhu_retina[cell_idx].y & valid_retina) |
                       (0 & ~valid_retina));

  static int tick_salt = 0;
  // A33: Tăng tick_salt khi quét qua cell_idx == 0 (tương đương 1 frame)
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

  // [A45] Jitter (Vi khuẩn Brownian) & Lực căng động học (Branchless)
  int diff = best - o_c;

  // [Cặp 3+4] Ma trận Branchless 2×2: step = f(tension, ojas)
  // Trục 1: Tension (sẹo/nỗi đau) — fight or flight
  // Trục 2: Ojas (năng lượng) — đói hay no
  int my_mass = (int)(((long)cakkhu_retina[cell_idx].mass & valid_retina) |
                      (1 & ~valid_retina));
  int tension = citta_select(my_mass < 0, -my_mass, 0);

  // Ngưỡng sợ: DEATH_APOPTOSIS_MAX / 4 = 254/4 = 63 = ZENO_SCAR_FLOOR
  int tension_high = -(tension > (DEATH_APOPTOSIS_MAX / 4));
  // Ngưỡng đói: best (gradient max) <= 0 = ojas âm = đói
  int ojas_negative = -(best <= 0);

  // hunger_boost = ALPHA = 2 (Sensory Capacity Saturation — §7 Ch.35)
  int hunger_boost = CROWDING_PENALTY_ALPHA & ojas_negative;
  int fear_boost = 1 & tension_high;
  // step range: 1 (no+bình) → 2 (no+sợ hoặc đói+bình) → 3 → 4 (đói+sợ)
  // max = 1 + 2 + 1 = 4 = INVARIANT_PILLARS
  int step = 1 + hunger_boost + fear_boost;

  // =========================================================================
  // QUÁN TÍNH VẬN TỐC (Inertia EMA) — A33 Branchless
  // =========================================================================
  // alpha = 0.5 trong Q8 = 128. Nặng hơn EMA mắt (0.15) vì kiến phản xạ nhanh hơn mắt.
  // Công thức: smoothed = last + ((alpha * (raw - last)) >> 8)
  int raw_step = step;
  int prev = (int)(((long)cakkhu_retina[cell_idx].last_step & valid_retina) |
                   (raw_step & ~valid_retina));
  int is_first = -(prev == 0);
  int ema_step = citta_formula_inertia_ema(raw_step, prev); // alpha=0.5
  step = citta_select(is_first, raw_step, ema_step);
  // Kẹp lại [1, 4]
  step = citta_select(step < 1, 1, step);
  step = citta_select(step > 4, 4, step);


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

  // Chỉ cập nhật nếu retina hợp lệ (tránh segfault)
  if (valid_retina) { // [BYPASS_BRANCH] Bảo vệ con trỏ vật lý OS, hợp pháp
    int cyx = cy * CAKKHU_W + cx;
    g_density_map[cyx] = citta_clamp_density((int)g_density_map[cyx] -
                                             cakkhu_retina[cell_idx].mass);
    cakkhu_retina[cell_idx].x = (unsigned short)nx;
    cakkhu_retina[cell_idx].y = (unsigned short)ny;
    cakkhu_retina[cell_idx].last_step = (unsigned char)step;
    int nyx = ny * CAKKHU_W + nx;
    g_density_map[nyx] = citta_clamp_density((int)g_density_map[nyx] +
                                             cakkhu_retina[cell_idx].mass);
    ret_ojas = best;
  }

  // [G10] Movement Tax: Di chuyển tốn Ojas. Jitter miễn thuế.
  // actual_step: di chuyển thật = step, jitter (no_diff) = 1 → cost = 0
  // move_cost = actual_step >> 1. max = 4 >> 1 = 2 = ALPHA
  // Axiom: A21 (Bảo toàn), A40 (step=f(tension,ojas)), A34 (Locality)
  // Hằng số: >> 1 = MOVEMENT_TAX_SHIFT. 0 Magic Number.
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
// [CHOKEPOINT EEPROM] Lưu/Nạp Retina từ EEPROM file
// Retina sống trong SHM, nhưng cần persist qua reboot.
// fd = EEPROM file descriptor, offset = vị trí sau DNA data.
// ═══════════════════════════════════════════════════════════
void kaya_cakkhu_save_retina(int fd, int max_cells, long offset) {
    int safe_fd = citta_select(fd > 0, fd, -1);
    long size = (long)(max_cells * sizeof(CakkhuState));
    zen_abi_pwrite64(safe_fd, cakkhu_retina, size, offset);
}

void kaya_cakkhu_load_retina(int fd, int max_cells, long offset) {
    int safe_fd = citta_select(fd > 0, fd, -1);
    long size = (long)(max_cells * sizeof(CakkhuState));
    zen_abi_pread64(safe_fd, cakkhu_retina, size, offset);
}

// ═══════════════════════════════════════════════════════════
// [OUROBOROS BRIDGE] Lấy Áp suất Môi trường cho Bầu Cử
// C++ Core gọi hàm này để chấm điểm Bầu Cử hoàn toàn bằng Vật Lý.
// ═══════════════════════════════════════════════════════════
int kaya_cakkhu_read_pressure(int cell_idx) {
  long valid_retina = -((long)cakkhu_retina > 0);
  if (!valid_retina) return 0; // [BYPASS_BRANCH]

  unsigned short cx = cakkhu_retina[cell_idx].x;
  unsigned short cy = cakkhu_retina[cell_idx].y;
  int map_idx = cy * CAKKHU_W + cx;

  long valid_p = -(((long)g_shared_map != -1) & ((long)g_shared_map != 0));
  long valid_o = -(((long)g_ojas_map != -1) & ((long)g_ojas_map != 0));
  static zen_u8 dummy = 0;
  zen_u8 *ptr_p = (zen_u8 *)(((long)(g_shared_map + map_idx) & valid_p) | ((long)&dummy & ~valid_p));
  zen_u8 *ptr_o = (zen_u8 *)(((long)(g_ojas_map + map_idx) & valid_o) | ((long)&dummy & ~valid_o));

  int val_phero = *ptr_p;
  int val_ojas = *ptr_o;

  long valid_d = -((long)g_density_map > 0);
  static short dummy_d = 0;
  short *dptr = (short *)(((long)(g_density_map + map_idx) & valid_d) | ((long)&dummy_d & ~valid_d));
  int density = *dptr;

  return citta_formula_election_score(density, val_ojas, val_phero);
}

#ifdef __cplusplus
}
#endif
