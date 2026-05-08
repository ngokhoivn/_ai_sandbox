// @dukkha: [BYPASS_TENSION] là Băng Keo. Cell A ghi thẳng vào DNA Cell B mà không
// có Chokepoint nào canh cửa. Đây là file duy nhất được phép thực hiện phép ghi
// liên bào (Ψ_inter) — thay thế cái băng dán bẩn bằng Cửa thép.
// ═══════════════════════════════════════════════════════════════
// AIP₇ — Chokepoint Liên Bào (Intercellular Operators Ψ_inter)
// A21 ∩ A29 ∩ A34: Bảo toàn × CAN Bus × Định xứ
// SSOT: docs/EVOLUTION/37_INTERCELLULAR_ALGEBRA.md
//
// Toán tử Liên bào = Cell i ghi vào Cell j (i ≠ j).
// Phân biệt với Nội bào (Ψ_intra) trong karma_sankhara.hpp
// bằng Identity (i == target hay không), KHÔNG bằng biến C++.
// ═══════════════════════════════════════════════════════════════
#pragma once

extern "C" {
  void kaya_alaya_get_coords(int cell_idx, unsigned short *x, unsigned short *y);
  int kaya_cakkhu_get_ojas(unsigned short cx, unsigned short cy);
}

namespace zen {
namespace intercellular {

// ─── Ψ_inter Type 1: BIRTH MITOSIS INIT (Phân Đôi Vô Tính) ───────────
// Sinh sản vô tính: Con sinh ra kế thừa trực tiếp gen của mẹ, không lai tạo.
inline void birth_mitosis_init(int child_idx, int mother_idx, int do_birth) {
  // Trực tiếp copy 100% DNA của mẹ sang con (Sinh sản vô tính)
  unsigned long long *cr = (unsigned long long *)&genome::mandala_grid[child_idx];
  unsigned long long *mr = (unsigned long long *)&genome::mandala_grid[mother_idx];
  for (unsigned int k = 0; k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE / sizeof(unsigned long long)); ++k) {
    cr[k] = citta_select_ull(do_birth, mr[k], cr[k]);
  }
  
  // Cài đặt thông số sinh học 
  Byte m_gen = genome::mandala_grid[mother_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
  Byte mother_scar = genome::mandala_grid[mother_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
  
  // Kế thừa Epigenetic
  int epigenetic_load = ((int)mother_scar >> zen::matrix::physiology::EPIGENETIC_INHERITANCE_SHIFT);
  int raw_next_gen = (int)m_gen + 1 + epigenetic_load;
  
  Byte next_gen = static_cast<Byte>(citta_select(raw_next_gen < zen::matrix::topology::VOID_FILLED, raw_next_gen, zen::matrix::topology::VOID_FILLED));
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] = 
      static_cast<Byte>(citta_select(do_birth, next_gen, genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN]));
      
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_MITOSIS_TIMER] =
      static_cast<Byte>(citta_select(do_birth, zen::matrix::physiology::GESTATION_TICKS,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_MITOSIS_TIMER]));
          
  // Túi Năng Lượng: Tạm gán bằng ZENO_SCAR_FLOOR, sau đó ở `samsara_mitosis.hpp` sẽ chia đôi Reserve từ mẹ
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
      static_cast<Byte>(citta_select(do_birth, zen::matrix::physiology::ZENO_SCAR_FLOOR,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]));
          
  // [EVO-52] Kích thước sơ sinh = 1 pixel
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE] =
      static_cast<Byte>(citta_select(do_birth, zen::matrix::physiology::CELL_RADIUS_DEFAULT,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE]));
          
  // Amip sinh ra với Màng nguyên vẹn
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE] =
      static_cast<Byte>(citta_select(do_birth, (int)zen::matrix::topology::VOID_FILLED,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE]));
}


} // namespace intercellular
} // namespace zen
