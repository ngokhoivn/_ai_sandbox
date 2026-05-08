 // @dukkha: Mắt đã mở, nhưng tâm trí bị xé lẻ.
// cakkhu_stub.c — Trạm thu phát MMAP và Điều hướng Cascade
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "khandha/vijnana/cytoplasm_dich_bao.h"
#include "khandha/khandha_mmap_bridge.h"

// Biến toàn cục MMAP dùng chung cho toàn bộ Lục Căn và Cơ Bắp
unsigned char *g_loka_map = (unsigned char *)-1;
unsigned char *g_telemetry_map = 0;
int *g_weather_map = 0;
int g_mmap_retry_counter = 0;

#define MMAP_RETRY_INTERVAL 1000

// [Băng bịt Linker Errors] Cấm C Stdlib nên tự tạo memset
void* memset(void* dest, int val, unsigned long len) {
    __asm__ volatile (
        "rep stosb"
        : "+D"(dest), "+c"(len)
        : "a"(val)
        : "memory"
    );
    return dest;
}

static void init_telemetry_noop(int fd) {}
static void init_telemetry_actual(int fd) {
    zen_abi_ftruncate(fd, 32);
    g_telemetry_map = (unsigned char *)zen_abi_mmap(0, 32,
                        ZEN_PROT_READ | ZEN_PROT_WRITE,
                        ZEN_MAP_SHARED, fd, 0);
    zen_abi_close(fd);
}

static void init_weather_noop(int fd) {}
static void init_weather_actual(int fd) {
    zen_abi_ftruncate(fd, 8); // 2 int32_t = 8 bytes
    g_weather_map = (int *)zen_abi_mmap(0, 8,
                        ZEN_PROT_READ | ZEN_PROT_WRITE,
                        ZEN_MAP_SHARED, fd, 0);
    zen_abi_close(fd);
}

void kaya_cakkhu_init(int max_cells, void *retina_ptr) {
  (void)max_cells;
  (void)retina_ptr;

  // [EVO-76] Màng Loka (Loka Matrix) 5 kênh O(1) (RGBAW)
  int loka_fd = zen_abi_open(SHM_LOKA, ZEN_O_RDWR | ZEN_O_CREAT, 0666);
  long valid_loka = -(loka_fd > 0);
  long loka_use = (loka_fd & valid_loka) | (-1 & ~valid_loka);
  g_loka_map =
      (unsigned char *)zen_abi_mmap(0, LOKA_SIZE,
                             ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, loka_use, 0);

  zen_abi_close((loka_fd & valid_loka) | (-1 & ~valid_loka));

  // [EVO-53] Telemetry SHM
  int tele_fd = zen_abi_open("/dev/shm/citta_telemetry.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
  void (*fns[2])(int) = { init_telemetry_noop, init_telemetry_actual };
  fns[(tele_fd > 0) & 1](tele_fd);

  // [NEW] Weather SHM (Động Đất)
  int weather_fd = zen_abi_open("/dev/shm/citta_weather.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
  void (*wfns[2])(int) = { init_weather_noop, init_weather_actual };
  wfns[(weather_fd > 0) & 1](weather_fd);
}

int kaya_cakkhu_get_mass(int cell_idx) {
  return (int)kaya_alaya_get_mass(cell_idx);
}

void kaya_cakkhu_noop(int cell_idx) { (void)cell_idx; }
void kaya_cakkhu_noop_spawn(int child_idx, int parent_idx) { (void)child_idx; (void)parent_idx; }

static void io_noop(void) {}

static void io_refresh_loka(void) {
  int fd = zen_abi_open(SHM_LOKA, ZEN_O_RDWR, 0);
  long valid = -(fd > 0);
  int fd_use = (fd & valid) | (-1 & ~valid);
  unsigned char *n = (unsigned char *)zen_abi_mmap(0, LOKA_SIZE, ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, fd_use, 0);
  zen_abi_close(fd_use);
  long n_valid = -((long)n > 0);
  g_loka_map = (unsigned char *)(((long)n & n_valid) | ((long)g_loka_map & ~n_valid));
}

static void io_retry_all(void) {
  long cond_bad1 = (long)(g_loka_map == (unsigned char *)-1);
  long cond_bad2 = (long)(g_loka_map == (unsigned char *)0);
  long bad_loka = cond_bad1 | cond_bad2;

  void (*loka_fns[2])(void) = { io_noop, io_refresh_loka };
  loka_fns[bad_loka & 1]();
}

void kaya_cakkhu_refresh_io(void) {
  long cond_bad1 = (long)(g_loka_map == (unsigned char *)-1);
  long cond_bad2 = (long)(g_loka_map == (unsigned char *)0);
  long is_bad = cond_bad1 | cond_bad2;

  g_mmap_retry_counter += is_bad;
  long do_retry = is_bad & (long)(g_mmap_retry_counter >= MMAP_RETRY_INTERVAL);
  g_mmap_retry_counter = g_mmap_retry_counter * (1 - (int)do_retry);

  void (*retry_fns[2])(void) = { io_noop, io_retry_all };
  retry_fns[do_retry & 1]();
}
// [EVO-66 §Trụ3] Đọc lượng nước tại tọa độ (Stateless, INV-EARTH-001)
int kaya_cakkhu_get_water(unsigned short cx, unsigned short cy) {
  int map_idx = (cy * CAKKHU_W + cx) * LOKA_CHANNELS;
  long valid = -(((long)g_loka_map != -1) & ((long)g_loka_map != 0));
  static zen_u8 dummy[LOKA_CHANNELS] = {0};
  zen_u8 *ptr = (zen_u8 *)(((long)(g_loka_map + map_idx) & valid) | ((long)&dummy & ~valid));
  return ptr[LOKA_B_WATER];
}

#ifdef __cplusplus
}
#endif
