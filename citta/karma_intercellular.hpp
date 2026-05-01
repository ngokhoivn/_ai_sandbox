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

namespace zen {
namespace intercellular {

// ─── Ψ_inter Type 1: SHOCKWAVE ────────────────────────────
// Cell nổ, bắn Tension vào hàng xóm (Phase 2.5 Death Cascade)
// A21: Σ energy_out ≈ energy_source (bảo toàn)
// A34: target ∈ Neighborhood(source) — chỉ hàng xóm trực tiếp
// INV-INTER-003: Một chiều — source quyết định dựa trên DNA của
//                chính nó, không đọc DNA target trước khi ghi.
inline void shockwave_tension(int target_idx, int energy, int apply) {
  Byte &t = genome::mandala_grid[target_idx]
      .shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
  int nxt = static_cast<int>(t) + (energy * apply);
  // Clamp [0, DEATH_APOPTOSIS_MAX] — tràn = hoại tử tức thì tick sau
  t = static_cast<Byte>(citta_select(
      nxt > zen::matrix::physiology::DEATH_APOPTOSIS_MAX,
      zen::matrix::physiology::DEATH_APOPTOSIS_MAX,
      citta_select(nxt < 0, 0, nxt)));
}

// ─── Ψ_inter Type 2: BIRTH ZERO-INIT ────────────────────────────
// Con sinh ra trong Tánh Không (A28 Sinh Trắng).
// Không thừa kế sẹo (void[1]), không thừa kế căng thẳng (axes).
// Ký ức quần thể nằm ở Không gian (Grid).
// CHỈ nhận 1 thứ duy nhất: Thế hệ (Generation = Queen.gen + 1).
// Điều này vừa để theo dõi phả hệ, vừa để DNA ≠ 0 (được công nhận là ALIVE).
inline void birth_zero_init(int child_idx, int queen_idx, int do_birth) {
  unsigned long long *cr = (unsigned long long *)&genome::mandala_grid[child_idx];
  for (unsigned int k = 0; k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE / sizeof(unsigned long long)); ++k) {
    cr[k] = citta_select_ull(do_birth, 0ULL, cr[k]);
  }
  Byte q_gen = genome::mandala_grid[queen_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
  Byte next_gen = static_cast<Byte>(citta_select(q_gen < zen::matrix::topology::VOID_FILLED, q_gen + 1, zen::matrix::topology::VOID_FILLED));
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] = 
      static_cast<Byte>(citta_select(do_birth, next_gen, 
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN]));
}

// ─── Ψ_inter Type 3: FEEDBACK INDRIYA ────────────────────────────
// Child nạp tín hiệu ngược về Parent (Ouroboros Tree).
inline void feedback_indriya_drawer(int target_idx, int drawer_id, int delta) {
  auto &d = genome::mandala_grid[target_idx].indriya_drawers[drawer_id];
  d = tension::axis_clamp(static_cast<int>(d) + delta);
}

// ─── Ψ_inter Type 4: FEEDBACK PILLAR ────────────────────────────
inline void feedback_invariant_pillar(int target_idx, unsigned drawer_id, int valid_drawer, int pillar_value) {
  Byte &p = genome::mandala_grid[target_idx].invariant_pillars[drawer_id];
  p = static_cast<Byte>(citta_select(valid_drawer, pillar_value, p));
}

} // namespace intercellular
} // namespace zen
