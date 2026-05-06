// @dukkha: Máy chém Naraka bắt buộc khai báo nỗi đau.
#pragma once
#include "alaya_vijnana.hpp"
#include "chetana_dvara.hpp"
#include "karma_sankhara.hpp"
#include "karma_intercellular.hpp"
#include "prajna_ganita.hpp"

extern "C" long viveka_gabhira_v2(void **out_grid, int *out_fan_out,
                                  int *out_depth);
extern "C" int kaya_cakkhu_read(int cell_idx);
extern "C" int kaya_cakkhu_read_ojas(int cell_idx);
extern "C" void kaya_kamma_execute_movement(int cell_idx, int amplitude, int internal_force);
extern "C" void kaya_cakkhu_refresh_io(void);
extern "C" void kaya_kamma_set_ojas(int ojas);
extern "C" void kaya_cakkhu_init(int max_cells, void *retina_ptr);
extern "C" void kaya_alaya_register(int cell_idx);
extern "C" void kaya_alaya_unregister(int cell_idx);
extern "C" void kaya_alaya_update_position(int cell_idx, int nx, int ny, int v_q4);
extern "C" void kaya_alaya_set_mass(int cell_idx, short mass);
extern "C" void kaya_alaya_set_reserve(int cell_idx, unsigned char reserve);
extern "C" void kaya_alaya_set_tension(int cell_idx, unsigned char tension);
extern "C" void kaya_alaya_set_scar(int cell_idx, unsigned char scar);
extern "C" void kaya_alaya_set_gen(int cell_idx, unsigned char gen);
extern "C" void kaya_alaya_set_radius(int cell_idx, unsigned char radius);
extern "C" void kaya_alaya_set_queen(int cell_idx, int is_queen);
extern "C" int kaya_alaya_is_queen(int cell_idx);
extern "C" void kaya_alaya_clear_all_queens();
extern "C" void kaya_alaya_init(int max_cells);

extern "C" int kaya_alaya_get_mass(int cell_idx);
extern "C" void kaya_alaya_unregister(int cell_idx);
extern "C" int kaya_spawn_from_shm(int max_cells); // [G8] Spawn Queen từ SHM
extern "C" int kaya_get_spawn_count(void);
extern "C" void kaya_cakkhu_noop(int cell_idx);
extern "C" void kaya_cakkhu_noop_spawn(int child_idx, int parent_idx);
extern "C" void kaya_alaya_spawn_child(int child_idx, int parent_idx);
extern "C" void kaya_kamma_set_scent(int cell_idx, unsigned char val);
extern "C" int kaya_cakkhu_get_ojas(unsigned short cx, unsigned short cy);
extern "C" int kaya_cakkhu_get_phero(unsigned short cx, unsigned short cy);
extern "C" int kaya_cakkhu_get_water(unsigned short cx, unsigned short cy);
extern "C" int kaya_cakkhu_get_scent(unsigned short cx, unsigned short cy);
extern "C" void kaya_kamma_decay_scent(int decay_rate);
extern "C" int kaya_alaya_get_density(unsigned short cx, unsigned short cy);
extern "C" void kaya_alaya_get_coords(int cell_idx, unsigned short *x, unsigned short *y);
extern "C" void kaya_alaya_spawn_at(int cell_idx, unsigned short x, unsigned short y);
extern "C" void kaya_alaya_noop_spawn_at(int cell_idx, unsigned short x, unsigned short y);
extern "C" int kaya_cakkhu_get_courtship(unsigned short cx, unsigned short cy);
extern "C" void kaya_kamma_set_scent(int cell_idx, unsigned char val);
extern "C" void kaya_kamma_set_courtship(int cell_idx, unsigned char val);
extern "C" void kaya_kamma_set_grazing(int cell_idx, unsigned char val);
extern "C" void kaya_kamma_decay_courtship(int decay_rate);
extern "C" void kaya_kamma_render(void *raw_grid);
extern "C" void kaya_kamma_render_membrane(int active_cells);
extern "C" void kaya_kamma_ca_step(void);

// [TH-001] KIỂM TOÁN TÓAN HỌC (Checksum Dấu Ấn Tự Sinh)
static inline bool is_frame_intact(const zen::Byte *frame) {
  zen::Byte checksum = 0;
  for (int i = 0; i < zen::matrix::topology::CHECKSUM_OFFSET; ++i) {
    checksum ^= frame[i];
  }
  return checksum == frame[zen::matrix::topology::CHECKSUM_OFFSET];
}

namespace zen::medulla {
inline void ignite_medulla() {
  namespace D = zen::matrix::domain;

  genome::dna_load_from_eeprom();
  zen::tension::on_birth();

  register_route(static_cast<Byte>(D::VEDANA), zen::matrix::opcode::CHAT_UPDATE,
                 kriya::kriya_vedana_update);
  register_route(static_cast<Byte>(D::VEDANA), zen::matrix::opcode::CHAT_DEFEND,
                 kriya::kriya_vedana_chat);
  register_route(static_cast<Byte>(D::VEDANA), zen::matrix::opcode::CHAT_CONTEXT,
                 kriya::kriya_vedana_context);

  register_route(static_cast<Byte>(D::MANAS), zen::matrix::opcode::CHAT_UPDATE,
                 kriya::kriya_manas_update);

  // Vikalpa Rupture băm qua màng Không Tánh
  register_route(static_cast<Byte>(D::VIKALPA), zen::matrix::opcode::KRIYA_INGEST,
                 kriya::kriya_vikalpa_rupture);

  // [G9] Route Ojas STDIN đã bị xóa. Ojas đến từ Pheromone Map spatial (kaya_cakkhu_read).
}
} // namespace zen::medulla

namespace zen::samsara {

  // [EVO-53] Hibernate — C++ tự quản lý ghi đĩa
  extern "C" void kaya_alaya_save_matrix(int fd, int max_cells, long offset);
  extern "C" void kaya_alaya_load_matrix(int fd, int max_cells, long offset);

  inline void hibernate_snapshot() {
      // Layout: [8 bytes Cell Count] + [N × 32 bytes DNA] + [N × sizeof(AlayaState) Kaya]
      int fd = zen::syscall::open("state/hibernate.bin",
                                  ZEN_O_WRONLY |
                                  ZEN_O_CREAT |
                                  ZEN_O_TRUNC,
                                  0644);
      int cond_fd = -(fd > 0);
      int safe_fd = citta_select(cond_fd, fd, -1);
      
      // Phần 1: Header (số lượng cell)
      long capacity = zen::genome::max_cell_capacity;
      zen::syscall::write(safe_fd, &capacity, sizeof(long));
      
      // Phần 2: DNA Arena (Citta)
      long dna_bytes = capacity * sizeof(zen::genome::SoulboundDNA);
      zen::syscall::write(safe_fd, zen::genome::mandala_grid, dna_bytes);
      
      // Phần 3: Kaya State (Cytoplasm — tọa độ, mass, radius, v.v.)
      kaya_alaya_save_matrix(safe_fd, (int)capacity, sizeof(long) + dna_bytes);
      
      zen::syscall::close(safe_fd);
      zen::syscall::write(zen::matrix::system::SYS_STDERR, "[H] HIBERNATE OK\n", sizeof("[H] HIBERNATE OK\n") - 1);
  }

  inline int hibernate_restore() {
      int fd = zen::syscall::open("state/hibernate.bin", ZEN_O_RDONLY, 0);
      int is_ok = -(fd > 0);
      int safe_fd = citta_select(is_ok, fd, -1);
      
      // Đọc Header
      long saved_capacity = 0;
      zen::syscall::read(safe_fd, &saved_capacity, sizeof(long));
      int match = -(saved_capacity == zen::genome::max_cell_capacity);
      
      // Phần 1: DNA Arena
      long dna_bytes = saved_capacity * sizeof(zen::genome::SoulboundDNA);
      // Chỉ đọc nếu match (safe_fd = -1 nếu không match, pread sẽ fail gracefully)
      int read_fd = citta_select(match & is_ok, safe_fd, -1);
      zen::syscall::read(read_fd, zen::genome::mandala_grid, dna_bytes);
      
      // Phần 2: Kaya Cytoplasm
      kaya_alaya_load_matrix(read_fd, (int)saved_capacity, sizeof(long) + dna_bytes);
      
      zen::syscall::close(safe_fd);
      
      // Phần 3: Đăng ký lại density map từ tọa độ đã restore
      // (Density map là Anonymous mmap, không persist → phải rebuild)
      int awaken = (match & is_ok) != 0;
      return awaken;
  }

inline void boot(unsigned long long &w_idx, unsigned long long &r_idx, zen::Byte* stream_buffer) {
  // Đặt non-blocking I/O cho STDIN (0)
  long flags = zen::syscall::fcntl(0, zen::matrix::system::F_GETFL, 0);
  long safe_fd = citta_select(flags != -1, 0, -1);
  long safe_flags = citta_select(flags != -1, flags, 0);
  zen::syscall::fcntl(safe_fd, zen::matrix::system::F_SETFL,
                      safe_flags | zen::matrix::system::NONBLOCK_FLAG);

  // [1] KHỞI ĐỘNG MẠN ĐÀ LA
  zen::genome::dna_init_eeprom_for_mandala();

  // [A17 v2] viveka_gabhira_v2: Cấp phát Page Arena dựa trên RAM vật lý
  // Không dùng MANDALA_MAX_CELLS hardcode.
  int dynamic_fan_out = 0;
  int dynamic_depth = 0;
  zen::genome::active_cell_count = viveka_gabhira_v2(
      (void **)&zen::genome::mandala_grid, &dynamic_fan_out, &dynamic_depth);
  // [APPEND MODE] Lưu dung lượng RAM thực từ viveka TRƯỚC khi ghi đè bởi pop_size
  zen::genome::max_cell_capacity = zen::genome::active_cell_count;

  // [DEBUG BEACON] B1: Sau viveka
  zen::syscall::write(zen::matrix::system::SYS_STDERR, "[B1] VIVEKA OK\n",
                      zen::matrix::debug::BEACON_LEN_B1);

  // [PHA 4] KHỞI ĐỘNG NHÃN CĂN BẰNG ĐỘ PHÂN GIẢI GỐC (NATIVE RESOLUTION)
  // Tính con trỏ retina liền kề sau mandala_grid (mỗi cell chiếm sizeof DNA)
  void *retina_ptr = (void *)((zen::Byte *)zen::genome::mandala_grid +
                              (zen::genome::active_cell_count *
                               sizeof(zen::genome::SoulboundDNA)));
  kaya_cakkhu_init(zen::genome::active_cell_count, retina_ptr);
  kaya_alaya_init(zen::genome::active_cell_count);
  zen::syscall::write(zen::matrix::system::SYS_STDERR, "[B2] CAKKHU OK\n",
                      zen::matrix::debug::BEACON_LEN_B2);

  // [CP-3 — QUEEN GENESIS] Nạp DNA + Retina từ EEPROM
  // Retina scatter trong kaya_cakkhu_init sẽ bị đè bởi data EEPROM cũ.
  // [EVO-53] Ưu tiên Tỉnh Giấc từ Hibernate trước
  int awaken = hibernate_restore();
  // Nếu không tỉnh giấc → Nạp từ EEPROM (Big Bang)
  void (*load_fns[2])() = { zen::genome::dna_load_from_eeprom, [](){} };
  load_fns[awaken & 1]();

  // [CP-3.1] Kiểm tra EEPROM có data hợp lệ không
  // Quét TOÀN BỘ mandala: có bất kỳ cell nào sống → EEPROM hợp lệ.
  // (F0 có thể đã chết trước khi tắt terminal — cell 0 = zero không đại diện.)
  int eeprom_has_life = 0;
  int first_alive_idx = 0;
  for (int i = 0; i < zen::genome::active_cell_count; ++i) {
    unsigned long long *cr = (unsigned long long *)&zen::genome::mandala_grid[i];
    unsigned long long cr_or = 0;
    for (unsigned int k = 0; k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE / sizeof(unsigned long long)); ++k) {
      cr_or |= cr[k];
    }
    int alive = (cr_or != 0);
    // Capture index của cell sống đầu tiên (branchless)
    first_alive_idx = citta_select(alive & (!eeprom_has_life), i, first_alive_idx);
    eeprom_has_life |= alive;
  }
  int eeprom_empty = !eeprom_has_life;

  // [G8] Spawn Queens từ MediaPipe landmarks (nếu SHM tồn tại)
  // CHỈ spawn khi EEPROM trống (lần đầu). A33: function pointer dispatch.
  // Đọc segments từ cell sống đầu tiên (không nhất thiết cell 0)
  int eeprom_segments = (int)zen::genome::mandala_grid[first_alive_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SEGMENTS];
  eeprom_segments = citta_select(eeprom_segments > 0, eeprom_segments, 1);
  int shm_segments = kaya_get_spawn_count();
  
  int (*spawn_fns[2])(int) = {[](int) -> int { return 0; }, kaya_spawn_from_shm};
  int spawned_segments = spawn_fns[eeprom_empty & 1](zen::genome::active_cell_count);

  int actual_spawn = citta_select(spawned_segments > 0, spawned_segments, shm_segments);
  zen::genome::active_segments = citta_select(eeprom_empty, actual_spawn, eeprom_segments);
  // [EVO-14 §FOSSIL] Đảm bảo active_segments không bao giờ là 0 khi load từ EEPROM
  zen::genome::active_segments = citta_select(
      zen::genome::active_segments > 0, zen::genome::active_segments, 1);

  // INV-A17-V2: init 1 lần tại boot từ giá trị động thay vì gõ cứng
  zen::genome::active_fan_out = dynamic_fan_out;
  zen::genome::min_viable_depth =
      1 + dynamic_fan_out; // Đảm bảo tồi thiểu 1 node cha và đàn con của nó
                           // sống sót
  zen::genome::active_depth = dynamic_depth;

  // ════════════════════════════════════════════════════════════════
  // [SEXUAL BIG BANG] F0 = Hàm Init. Gieo 100 con ♂♀ vào Đỉnh Thức Ăn.
  // F0 không phải là sinh vật. Nó là vụ nổ khởi thủy.
  // ════════════════════════════════════════════════════════════════
  int do_boot = -eeprom_empty; // Mask: -1 nếu empty, 0 nếu ko
  
  // Quét Ojas map tìm đỉnh thức ăn
  // [EVO-63 Round 10] Fallback = Tâm bản đồ (208,208) thay vì (0,0)
  unsigned short peak_x = (unsigned short)(zen::matrix::bardo::CAKKHU_W / 2);
  unsigned short peak_y = (unsigned short)(zen::matrix::bardo::CAKKHU_H / 2);
  
  // [EVO-72 §Round 1] Khởi tạo mmap Đọc Ojas Tĩnh/Động từ SHM trước khi quét
  // (Ngăn chặn việc spawn Kiến Chúa vào giữa vùng Không có Ojas dẫn đến chết đói hàng loạt)
  kaya_cakkhu_refresh_io();
  
  int peak_ojas = 0;
  // [EVO-63 Round 10] Quét TOÀN BỘ bản đồ CAKKHU thay vì chỉ 128x128
  unsigned short map_step = (unsigned short)(sizeof(int) * (zen::matrix::topology::INVARIANT_PILLARS >> 1));
  
  for (unsigned short y = 0; y < (unsigned short)zen::matrix::bardo::CAKKHU_H; y += map_step) {
    for (unsigned short x = 0; x < (unsigned short)zen::matrix::bardo::CAKKHU_W; x += map_step) {
      int o = kaya_cakkhu_get_ojas(x, y);
      int better = -(o > peak_ojas);
      peak_x = (unsigned short)citta_select(better, x, peak_x);
      peak_y = (unsigned short)citta_select(better, y, peak_y);
      peak_ojas = citta_select(better, o, peak_ojas);
    }
  }

  // Rải POP con xung quanh đỉnh
  int pop_size = (int)(zen::matrix::topology::CELL_ALIGNMENT_SIZE + zen::matrix::topology::CELL_ALIGNMENT_SIZE + zen::matrix::topology::CELL_ALIGNMENT_SIZE + sizeof(int)); // 32 + 32 + 32 + 4 = 100
  for (int i = 0; i < pop_size; ++i) {
    unsigned long long *cr = (unsigned long long *)&zen::genome::mandala_grid[i];
    for (unsigned int k = 0; k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE / sizeof(unsigned long long)); ++k) {
      // Chỉ zero-init nếu do_boot
      cr[k] = citta_select_ull(do_boot, 0ULL, cr[k]);
    }
    
    // Gen = i + 1, Sex = Gen & 1
    zen::Byte curr_gen = zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
    zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] = 
        static_cast<zen::Byte>(citta_select(do_boot, i + 1, curr_gen));
    
    // [EVO-64 Round 26] ROSE CURVE BOOT: Khai sinh dưới hình dạng Cánh Bướm Khổng Lồ thay vì Lưới
    // Tịnh hóa Máy chém Naraka (Bypass số ma thuật bằng Đại số Kiến trúc)
    // theta = i * 255 * 2 = i * 510 (Rải đều gần hết vòng tròn 0-65535)
    uint16_t theta = (uint16_t)(i * zen::matrix::topology::VOID_FILLED * 2);
    int32_t r_dx = 0, r_dy = 0;
    // k_q4 = INVARIANT_PILLARS (4) << INVARIANT_PILLARS (4) = 64 (4 cánh bướm)
    int32_t k_q4 = (int32_t)(zen::matrix::topology::INVARIANT_PILLARS << zen::matrix::topology::INVARIANT_PILLARS);
    int32_t amplitude = (int32_t)(zen::matrix::physiology::BOOT_OFFSET_DISPERSION >> 1); // 160 / 2 = 80 pixels
    citta_rose_point(&r_dx, &r_dy, theta, k_q4, amplitude);

    // Fallback về tâm nếu không tìm thấy đỉnh Ojas (peak_x/y == 0)
    int safe_peak_x = citta_select(peak_x > 0, (int)peak_x, (int)zen::matrix::bardo::CAKKHU_W >> 1);
    int safe_peak_y = citta_select(peak_y > 0, (int)peak_y, (int)zen::matrix::bardo::CAKKHU_H >> 1);

    int isx = safe_peak_x + r_dx;
    int isy = safe_peak_y + r_dy;
    
    unsigned short sx = (unsigned short)citta_clamp(isx, 0, (int)zen::matrix::bardo::CAKKHU_W - 1);
    unsigned short sy = (unsigned short)citta_clamp(isy, 0, (int)zen::matrix::bardo::CAKKHU_H - 1);

    // Ép Reserve về mức đói (HALF_RESERVE) để kích thích di chuyển
    zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] = 
        (zen::Byte)zen::matrix::physiology::BOOT_RESERVE;

    // [EVO-66 §Trụ3] Khai sinh Màng Tế Bào cho kiến Boot (chống chết hàng loạt lần update đầu)
    int cur_m = (int)zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE];
    zen::genome::mandala_grid[i].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE] =
        (zen::Byte)citta_select((cur_m == 0) | do_boot, (int)zen::matrix::topology::VOID_FILLED, cur_m);

    // [EVO-63 Round 13/14] Đánh thức nhục thể
    // Đồng bộ tọa độ cưỡng bức vào SHM để tránh bị dạt biên do scatter hash
    kaya_alaya_set_mass(i, 1);
    kaya_alaya_set_radius(i, (unsigned char)zen::matrix::physiology::BOOT_RADIUS_INIT); // Kích thước hạt để dễ quan sát
    kaya_alaya_set_reserve(i, zen::matrix::physiology::HALF_RESERVE);
    kaya_alaya_update_position(i, sx, sy, 0); 
    
    void (*spawn[2])(int, unsigned short, unsigned short) = {kaya_alaya_noop_spawn_at, kaya_alaya_spawn_at};
    spawn[do_boot != 0](i, sx, sy);
  }
  
  // Set quần thể khởi thủy
  zen::genome::active_cell_count = citta_select(do_boot, pop_size, zen::genome::active_cell_count);

  for (int i = 0; i < zen::genome::active_cell_count; ++i) {

    // [PHA 4.5] Đăng ký density CHỈ cho cell sống (FIX LỖ HỔNG 3)
    zen::Byte dna_or = 0;
    for (int b = 0; b < (int)sizeof(zen::genome::SoulboundDNA); ++b) {
      dna_or |= ((zen::Byte *)&zen::genome::mandala_grid[i])[b];
    }
    int is_alive = (dna_or != 0);
    if (is_alive) { // [BYPASS_LIFE_DEATH] Death Gate đăng ký
      kaya_alaya_register(i);
    }
  }
  zen::syscall::write(zen::matrix::system::SYS_STDERR, "[B3] EEPROM OK\n",
                      zen::matrix::debug::BEACON_LEN_B3);


}
} // namespace zen::samsara
