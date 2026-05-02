// @dukkha: Bào tương là nơi lưu giữ vết hằn vật lý của nghiệp.
#include "cytoplasm_dich_bao.h"
#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"

static AlayaState *alaya_matrix = 0; // mmap vào SHM
static int g_alaya_shm_size = 0;

static short *g_density_map = 0;

static short citta_clamp_density(int val) {
  int temp = citta_select(val > 32767, 32767, val);
  return (short)citta_select(temp < -32767, -32767, temp);
}

void kaya_alaya_init(int max_cells) {
  g_alaya_shm_size = max_cells * sizeof(AlayaState);
  int fd = zen_abi_open("/dev/shm/citta_alaya.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
  if (fd > 0) { // [BYPASS_BRANCH] Guard I/O syscall
    zen_abi_ftruncate(fd, g_alaya_shm_size);
    alaya_matrix = (AlayaState *)zen_abi_mmap(0, g_alaya_shm_size,
                                              ZEN_PROT_READ | ZEN_PROT_WRITE,
                                              ZEN_MAP_SHARED, fd, 0);
    zen_abi_close(fd);
  }

  g_density_map = (short *)zen_abi_mmap(
      0, CAKKHU_W * CAKKHU_H * sizeof(short),
      ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_ANONYMOUS | ZEN_MAP_PRIVATE, -1,
      0);

  // Init alaya positions (scatter) with Avalanche Hash
  for (int i = 0; i < max_cells; ++i) {
    unsigned int hash_x = (unsigned int)i * 2654435761U;
    hash_x ^= hash_x >> 16;
    unsigned int rx = hash_x % (unsigned int)CAKKHU_W;

    unsigned int hash_y = ((unsigned int)i + (unsigned int)max_cells) * 19349663U;
    hash_y ^= hash_y >> 16;
    unsigned int ry = hash_y % (unsigned int)CAKKHU_H;

    alaya_matrix[i].x = (unsigned short)rx;
    alaya_matrix[i].y = (unsigned short)ry;
    alaya_matrix[i].mass = 0;
    alaya_matrix[i].is_queen = 0;
    alaya_matrix[i].last_step = 0;
  }
}

void kaya_alaya_register(int cell_idx) {
  long valid_d = -((long)g_density_map > 0);
  long valid_r = -((long)alaya_matrix > 0);
  long valid = valid_d & valid_r;
  if (!valid) return; // [BYPASS_BRANCH] Guard pointer
  int x = (int)alaya_matrix[cell_idx].x;
  int y = (int)alaya_matrix[cell_idx].y;
  x = citta_select(x >= CAKKHU_W, CAKKHU_W - 1, x);
  y = citta_select(y >= CAKKHU_H, CAKKHU_H - 1, y);
  short mass = alaya_matrix[cell_idx].mass;
  int idx = y * CAKKHU_W + x;
  g_density_map[idx] = citta_clamp_density((int)g_density_map[idx] + mass);
}

void kaya_alaya_unregister(int cell_idx) {
  long valid_d = -((long)g_density_map > 0);
  long valid_r = -((long)alaya_matrix > 0);
  long valid = valid_d & valid_r;
  if (!valid) return; // [BYPASS_BRANCH] Guard pointer
  int x = (int)alaya_matrix[cell_idx].x;
  int y = (int)alaya_matrix[cell_idx].y;
  x = citta_select(x >= CAKKHU_W, CAKKHU_W - 1, x);
  y = citta_select(y >= CAKKHU_H, CAKKHU_H - 1, y);
  short mass = alaya_matrix[cell_idx].mass;
  int idx = y * CAKKHU_W + x;
  g_density_map[idx] = citta_clamp_density((int)g_density_map[idx] - mass);

  alaya_matrix[cell_idx].mass = 0;
  alaya_matrix[cell_idx].is_queen = 0;
}

void kaya_alaya_update_position(int cell_idx, int nx, int ny, int step) {
  long valid_d = -((long)g_density_map > 0);
  long valid_r = -((long)alaya_matrix > 0);
  long valid = valid_d & valid_r;
  if (!valid) return; // [BYPASS_BRANCH] Guard pointer

  int cx = (int)alaya_matrix[cell_idx].x;
  int cy = (int)alaya_matrix[cell_idx].y;
  cx = citta_select(cx >= CAKKHU_W, CAKKHU_W - 1, cx);
  cy = citta_select(cy >= CAKKHU_H, CAKKHU_H - 1, cy);
  short mass = alaya_matrix[cell_idx].mass;

  int cyx = cy * CAKKHU_W + cx;
  g_density_map[cyx] = citta_clamp_density((int)g_density_map[cyx] - mass);

  nx = citta_select(nx >= CAKKHU_W, CAKKHU_W - 1, nx);
  ny = citta_select(ny >= CAKKHU_H, CAKKHU_H - 1, ny);
  nx = citta_select(nx < 0, 0, nx);
  ny = citta_select(ny < 0, 0, ny);

  alaya_matrix[cell_idx].x = (unsigned short)nx;
  alaya_matrix[cell_idx].y = (unsigned short)ny;
  alaya_matrix[cell_idx].last_step = (unsigned char)step;

  int nyx = ny * CAKKHU_W + nx;
  g_density_map[nyx] = citta_clamp_density((int)g_density_map[nyx] + mass);
}

int kaya_alaya_get_density(int x, int y) {
  long valid_d = -((long)g_density_map > 0);
  if (!valid_d) return 0; // [BYPASS_BRANCH] Guard pointer
  int map_idx = y * CAKKHU_W + x;
  return (int)g_density_map[map_idx];
}

int kaya_get_spawn_count(void) {
  int fd = zen_abi_open("/dev/shm/queen_spawn.bin", ZEN_O_RDONLY, 0);
  int valid_fd = -(fd > 0);

  unsigned char n_buf[1] = {1};
  zen_abi_read(citta_select(valid_fd, fd, -1), n_buf, 1);
  zen_abi_close(citta_select(valid_fd, fd, -1));

  int n_queens = (int)n_buf[0];
  int safe_n = citta_select(n_queens > 63, 63, n_queens);
  safe_n = citta_select(safe_n < 1, 1, safe_n);
  return safe_n;
}

int kaya_spawn_from_shm(int max_cells) {
  int fd = zen_abi_open("/dev/shm/queen_spawn.bin", ZEN_O_RDONLY, 0);
  if (fd <= 0) return 0; // [BYPASS_BRANCH] Guard I/O syscall

  unsigned char n_buf[1];
  zen_abi_read(fd, n_buf, 1);
  int n_queens = (int)n_buf[0];

  int safe_n = citta_select(n_queens > 63, 63, n_queens);
  safe_n = citta_select(safe_n < 1, 1, safe_n);

  int seg_size = max_cells / safe_n;

  for (int q = 0; q < safe_n; ++q) {
    unsigned short coords[2];
    zen_abi_read(fd, coords, 4);
    int cx = (int)coords[0];
    int cy = (int)coords[1];

    int start = q * seg_size;

    alaya_matrix[start].x = (unsigned short)cx;
    alaya_matrix[start].y = (unsigned short)cy;
    alaya_matrix[start].mass = 1;
  }

  zen_abi_close(fd);
  return safe_n;
}

void kaya_alaya_get_coords(int cell_idx, unsigned short *x, unsigned short *y) {
  long valid = -((long)alaya_matrix > 0);
  *x = (unsigned short)(((long)alaya_matrix[cell_idx].x & valid) | (0 & ~valid));
  *y = (unsigned short)(((long)alaya_matrix[cell_idx].y & valid) | (0 & ~valid));
}

void kaya_alaya_set_coords(int cell_idx, unsigned short x, unsigned short y, unsigned char last_step) {
  long valid = -((long)alaya_matrix > 0);
  if (valid) { // [BYPASS_BRANCH] Guard pointer
    alaya_matrix[cell_idx].x = x;
    alaya_matrix[cell_idx].y = y;
    alaya_matrix[cell_idx].last_step = last_step;
  }
}

short kaya_alaya_get_mass(int cell_idx) {
  long valid = -((long)alaya_matrix > 0);
  return (short)(((long)alaya_matrix[cell_idx].mass & valid) | (0 & ~valid));
}

void kaya_alaya_set_mass(int cell_idx, short mass) {
  long valid = -((long)alaya_matrix > 0);
  if (valid) { // [BYPASS_BRANCH] Guard pointer
    alaya_matrix[cell_idx].mass = mass;
  }
}

void kaya_alaya_set_queen(int cell_idx, int is_queen) {
  long valid = -((long)alaya_matrix > 0);
  if (valid) { // [BYPASS_BRANCH] Guard pointer
    alaya_matrix[cell_idx].is_queen = (unsigned char)is_queen;
  }
}

void kaya_alaya_clear_all_queens(void) {
  long valid = -((long)alaya_matrix > 0);
  if (!valid) return; // [BYPASS_BRANCH] Guard pointer
  for (int i = 0; i < g_alaya_shm_size / (int)sizeof(AlayaState); ++i) {
    alaya_matrix[i].is_queen = 0;
  }
}

void kaya_alaya_spawn_at(int cell_idx, unsigned short x, unsigned short y) {
  long valid = -((long)alaya_matrix > 0);
  if (!valid) return; // [BYPASS_BRANCH] Guard pointer
  unsigned int hash_x = (unsigned int)cell_idx * 2654435761U;
  hash_x ^= hash_x >> 16;
  unsigned int hash_y = (unsigned int)cell_idx * 2246822507U;
  hash_y ^= hash_y >> 16;
  int dx = (int)(hash_x & 3) - 1;
  int dy = (int)(hash_y & 3) - 1;
  alaya_matrix[cell_idx].x = (unsigned short)(x + dx);
  alaya_matrix[cell_idx].y = (unsigned short)(y + dy);
  alaya_matrix[cell_idx].mass = 1;
}

void kaya_alaya_spawn_child(int child_idx, int parent_idx) {
  long valid = -((long)alaya_matrix > 0);
  if (!valid) return; // [BYPASS_BRANCH] Guard pointer

  int px = (int)alaya_matrix[parent_idx].x;
  int py = (int)alaya_matrix[parent_idx].y;

  unsigned int hash_x = (unsigned int)child_idx * 2654435761U;
  hash_x ^= hash_x >> 16;
  int dx = (int)(hash_x % INSTINCT_COUNT) - 1;

  unsigned int hash_y = ((unsigned int)child_idx + 19349663U) * 19349663U;
  hash_y ^= hash_y >> 16;
  int dy = (int)(hash_y % INSTINCT_COUNT) - 1;

  int nx = px + dx;
  int ny = py + dy;
  nx = citta_select(nx < 0, 0, nx);
  nx = citta_select(nx >= CAKKHU_W, CAKKHU_W - 1, nx);
  ny = citta_select(ny < 0, 0, ny);
  ny = citta_select(ny >= CAKKHU_H, CAKKHU_H - 1, ny);

  alaya_matrix[child_idx].x = (unsigned short)nx;
  alaya_matrix[child_idx].y = (unsigned short)ny;
  alaya_matrix[child_idx].mass = 1;
  alaya_matrix[child_idx].is_queen = 0;
  alaya_matrix[child_idx].last_step = 0;
}

void kaya_alaya_save_matrix(int fd, int max_cells, long offset) {
    int safe_fd = citta_select(fd > 0, fd, -1);
    long size = (long)(max_cells * sizeof(AlayaState));
    zen_abi_pwrite64(safe_fd, alaya_matrix, size, offset);
}

void kaya_alaya_load_matrix(int fd, int max_cells, long offset) {
    int safe_fd = citta_select(fd > 0, fd, -1);
    long size = (long)(max_cells * sizeof(AlayaState));
    zen_abi_pread64(safe_fd, alaya_matrix, size, offset);
}
