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

int kaya_cakkhu_get_phero(unsigned short cx, unsigned short cy);

static zen_u8 *g_membrane_map = (zen_u8 *)-1;
static zen_u8 *g_rupa_map = (zen_u8 *)-1;    // [EVO-44] Bản đồ Rupa (Khuôn mặt vật lý)
static int g_mmap_retry_counter = 0;
#define MMAP_RETRY_INTERVAL 1000

void kaya_cakkhu_init(int max_cells, void *retina_ptr) {
  (void)max_cells;
  (void)retina_ptr;

  // [CITTA MMAP] Màng Membrane 4 kênh O(1) (RGBA)
  int mem_fd = zen_abi_open("/dev/shm/citta_membrane.bin", ZEN_O_RDWR, 0);
  long valid_mem = -(mem_fd > 0);
  long mem_use = (mem_fd & valid_mem) | (-1 & ~valid_mem);
  g_membrane_map =
      (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H * 4,
                             ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, mem_use, 0);

  // [EVO-44] Bản đồ Rupa (Physical Form)
  int rfd = zen_abi_open("/dev/shm/citta_rupa.bin", ZEN_O_RDONLY, 0);
  long valid_rfd = -(rfd > 0);
  long rfd_use = (rfd & valid_rfd) | (-1 & ~valid_rfd);
  g_rupa_map = (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H,
                             ZEN_PROT_READ, ZEN_MAP_SHARED, rfd_use, 0);

  zen_abi_close((mem_fd & valid_mem) | (-1 & ~valid_mem));
  zen_abi_close((rfd & valid_rfd) | (-1 & ~valid_rfd));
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
  cy = citta_select(y >= CAKKHU_H, CAKKHU_H - 1, cy);

  int map_idx = cy * CAKKHU_W + cx;

  long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
  static zen_u8 dummy = 0;
  zen_u8 *ptr_mem = (zen_u8 *)(((long)(g_membrane_map + map_idx * 4) & valid_mem) | ((long)&dummy & ~valid_mem));
  
  // Membrane RGBA: R(0)=Ojas, B(2)=Phero
  int val_ojas = ptr_mem[0];
  int val_phero = ptr_mem[2];
  int val_scent = 0; // Đã bỏ scent map


  int scent_signed = citta_formula_bipolar_scent(val_scent, SCENT_DEATH_MASK, SCENT_INTEN_MASK);
  int raw_ojas = (val_ojas * CITTA_FORMULA_OJAS_WEIGHT) + val_phero + scent_signed;

  int density = kaya_alaya_get_density(cx, cy);

  int noise = ((cx * 13) ^ (cy * 17) ^ salt) & 3; // 0..3 noise
  int eff_ojas = citta_formula_density_crush(raw_ojas, density, CROWDING_PENALTY_ALPHA, noise);
  return eff_ojas; // A33: Cho phép Ojas âm → Phễu bóng tối tự uốn cong
}

static void io_noop(void) {}

static void io_refresh_membrane(void) {
  int fd = zen_abi_open("/dev/shm/citta_membrane.bin", ZEN_O_RDWR, 0);
  long valid = -(fd > 0);
  int fd_use = (fd & valid) | (-1 & ~valid);
  zen_u8 *n = (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H * 4, ZEN_PROT_READ | ZEN_PROT_WRITE, ZEN_MAP_SHARED, fd_use, 0);
  zen_abi_close(fd_use);
  long n_valid = -((long)n > 0);
  g_membrane_map = (zen_u8 *)(((long)n & n_valid) | ((long)g_membrane_map & ~n_valid));
}

static void io_refresh_rupa(void) {
  int fd = zen_abi_open("/dev/shm/citta_rupa.bin", ZEN_O_RDONLY, 0);
  long valid = -(fd > 0);
  int fd_use = (fd & valid) | (-1 & ~valid);
  zen_u8 *n = (zen_u8 *)zen_abi_mmap(0, CAKKHU_W * CAKKHU_H, ZEN_PROT_READ, ZEN_MAP_SHARED, fd_use, 0);
  zen_abi_close(fd_use);
  long n_valid = -((long)n > 0);
  g_rupa_map = (zen_u8 *)(((long)n & n_valid) | ((long)g_rupa_map & ~n_valid));
}

static void io_retry_all(void) {
  long cond_bad1 = (long)(g_membrane_map == (zen_u8 *)-1);
  long cond_bad2 = (long)(g_membrane_map == (zen_u8 *)0);
  long bad_rupa1 = (long)(g_rupa_map == (zen_u8 *)-1);
  long bad_rupa2 = (long)(g_rupa_map == (zen_u8 *)0);

  long bad_mem   = cond_bad1 | cond_bad2;
  long bad_rupa  = bad_rupa1 | bad_rupa2;

  void (*mem_fns[2])(void) = { io_noop, io_refresh_membrane };
  void (*rupa_fns[2])(void) = { io_noop, io_refresh_rupa };

  mem_fns[bad_mem & 1]();
  rupa_fns[bad_rupa & 1]();
}

void kaya_cakkhu_refresh_io(void) {
  long cond_bad1 = (long)(g_membrane_map == (zen_u8 *)-1);
  long cond_bad2 = (long)(g_membrane_map == (zen_u8 *)0);
  long bad_rupa1 = (long)(g_rupa_map == (zen_u8 *)-1);
  long bad_rupa2 = (long)(g_rupa_map == (zen_u8 *)0);
  long is_bad = cond_bad1 | cond_bad2 | bad_rupa1 | bad_rupa2;

  g_mmap_retry_counter += is_bad;
  long do_retry = is_bad & (long)(g_mmap_retry_counter >= MMAP_RETRY_INTERVAL);
  g_mmap_retry_counter = g_mmap_retry_counter * (1 - (int)do_retry);

  void (*retry_fns[2])(void) = { io_noop, io_retry_all };
  retry_fns[do_retry & 1]();
}

int kaya_cakkhu_read(int cell_idx) {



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

  // ═══════════════════════════════════════════════════════════
  // [EVO-43] Động lực học Tích phân Euler Q4 Fixed-Point
  // v_q4 = vận tốc Q4 (last_step). v_thực = v_q4 >> 4.
  // thrust = Nội Lực (từ Citta metabolism) + Ngoại Lực (gradient + scent + ojas)
  // drag = v_thực (lực cản tỷ lệ thuận 1:1 với vận tốc pixel)
  // Terminal Velocity = thrust pixels/tick (đạt sau ~16 frames)
  // ═══════════════════════════════════════════════════════════
  int internal_force = kaya_alaya_get_mass(cell_idx);
  int v_q4 = (int)kaya_alaya_get_last_step(cell_idx);
  
  // Ngoại Lực 1: Gradient Ojas (chỉ kéo VỀ PHÍA thức ăn, không đẩy ngược)
  int f_gradient = citta_select(diff > 0, diff >> OJAS_FORCE_SHIFT, 0);
  
  // [EVO-43 §8.3] Giác Quan Đêm: Mũi nhạy hơn dưới Ánh Trăng
  int is_lunar_local = -(o_c > 0) & ~(-(o_c > (int)SOLAR_THRESHOLD));
  int eff_phero_shift = PHERO_FORCE_SHIFT
                      - (is_lunar_local & LUNAR_PHERO_BONUS);

  // Ngoại Lực 2: Kích thích mùi Pheromone đồng loại
  int phero_val = kaya_cakkhu_get_phero(cx, cy);
  int f_scent = phero_val >> eff_phero_shift;

  // Ngoại Lực 3: Hưng phấn / Ngộ Độc do Ojas tại chỗ đứng
  // [TRỒI SINH EVO-43 §5.3] o_c ÂM khi đất ngộ độc (Grazing > raw Ojas)
  // → f_ojas_scent ÂM → kiến tự nhiên giảm hưng phấn trên đất chết
  // → Vùng chết Grazing không chỉ trừ bụng mà còn làm tê liệt chân!
  int f_ojas_scent = o_c >> OJAS_SCENT_SHIFT;
  
  int thrust = internal_force + f_gradient + f_scent + f_ojas_scent;
  v_q4 = citta_formula_acceleration_q4(thrust, v_q4, MAX_STEP_Q4);
  
  int step = v_q4 >> 4;
  step = citta_select(step > 0, step, 1); // Đảm bảo luôn lết 1 pixel
  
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

  kaya_alaya_update_position(cell_idx, nx, ny, v_q4);

  // [PB-2] T6 Cannibalism: Gọi hàm Toán SSOT kiểm tra chết đói
  int new_density = kaya_alaya_get_density(nx, ny);
  ret_ojas = citta_formula_t6_cannibalism(best, new_density, KAYA_ZENO_SCAR_FLOOR, T6_PENALTY);

  // [PB-7] Chi phí di chuyển hình sin: thấp ở 2 cực (đói/no), cao ở giữa
  int actual_step = citta_select(no_diff, 1, step);
  int move_cost = actual_step >> 1;  // Simplified: proportional to step
  ret_ojas = ret_ojas - move_cost;

  // [EVO-42] Tăng áp lực chăn thả tại vị trí TƯƠNG LAI (nơi sắp đến)
  // Grazing đã bị vô hiệu hóa trong Phase 1 Membrane.


  return ret_ojas;
}

void kaya_kamma_render(int state) { (void)state; }

// [EVO-46 §8.2] Holographic Projection: C++ trực tiếp in hình lên Màng
void kaya_kamma_render_membrane(int active_cells) {
    long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
    if (!valid_mem) return; // [BYPASS_BRANCH] A49 return sớm khi mmap chưa sẵn sàng
    
    for (int i = 0; i < active_cells; i++) {
        unsigned short cx, cy;
        kaya_alaya_get_coords(i, &cx, &cy);
        int mass = kaya_alaya_get_mass(i);
        int is_queen = kaya_alaya_is_queen(i);
        
        int radius = (int)kaya_alaya_get_radius(i);  // [EVO-45 §4]
        int queen_mask = -(is_queen >= 2);
        int hurt_mask = -(mass <= 0);
        
        // [EVO-45 §2.4] Vẽ vùng vuông bán kính radius lên Màng (Bounded iteration, max 9x9)
        for (int ry = -radius; ry <= radius; ry++) {
            for (int rx = -radius; rx <= radius; rx++) {
                int px = (int)cx + rx;
                int py = (int)cy + ry;
                // Clamp biên (Branchless)
                px = citta_select(px < 0, 0, px);
                px = citta_select(px >= CAKKHU_W, CAKKHU_W - 1, px);
                py = citta_select(py < 0, 0, py);
                py = citta_select(py >= CAKKHU_H, CAKKHU_H - 1, py);
                
                int map_idx = py * CAKKHU_W + px;
                zen_u8* pixel = g_membrane_map + map_idx * 4;
                
                pixel[3] = 255;  // Body Trail (Kênh A)
                pixel[2] = citta_select(queen_mask, 255, pixel[2]);  // Queen (Kênh B)
                pixel[1] = citta_select(hurt_mask, 255, pixel[1]);   // Hurt (Kênh G)
            }
        }
    }
}

// [EVO-46 §8.3] Parabol Decay LUT: f(x) = x - isqrt(x)
static const zen_u8 DECAY_LUT[256] = {
    0, 0, 0, 0, 2, 2, 3, 4, 5, 6, 6, 7, 8, 9, 10, 11, 12, 12, 13, 14, 15, 16, 17, 18, 19, 20, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240
};

// [EVO-46 §8.3] Pure C++ Cellular Automata (Diffusion & Parabol Decay)
void citta_membrane_ca_step() {
    long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
    if (!valid_mem) return; // [BYPASS_BRANCH]
    
    zen_u32* mem32 = (zen_u32*)g_membrane_map;
    
    static zen_u32 buffer[CAKKHU_W * CAKKHU_H];
    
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
            // (Vì Center giữ lại 3/4, cho đi 1/4 chia đều 4 hướng = 1/16)
            zen_u32 rb_in = (rb_sum >> 4) & 0x00FF00FF;
            zen_u32 ga_in = (ga_sum >> 4) & 0x00FF00FF;
            
            zen_u32 c_rb = c & 0x00FF00FF;
            zen_u32 c_ga = (c >> 8) & 0x00FF00FF;
            zen_u32 c_34_rb = c_rb - ((c_rb >> 2) & 0x00FF00FF);
            zen_u32 c_34_ga = c_ga - ((c_ga >> 2) & 0x00FF00FF);
            
            zen_u32 final_rb = (c_34_rb + rb_in) & 0x00FF00FF;
            zen_u32 final_ga = (c_34_ga + ga_in) & 0x00FF00FF;
            
            zen_u32 mixed = final_rb | (final_ga << 8);
            zen_u8 ch0 = DECAY_LUT[(mixed      ) & 0xFF];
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
}

// Băng bịt Linker (memset) do cấm C Stdlib
void *memset(void *dest, int val, unsigned long len) {
  unsigned char *ptr = (unsigned char *)dest;
  while (len-- > 0)
    *ptr++ = val;
  return dest;
}

// [EVO-46] Đọc Ojas từ kênh R (0) của Membrane
int kaya_cakkhu_get_ojas(unsigned short cx, unsigned short cy) {
  int map_idx = cy * CAKKHU_W + cx;
  long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
  static zen_u8 dummy = 0;
  zen_u8 *ptr_mem = (zen_u8 *)(((long)(g_membrane_map + map_idx * 4) & valid_mem) | ((long)&dummy & ~valid_mem));
  return ptr_mem[0];
}

// [EVO-46] Đọc Pheromone từ kênh B (2) của Membrane
int kaya_cakkhu_get_phero(unsigned short cx, unsigned short cy) {
  int map_idx = cy * CAKKHU_W + cx;
  long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
  static zen_u8 dummy = 0;
  zen_u8 *ptr_mem = (zen_u8 *)(((long)(g_membrane_map + map_idx * 4) & valid_mem) | ((long)&dummy & ~valid_mem));
  return ptr_mem[2];
}

int kaya_cakkhu_get_scent(unsigned short cx, unsigned short cy) { return 0; }

// [EVO-46 §8.2] Necromone: Kiến chết in mùi xác vào Channel G
void kaya_cakkhu_set_scent(int cell_idx, unsigned char val) {
    long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
    if (!valid_mem) return; // [BYPASS_BRANCH] A49 return sớm khi mmap chưa sẵn sàng
    unsigned short cx, cy;
    kaya_alaya_get_coords(cell_idx, &cx, &cy);
    int map_idx = cy * CAKKHU_W + cx;
    // Ghi Necromone vào Kênh G (1)
    g_membrane_map[map_idx * 4 + 1] = val;
}
void kaya_cakkhu_decay_scent(int decay_rate) { (void)decay_rate; }
int kaya_cakkhu_get_courtship(unsigned short cx, unsigned short cy) { return 0; }
void kaya_cakkhu_decay_courtship(int decay_rate) { (void)decay_rate; }
void kaya_cakkhu_set_grazing(int cell_idx, unsigned char val) { (void)cell_idx; (void)val; }
void kaya_cakkhu_set_courtship(int cell_idx, unsigned char val) { (void)cell_idx; (void)val; }

#ifdef __cplusplus
}
#endif
