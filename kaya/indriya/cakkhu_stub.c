 // @dukkha: Mắt đã mở, nhưng tâm trí bị xé lẻ.
// cakkhu_stub.c — Trạm thu phát MMAP và Điều hướng Cascade
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "kaya/alaya/cytoplasm_dich_bao.h"
#include "kaya/kaya_mmap_bridge.h"

// Biến toàn cục MMAP dùng chung cho toàn bộ Lục Căn và Cơ Bắp
unsigned char *g_membrane_map = (unsigned char *)-1;
unsigned char *g_rupa_map = (unsigned char *)-1;
unsigned char *g_water_map = (unsigned char *)-1;
unsigned char *g_telemetry_map = 0;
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

void kaya_cakkhu_init(int max_cells, void *retina_ptr) {
  (void)max_cells;
  (void)retina_ptr;

  // [CITTA MMAP] Màng Membrane 4 kênh O(1) (RGBA)
  int mem_fd = zen_abi_open("/dev/shm/citta_membrane.bin", ZEN_O_RDWR, 0);
  long valid_mem = -(mem_fd > 0);
  long mem_use = (mem_fd & valid_mem) | (-1 & ~valid_mem);
  g_membrane_map =
      (unsigned char *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H * 4,
                             ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, mem_use, 0);

  // [EVO-12 §FOSSIL] Bản đồ Rupa (Physical Form)
  int rfd = zen_abi_open("/dev/shm/citta_rupa.bin", ZEN_O_RDONLY, 0);
  long valid_rfd = -(rfd > 0);
  long rfd_use = (rfd & valid_rfd) | (-1 & ~valid_rfd);
  g_rupa_map = (unsigned char *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H,
                             ZEN_PROT_READ, ZEN_MAP_SHARED, rfd_use, 0);

  // [EVO-66] Kênh W: Bản đồ Nước (Aquifer)
  int wfd = zen_abi_open("/dev/shm/citta_water.bin", ZEN_O_RDWR, 0);
  long valid_wfd = -(wfd > 0);
  long wfd_use = (wfd & valid_wfd) | (-1 & ~valid_wfd);
  g_water_map = (unsigned char *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H,
                             ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, wfd_use, 0);

  zen_abi_close((mem_fd & valid_mem) | (-1 & ~valid_mem));
  zen_abi_close((rfd & valid_rfd) | (-1 & ~valid_rfd));
  zen_abi_close((wfd & valid_wfd) | (-1 & ~valid_wfd));

  // [EVO-53] Telemetry SHM
  int tele_fd = zen_abi_open("/dev/shm/citta_telemetry.bin", ZEN_O_RDWR | ZEN_O_CREAT, 0666);
  void (*fns[2])(int) = { init_telemetry_noop, init_telemetry_actual };
  fns[(tele_fd > 0) & 1](tele_fd);
}

int kaya_cakkhu_get_mass(int cell_idx) {
  return (int)kaya_alaya_get_mass(cell_idx);
}

void kaya_cakkhu_noop(int cell_idx) { (void)cell_idx; }
void kaya_cakkhu_noop_spawn(int child_idx, int parent_idx) { (void)child_idx; (void)parent_idx; }

static void io_noop(void) {}

static void io_refresh_membrane(void) {
  int fd = zen_abi_open("/dev/shm/citta_membrane.bin", ZEN_O_RDWR, 0);
  long valid = -(fd > 0);
  int fd_use = (fd & valid) | (-1 & ~valid);
  unsigned char *n = (unsigned char *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H * 4, ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, fd_use, 0);
  zen_abi_close(fd_use);
  long n_valid = -((long)n > 0);
  g_membrane_map = (unsigned char *)(((long)n & n_valid) | ((long)g_membrane_map & ~n_valid));
}

static void io_refresh_rupa(void) {
  int fd = zen_abi_open("/dev/shm/citta_rupa.bin", ZEN_O_RDONLY, 0);
  long valid = -(fd > 0);
  int fd_use = (fd & valid) | (-1 & ~valid);
  unsigned char *n = (unsigned char *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H, ZEN_PROT_READ, ZEN_MAP_SHARED, fd_use, 0);
  zen_abi_close(fd_use);
  long n_valid = -((long)n > 0);
  g_rupa_map = (unsigned char *)(((long)n & n_valid) | ((long)g_rupa_map & ~n_valid));
}

static void io_refresh_water(void) {
  int fd = zen_abi_open("/dev/shm/citta_water.bin", ZEN_O_RDWR, 0);
  long valid = -(fd > 0);
  int fd_use = (fd & valid) | (-1 & ~valid);
  unsigned char *n = (unsigned char *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H, ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, fd_use, 0);
  zen_abi_close(fd_use);
  long n_valid = -((long)n > 0);
  g_water_map = (unsigned char *)(((long)n & n_valid) | ((long)g_water_map & ~n_valid));
}

static void io_retry_all(void) {
  long cond_bad1 = (long)(g_membrane_map == (unsigned char *)-1);
  long cond_bad2 = (long)(g_membrane_map == (unsigned char *)0);
  long bad_rupa1 = (long)(g_rupa_map == (unsigned char *)-1);
  long bad_rupa2 = (long)(g_rupa_map == (unsigned char *)0);
  long bad_water1 = (long)(g_water_map == (unsigned char *)-1);
  long bad_water2 = (long)(g_water_map == (unsigned char *)0);

  long bad_mem   = cond_bad1 | cond_bad2;
  long bad_rupa  = bad_rupa1 | bad_rupa2;
  long bad_water = bad_water1 | bad_water2;

  void (*mem_fns[2])(void) = { io_noop, io_refresh_membrane };
  void (*rupa_fns[2])(void) = { io_noop, io_refresh_rupa };
  void (*water_fns[2])(void) = { io_noop, io_refresh_water };

  mem_fns[bad_mem & 1]();
  rupa_fns[bad_rupa & 1]();
  water_fns[bad_water & 1]();
}

void kaya_cakkhu_refresh_io(void) {
  long cond_bad1 = (long)(g_membrane_map == (unsigned char *)-1);
  long cond_bad2 = (long)(g_membrane_map == (unsigned char *)0);
  long bad_rupa1 = (long)(g_rupa_map == (unsigned char *)-1);
  long bad_rupa2 = (long)(g_rupa_map == (unsigned char *)0);
  long bad_water1 = (long)(g_water_map == (unsigned char *)-1);
  long bad_water2 = (long)(g_water_map == (unsigned char *)0);
  long is_bad = cond_bad1 | cond_bad2 | bad_rupa1 | bad_rupa2 | bad_water1 | bad_water2;

  g_mmap_retry_counter += is_bad;
  long do_retry = is_bad & (long)(g_mmap_retry_counter >= MMAP_RETRY_INTERVAL);
  g_mmap_retry_counter = g_mmap_retry_counter * (1 - (int)do_retry);

  void (*retry_fns[2])(void) = { io_noop, io_retry_all };
  retry_fns[do_retry & 1]();
}
// [EVO-66 §Trụ3] Đọc lượng nước tại tọa độ (Stateless, INV-EARTH-001)
int kaya_cakkhu_get_water(unsigned short cx, unsigned short cy) {
  int map_idx = cy * CAKKHU_W + cx;
  long valid = -(((long)g_water_map != -1) & ((long)g_water_map != 0));
  static zen_u8 dummy = 0;
  zen_u8 *ptr = (zen_u8 *)(((long)(g_water_map + map_idx) & valid) | ((long)&dummy & ~valid));
  return *ptr;
}

#ifdef __cplusplus
}
#endif
