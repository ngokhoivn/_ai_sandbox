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
extern "C" void kaya_cakkhu_set_ojas(int ojas);
extern "C" void kaya_cakkhu_init(int max_cells, void *retina_ptr);
extern "C" void kaya_alaya_register(int cell_idx);
extern "C" void kaya_alaya_set_mass(int cell_idx, short mass);
extern "C" void kaya_alaya_set_queen(int cell_idx, int is_queen);
extern "C" void kaya_alaya_clear_all_queens();
extern "C" void kaya_alaya_init(int max_cells);

extern "C" int kaya_alaya_get_mass(int cell_idx);
extern "C" void kaya_alaya_unregister(int cell_idx);
extern "C" int kaya_spawn_from_shm(int max_cells); // [G8] Spawn Queen từ SHM
extern "C" void kaya_cakkhu_noop(int cell_idx);
extern "C" void kaya_cakkhu_noop_spawn(int child_idx, int parent_idx);
extern "C" void kaya_alaya_spawn_child(int child_idx, int parent_idx);
extern "C" void kaya_cakkhu_set_scent(int cell_idx, unsigned char val);
extern "C" int kaya_cakkhu_get_ojas(unsigned short cx, unsigned short cy);
extern "C" int kaya_cakkhu_get_phero(unsigned short cx, unsigned short cy);
extern "C" int kaya_cakkhu_get_scent(unsigned short cx, unsigned short cy);
extern "C" int kaya_alaya_get_density(unsigned short cx, unsigned short cy);
extern "C" void kaya_alaya_get_coords(int cell_idx, unsigned short *x, unsigned short *y);
extern "C" void kaya_kamma_render(void *raw_grid);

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
  // Lần đầu (EEPROM trống): pread64 = 0 → scatter giữ nguyên.
  zen::genome::dna_load_from_eeprom();

  // [CP-3.1] Kiểm tra EEPROM có data hợp lệ không
  // Cell 0 DNA == 0 → EEPROM trống → spawn fresh Queen.
  // Cell 0 DNA != 0 → EEPROM hợp lệ → BỎ QUA spawn, dùng retina EEPROM.
  unsigned long long *cell0_raw = (unsigned long long *)&zen::genome::mandala_grid[0];
  unsigned long long cell0_or = 0;
  for (unsigned int k = 0; k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE / sizeof(unsigned long long)); ++k) {
    cell0_or |= cell0_raw[k];
  }
  int eeprom_empty = (cell0_or == 0);

  // [G8] Spawn Queens từ MediaPipe landmarks (nếu SHM tồn tại)
  // CHỈ spawn khi EEPROM trống (lần đầu). A33: function pointer dispatch.
  int (*spawn_fns[2])(int) = {[](int) -> int { return 0; }, kaya_spawn_from_shm};
  int spawned_segments = spawn_fns[eeprom_empty & 1](zen::genome::active_cell_count);
  zen::genome::active_segments = citta_select(
      (spawned_segments > 0) & eeprom_empty, spawned_segments, 1);

  // INV-A17-V2: init 1 lần tại boot từ giá trị động thay vì gõ cứng
  zen::genome::active_fan_out = dynamic_fan_out;
  zen::genome::min_viable_depth =
      1 + dynamic_fan_out; // Đảm bảo tồi thiểu 1 node cha và đàn con của nó
                           // sống sót
  zen::genome::active_depth = dynamic_depth;

  // ════════════════════════════════════════════════════════════════
  // [G9v2] SEED DISPERSAL: F0 gieo N hạt F1, F0 tiếp tục sống
  // F0 = hạt giống (EEPROM). F1 = sinh trắng (A28).
  // F0 sống cùng F1, cạnh tranh công bằng bằng Ojas tự nhiên.
  // Ouroboros: S3v2 lưu Queen mạnh nhất (F0 hoặc F1) → reboot.
  // Sandbox: 30042026_G9v2_face_spotlight.md §I
  // ════════════════════════════════════════════════════════════════
  {
    int seg_size = zen::genome::active_cell_count / zen::genome::active_segments;
    // CHỈ seed khi EEPROM trống. Khi reload: giữ nguyên quần thể từ EEPROM.
    int seed_limit = zen::genome::active_segments * eeprom_empty;
    for (int q = 0; q < seed_limit; ++q) {
      int root_idx = q * seg_size;
      zen::intercellular::birth_zero_init(root_idx, 0, 1);
      
      // [AIP-7 FIX] Yolk cho Nữ Hoàng nguyên thủy: 
      // Nếu không có Yolk, Queen kẹt ở 1 hạt mãi mãi khi Ojas = 0.
      zen::genome::mandala_grid[root_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] = zen::matrix::topology::VOID_FILLED;
      // [PB-7] F0 đã trưởng thành, birth_timer = 0 (sẵn sàng đẻ ngay)
      zen::genome::mandala_grid[root_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER] = 0;
      
      kaya_alaya_register(root_idx);
    }
  }

  for (int i = 0; i < zen::genome::active_cell_count; ++i) {

    // [PHA 4.5] Đăng ký density CHỈ cho cell sống (FIX LỖ HỔNG 3)
    zen::Byte dna_or = 0;
    for (int b = 0; b < (int)sizeof(zen::genome::SoulboundDNA); ++b) {
      dna_or |= ((zen::Byte *)&zen::genome::mandala_grid[i])[b];
    }
    int is_alive = (dna_or != 0);
    if (is_alive) { // [BYPASS_BRANCH] Death Gate đăng ký
      kaya_alaya_register(i);
    }
  }
  zen::syscall::write(zen::matrix::system::SYS_STDERR, "[B3] EEPROM OK\n",
                      zen::matrix::debug::BEACON_LEN_B3);


}
} // namespace zen::samsara
