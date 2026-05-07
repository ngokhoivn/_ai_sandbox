// @dukkha: Bào tương là nơi lưu giữ vết hằn vật lý của nghiệp.
#include "cytoplasm_dich_bao.h"
#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "kaya/kaya_mmap_bridge.h"

static AlayaState *alaya_matrix = 0; // mmap vào SHM
static int g_alaya_shm_size = 0;

static short *g_density_map = 0;

static short citta_clamp_density(int val) {
  int temp = citta_select(val > 32767, 32767, val);
  return (short)citta_select(temp < -32767, -32767, temp);
}

static void init_alaya_noop(int fd) {}
static void init_alaya_actual(int fd) {
  zen_abi_ftruncate(fd, g_alaya_shm_size);
  alaya_matrix = (AlayaState *)zen_abi_mmap(0, g_alaya_shm_size,
                                            ZEN_PROT_READ | ZEN_PROT_WRITE,
                                            ZEN_MAP_SHARED, fd, 0);
  zen_abi_close(fd);
}

void kaya_alaya_init(int max_cells) {
  // [EVO-12 §FOSSIL] Tịnh hóa Branchless
  g_alaya_shm_size = max_cells * sizeof(AlayaState);
  int fd = zen_abi_open("/dev/shm/citta_alaya.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
  void (*fns[2])(int) = { init_alaya_noop, init_alaya_actual };
  fns[(fd > 0) & 1](fd);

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
    alaya_matrix[i].is_pacemaker = 0;
    alaya_matrix[i].last_step = 0;
    alaya_matrix[i].radius = CELL_RADIUS_DEFAULT;
  }
}

void kaya_alaya_register(int cell_idx) {
  // [EVO-12 §FOSSIL] Tịnh hóa Branchless
  long valid_d = -((long)g_density_map > 0);
  long valid_r = -((long)alaya_matrix > 0);
  long valid = valid_d & valid_r;
  
  static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  AlayaState* cell = (AlayaState*)(((long)&alaya_matrix[cell_idx] & valid) | ((long)&dummy_cell & ~valid));
  
  int x = (int)cell->x;
  int y = (int)cell->y;
  x = citta_select(x >= CAKKHU_W, CAKKHU_W - 1, x);
  y = citta_select(y >= CAKKHU_H, CAKKHU_H - 1, y);
  short mass = cell->mass;
  int idx = y * CAKKHU_W + x;
  
  static short dummy_density = 0;
  short* den_ptr = (short*)(((long)&g_density_map[idx] & valid) | ((long)&dummy_density & ~valid));
  *den_ptr = citta_clamp_density((int)*den_ptr + mass);
}

void kaya_alaya_unregister(int cell_idx) {
  // [EVO-12 §FOSSIL] Tịnh hóa Branchless
  long valid_d = -((long)g_density_map > 0);
  long valid_r = -((long)alaya_matrix > 0);
  long valid = valid_d & valid_r;
  
  static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  AlayaState* cell = (AlayaState*)(((long)&alaya_matrix[cell_idx] & valid) | ((long)&dummy_cell & ~valid));

  int x = (int)cell->x;
  int y = (int)cell->y;
  x = citta_select(x >= CAKKHU_W, CAKKHU_W - 1, x);
  y = citta_select(y >= CAKKHU_H, CAKKHU_H - 1, y);
  short mass = cell->mass;
  int idx = y * CAKKHU_W + x;
  
  static short dummy_density = 0;
  short* den_ptr = (short*)(((long)&g_density_map[idx] & valid) | ((long)&dummy_density & ~valid));
  *den_ptr = citta_clamp_density((int)*den_ptr - mass);

  cell->mass = 0;
  cell->is_pacemaker = 0;
}

void kaya_alaya_update_position(int cell_idx, int nx, int ny, int v_q4) {
  // [EVO-12 §FOSSIL] Tịnh hóa Branchless
  long valid_d = -((long)g_density_map > 0);
  long valid_r = -((long)alaya_matrix > 0);
  long valid = valid_d & valid_r;
  
  static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  AlayaState* cell = (AlayaState*)(((long)&alaya_matrix[cell_idx] & valid) | ((long)&dummy_cell & ~valid));

  int cx = (int)cell->x;
  int cy = (int)cell->y;
  cx = citta_select(cx >= CAKKHU_W, CAKKHU_W - 1, cx);
  cy = citta_select(cy >= CAKKHU_H, CAKKHU_H - 1, cy);
  short mass = cell->mass;

  int cyx = cy * CAKKHU_W + cx;
  static short dummy_density = 0;
  short* den_ptr_old = (short*)(((long)&g_density_map[cyx] & valid) | ((long)&dummy_density & ~valid));
  *den_ptr_old = citta_clamp_density((int)*den_ptr_old - mass);

  nx = citta_select(nx >= CAKKHU_W, CAKKHU_W - 1, nx);
  ny = citta_select(ny >= CAKKHU_H, CAKKHU_H - 1, ny);
  nx = citta_select(nx < 0, 0, nx);
  ny = citta_select(ny < 0, 0, ny);

  cell->x = (unsigned short)nx;
  cell->y = (unsigned short)ny;
  cell->last_step = (unsigned char)v_q4;

  int nyx = ny * CAKKHU_W + nx;
  short* den_ptr_new = (short*)(((long)&g_density_map[nyx] & valid) | ((long)&dummy_density & ~valid));
  *den_ptr_new = citta_clamp_density((int)*den_ptr_new + mass);
}

int kaya_alaya_get_density(int x, int y) {
  // [EVO-12 §FOSSIL] Tịnh hóa Branchless
  long valid_d = -((long)g_density_map > 0);
  int map_idx = y * CAKKHU_W + x;
  static short dummy_density = 0;
  short* den_ptr = (short*)(((long)&g_density_map[map_idx] & valid_d) | ((long)&dummy_density & ~valid_d));
  return (int)*den_ptr;
}

int kaya_get_spawn_count(void) {
  // [EVO-76] Đếm số lượng điểm Spawn từ kênh W của Loka Matrix
  long valid_loka = -(((long)g_loka_map != -1) & ((long)g_loka_map != 0));
  static unsigned char dummy_loka[LOKA_CHANNELS] = {0};

  int count = 0;
  for (int i = 0; i < LOKA_SIZE; i += LOKA_CHANNELS) {
    unsigned char* ptr = (unsigned char*)(((long)(g_loka_map + i) & valid_loka) | ((long)dummy_loka & ~valid_loka));
    count += (ptr[LOKA_W_SPAWN] > 0);
  }
  
  int safe_n = citta_select(count > 63, 63, count);
  safe_n = citta_select(safe_n < 1, 1, safe_n);
  return safe_n;
}

int kaya_spawn_from_shm(int max_cells) {
  // [EVO-76] Khởi tạo từ Loka Matrix
  long valid_loka = -(((long)g_loka_map != -1) & ((long)g_loka_map != 0));
  int safe_n = kaya_get_spawn_count();
  int seg_size = max_cells / safe_n;
  int q = 0;
  static unsigned char dummy_loka[LOKA_CHANNELS] = {0};

  for (int y = 0; y < CAKKHU_H; ++y) {
    for (int x = 0; x < CAKKHU_W; ++x) {
      int idx = (y * CAKKHU_W + x) * LOKA_CHANNELS;
      unsigned char* ptr = (unsigned char*)(((long)(g_loka_map + idx) & valid_loka) | ((long)dummy_loka & ~valid_loka));
      
      int is_spawn = -(ptr[LOKA_W_SPAWN] > 0);
      int is_valid_q = -(q < safe_n);
      int trigger = is_spawn & is_valid_q;
      
      int start = q * seg_size;
      long valid_alaya = -((long)alaya_matrix > 0);
      static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
      AlayaState* cell = (AlayaState*)(((long)&alaya_matrix[start] & valid_alaya) | ((long)&dummy_cell & ~valid_alaya));
      
      cell->x = (unsigned short)citta_select(trigger, x, cell->x);
      cell->y = (unsigned short)citta_select(trigger, y, cell->y);
      cell->mass = (short)citta_select(trigger, 1, cell->mass);
      cell->radius = (unsigned short)citta_select(trigger, CELL_RADIUS_DEFAULT, cell->radius);
      
      q -= trigger; // trigger is -1 or 0
    }
  }

  return citta_select(valid_loka, safe_n, 0);
}

void kaya_alaya_get_coords(int cell_idx, unsigned short *x, unsigned short *y) {
  long valid = -((long)alaya_matrix > 0);
  *x = (unsigned short)(((long)alaya_matrix[cell_idx].x & valid) | (0 & ~valid));
  *y = (unsigned short)(((long)alaya_matrix[cell_idx].y & valid) | (0 & ~valid));
}

void kaya_alaya_set_coords(int cell_idx, unsigned short x, unsigned short y, unsigned char last_step) {
  // [EVO-12 §FOSSIL] Tịnh hóa Branchless
  long valid = -((long)alaya_matrix > 0);
  static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  AlayaState* cell = (AlayaState*)(((long)&alaya_matrix[cell_idx] & valid) | ((long)&dummy_cell & ~valid));
  cell->x = x;
  cell->y = y;
  cell->last_step = last_step;
}

unsigned char kaya_alaya_get_last_step(int cell_idx) {
  return alaya_matrix[cell_idx].last_step;
}

short kaya_alaya_get_mass(int cell_idx) {
  long valid = -((long)alaya_matrix > 0);
  return (short)(((long)alaya_matrix[cell_idx].mass & valid) | (0 & ~valid));
}

void kaya_alaya_set_mass(int cell_idx, short mass) {
  // [EVO-12 §FOSSIL] Tịnh hóa Branchless
  long valid = -((long)alaya_matrix > 0);
  static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  AlayaState* cell = (AlayaState*)(((long)&alaya_matrix[cell_idx] & valid) | ((long)&dummy_cell & ~valid));
  
  // [EVO-66] Đồng bộ Size xuống g_density_map
  short old_mass = cell->mass;
  int cx = (int)cell->x;
  int cy = (int)cell->y;
  cx = citta_select(cx >= CAKKHU_W, CAKKHU_W - 1, cx);
  cy = citta_select(cy >= CAKKHU_H, CAKKHU_H - 1, cy);
  int cyx = cy * CAKKHU_W + cx;
  
  long valid_d = -((long)g_density_map > 0);
  static short dummy_density = 0;
  short* den_ptr = (short*)(((long)&g_density_map[cyx] & valid_d) | ((long)&dummy_density & ~valid_d));
  
  // Cập nhật Density Map
  *den_ptr = citta_clamp_density((int)*den_ptr - old_mass + mass);
  cell->mass = mass;
}

void kaya_alaya_set_pacemaker(int cell_idx, int is_pacemaker) {
  // [EVO-12 §FOSSIL] Tịnh hóa Branchless
  long valid = -((long)alaya_matrix > 0);
  static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  AlayaState* cell = (AlayaState*)(((long)&alaya_matrix[cell_idx] & valid) | ((long)&dummy_cell & ~valid));
  cell->is_pacemaker = (unsigned char)is_pacemaker;
}

int kaya_alaya_is_pacemaker(int cell_idx) {
  long valid = -((long)alaya_matrix > 0);
  return (int)(((long)alaya_matrix[cell_idx].is_pacemaker & valid) | (0 & ~valid));
}

// [EVO-11 §FOSSIL] Getter/Setter cho Trục 9: Kích thước
unsigned char kaya_alaya_get_radius(int cell_idx) {
  long valid = -((long)alaya_matrix > 0);
  return (unsigned char)(((long)alaya_matrix[cell_idx].radius & valid) | (CELL_RADIUS_DEFAULT & ~valid));
}

void kaya_alaya_set_radius(int cell_idx, unsigned char radius) {
  long valid = -((long)alaya_matrix > 0);
  static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  AlayaState* cell = (AlayaState*)(((long)&alaya_matrix[cell_idx] & valid) | ((long)&dummy_cell & ~valid));
  cell->radius = radius;
}

static void clear_pacemakers_noop(void) {}
static void clear_pacemakers_actual(void) {
  for (int i = 0; i < g_alaya_shm_size / (int)sizeof(AlayaState); ++i) {
    alaya_matrix[i].is_pacemaker = 0;
  }
}
void kaya_alaya_clear_all_pacemakers(void) {
  // [EVO-12 §FOSSIL] Tịnh hóa Branchless
  long valid = ((long)alaya_matrix > 0);
  void (*fns[2])(void) = { clear_pacemakers_noop, clear_pacemakers_actual };
  fns[valid & 1]();
}

void kaya_alaya_spawn_at(int cell_idx, unsigned short x, unsigned short y) {
  // [EVO-12 §FOSSIL] Tịnh hóa Branchless
  long valid = -((long)alaya_matrix > 0);
  unsigned int hash_x = (unsigned int)cell_idx * 2654435761U;
  hash_x ^= hash_x >> 16;
  unsigned int hash_y = (unsigned int)cell_idx * 2246822507U;
  hash_y ^= hash_y >> 16;
  int dx = (int)(hash_x & 3) - 1;
  int dy = (int)(hash_y & 3) - 1;
  
  static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  AlayaState* cell = (AlayaState*)(((long)&alaya_matrix[cell_idx] & valid) | ((long)&dummy_cell & ~valid));
  cell->x = (unsigned short)(x + dx);
  cell->y = (unsigned short)(y + dy);
  cell->mass = 1;
  cell->radius = CELL_RADIUS_DEFAULT;
}

void kaya_alaya_noop_spawn_at(int cell_idx, unsigned short x, unsigned short y) {
  (void)cell_idx;
  (void)x;
  (void)y;
}

void kaya_alaya_spawn_child(int child_idx, int parent_idx) {
  // [EVO-12 §FOSSIL] Tịnh hóa Branchless
  long valid = -((long)alaya_matrix > 0);

  static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  AlayaState* parent_cell = (AlayaState*)(((long)&alaya_matrix[parent_idx] & valid) | ((long)&dummy_cell & ~valid));
  int px = (int)parent_cell->x;
  int py = (int)parent_cell->y;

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

  AlayaState* child_cell = (AlayaState*)(((long)&alaya_matrix[child_idx] & valid) | ((long)&dummy_cell & ~valid));
  child_cell->x = (unsigned short)nx;
  child_cell->y = (unsigned short)ny;
  child_cell->mass = 1;
  child_cell->is_pacemaker = 0;
  child_cell->last_step = 0;
  child_cell->radius = CELL_RADIUS_DEFAULT;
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

unsigned char kaya_alaya_get_reserve(int cell_idx) {
  long valid = -((long)alaya_matrix > 0);
  return (unsigned char)(((long)alaya_matrix[cell_idx].reserve & valid) | (0 & ~valid));
}

void kaya_alaya_set_reserve(int cell_idx, unsigned char reserve) {
  long valid = -((long)alaya_matrix > 0);
  static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  AlayaState* cell = (AlayaState*)(((long)&alaya_matrix[cell_idx] & valid) | ((long)&dummy_cell & ~valid));
  cell->reserve = reserve;
}

unsigned char kaya_alaya_get_tension(int cell_idx) {
  long valid = -((long)alaya_matrix > 0);
  return (unsigned char)(((long)alaya_matrix[cell_idx].tension & valid) | (0 & ~valid));
}

void kaya_alaya_set_tension(int cell_idx, unsigned char tension) {
  long valid = -((long)alaya_matrix > 0);
  static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  AlayaState* cell = (AlayaState*)(((long)&alaya_matrix[cell_idx] & valid) | ((long)&dummy_cell & ~valid));
  cell->tension = tension;
}

unsigned char kaya_alaya_get_scar(int cell_idx) {
  long valid = -((long)alaya_matrix > 0);
  return (unsigned char)(((long)alaya_matrix[cell_idx].scar & valid) | (0 & ~valid));
}

void kaya_alaya_set_scar(int cell_idx, unsigned char scar) {
  long valid = -((long)alaya_matrix > 0);
  static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  AlayaState* cell = (AlayaState*)(((long)&alaya_matrix[cell_idx] & valid) | ((long)&dummy_cell & ~valid));
  cell->scar = scar;
}

unsigned char kaya_alaya_get_gen(int cell_idx) {
  long valid = -((long)alaya_matrix > 0);
  return (unsigned char)(((long)alaya_matrix[cell_idx].gen & valid) | (0 & ~valid));
}

void kaya_alaya_set_gen(int cell_idx, unsigned char gen) {
  long valid = -((long)alaya_matrix > 0);
  static AlayaState dummy_cell = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  AlayaState* cell = (AlayaState*)(((long)&alaya_matrix[cell_idx] & valid) | ((long)&dummy_cell & ~valid));
  cell->gen = gen;
}
