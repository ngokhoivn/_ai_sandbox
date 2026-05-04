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
  // [PB-7] Con mới sinh bắt đầu thai kỳ (Cell Cycle G1 Checkpoint)
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER] =
      static_cast<Byte>(citta_select(do_birth, zen::matrix::physiology::GESTATION_TICKS,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER]));
  // [PB-7] Bảo tồn active_segments cho thai nhi để giữ vững Fractal Tree
  Byte q_segments = genome::mandala_grid[queen_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SEGMENTS];
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SEGMENTS] =
      static_cast<Byte>(citta_select(do_birth, q_segments,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SEGMENTS]));
          
  // [A21 Bảo Toàn] Truyền Túi Noãn Hoàng (63 Reserve) cho con non để không bị chết đói ở tick đầu tiên
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
      static_cast<Byte>(citta_select(do_birth, zen::matrix::physiology::ZENO_SCAR_FLOOR,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]));
  // [EVO-52] Kích thước sơ sinh = 1 pixel (Không ngoại lệ)
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE] =
      static_cast<Byte>(citta_select(do_birth, zen::matrix::physiology::CELL_RADIUS_DEFAULT,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE]));
}

// ─── Ψ_inter Type 2.5: BIRTH SEXUAL INIT ──────────────────────────
// Con sinh ra mang bộ gen lai tạo (Crossover) từ Mẹ và Partner (dựa vào mùi Courtship)
inline void birth_sexual_init(int child_idx, int mother_idx, int do_birth, int courtship_smell) {
  int partner_idx = (mother_idx + courtship_smell) % genome::active_cell_count;
  
  Byte mother_scar = genome::mandala_grid[mother_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
  Byte partner_scar = genome::mandala_grid[partner_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_TENSION];
  Byte scar_mask = mother_scar ^ partner_scar;
  
  // Tạo child DNA tạm thời
  alignas(zen::matrix::topology::CELL_ALIGNMENT_SIZE) genome::SoulboundDNA temp_child = {};
  citta_formula_crossover((unsigned char*)&temp_child, 
                          (const unsigned char*)&genome::mandala_grid[partner_idx], 
                          (const unsigned char*)&genome::mandala_grid[mother_idx], 
                          scar_mask);
                          
  // Ghi đè vào Grid nếu do_birth
  unsigned long long *cr = (unsigned long long *)&genome::mandala_grid[child_idx];
  unsigned long long *tr = (unsigned long long *)&temp_child;
  for (unsigned int k = 0; k < (zen::matrix::topology::CELL_ALIGNMENT_SIZE / sizeof(unsigned long long)); ++k) {
    cr[k] = citta_select_ull(do_birth, tr[k], cr[k]);
  }
  
  // Cài đặt thông số sinh học (Tánh Không khởi thủy cho Sẹo và Năng lượng)
  Byte m_gen = genome::mandala_grid[mother_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN];
  
  // [EVO-51 §4] Kế thừa Epigenetic (Scar_bố_mẹ -> Gen_con)
  int epigenetic_load = ((int)mother_scar >> 4) + ((int)partner_scar >> 4); // [BYPASS_MAGIC] EPIGENETIC_SHIFT = 4
  int raw_next_gen = (int)m_gen + 1 + epigenetic_load;
  
  Byte next_gen = static_cast<Byte>(citta_select(raw_next_gen < zen::matrix::topology::VOID_FILLED, raw_next_gen, zen::matrix::topology::VOID_FILLED));
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN] = 
      static_cast<Byte>(citta_select(do_birth, next_gen, genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN]));
      
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER] =
      static_cast<Byte>(citta_select(do_birth, zen::matrix::physiology::GESTATION_TICKS,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_BIRTH_TIMER]));
          
  Byte q_segments = genome::mandala_grid[mother_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SEGMENTS];
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SEGMENTS] =
      static_cast<Byte>(citta_select(do_birth, q_segments,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SEGMENTS]));
          
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
      static_cast<Byte>(citta_select(do_birth, zen::matrix::physiology::ZENO_SCAR_FLOOR,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]));
  // [EVO-52] Kích thước sơ sinh = 1 pixel (Không ngoại lệ)
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE] =
      static_cast<Byte>(citta_select(do_birth, zen::matrix::physiology::CELL_RADIUS_DEFAULT,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE]));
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

// ─── Ψ_inter Type 5: TROPHALLAXIS + CANNIBALISM ──────────────────
// [EVO-56] Fick's Law rời rạc + Necromass Ecology.
// Nếu hàng xóm SỐNG (Gen>0): Chia sẻ Reserve (Trophallaxis).
// Nếu hàng xóm CHẾT (Gen==0): Gặm Size, Hấp thụ Scar (Cannibalism).
inline void trophallaxis_share(int my_idx, int neighbor_idx, int apply) {
  int my_res = static_cast<int>(
      genome::mandala_grid[my_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]);
  int nb_res = static_cast<int>(
      genome::mandala_grid[neighbor_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC]);

  // [EVO-56 §3.1] Đọc Gen của hàng xóm — Phân Lập Biên Giới
  int nb_gen = static_cast<int>(
      genome::mandala_grid[neighbor_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_GEN]);
  int is_corpse = -(nb_gen == 0);   // 0xFFFFFFFF nếu xác, 0 nếu sống
  int is_alive = ~is_corpse;

  // ═══ NHÁNH 1: Trophallaxis (Hàng xóm SỐNG) ═══
  // [EVO-43 §8.2] Nocturnal shift giữ nguyên
  unsigned short mx = 0, my_y = 0;
  kaya_alaya_get_coords(my_idx, &mx, &my_y);
  int local_ojas = kaya_cakkhu_get_ojas(mx, my_y);
  int is_local_lunar = -(local_ojas > 0)
                     & ~(-(local_ojas > (int)zen::matrix::physiology::SOLAR_THRESHOLD));
  int effective_shift = zen::matrix::physiology::TROPHALLAXIS_SHIFT
                      - (is_local_lunar & zen::matrix::physiology::LUNAR_TROPHALLAXIS_BONUS);

  int transfer = citta_formula_trophallaxis(my_res, nb_res, effective_shift);
  transfer = transfer & apply & is_alive;  // CẤM chia sẻ nếu xác chết
  int res_my_troph = citta_clamp(my_res - transfer, 0, (int)zen::matrix::topology::VOID_FILLED);
  int res_nb_troph = citta_clamp(nb_res + transfer, 0, (int)zen::matrix::topology::VOID_FILLED);

  // ═══ NHÁNH 2: Cannibalism (Hàng xóm CHẾT) ═══
  int nb_size = static_cast<int>(
      genome::mandala_grid[neighbor_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE]);
  int nb_scar = static_cast<int>(
      genome::mandala_grid[neighbor_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR]);
  int my_scar = static_cast<int>(
      genome::mandala_grid[my_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR]);

  // [EVO-56 §3.2] Gặm sinh khối: 9.Siz(xác) → 2.Res(bản thân)
  constexpr int BITE_SIZE = 2;  // [BYPASS_MAGIC] Gặm 2 pixel/tick
  int meat_bite = citta_clamp(nb_size, 0, BITE_SIZE) & apply & is_corpse;
  int res_my_can = citta_clamp(my_res + meat_bite, 0, (int)zen::matrix::topology::VOID_FILLED);
  int size_nb_can = citta_clamp(nb_size - meat_bite, 0, (int)zen::matrix::topology::VOID_FILLED);

  // [EVO-56 §3.3] Vòng Xoáy Tang Tóc: 3.Sca(xác) → 3.Sca(bản thân)
  constexpr int GRIEF_SHIFT = 3;  // [BYPASS_MAGIC] Nhận 1/8 Sẹo của xác
  int trauma_bite = (nb_scar >> GRIEF_SHIFT) & apply & is_corpse;
  int scar_my_can = citta_clamp(my_scar + trauma_bite, 0, (int)zen::matrix::topology::VOID_FILLED);

  // ═══ GHI KẾT QUẢ: citta_select O(1) chọn nhánh ═══
  // Reserve bản thân: Cannibalism hoặc Trophallaxis
  genome::mandala_grid[my_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
      static_cast<Byte>(citta_select(is_corpse, res_my_can, res_my_troph));

  // Reserve hàng xóm: Xác không đổi, Sống nhận transfer
  genome::mandala_grid[neighbor_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
      static_cast<Byte>(citta_select(is_corpse, nb_res, res_nb_troph));

  // Size hàng xóm: Xác bị gặm, Sống không đổi
  genome::mandala_grid[neighbor_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SIZE] =
      static_cast<Byte>(citta_select(is_corpse, size_nb_can, nb_size));

  // Scar bản thân: Cannibalism hấp thụ Grief, Trophallaxis không đổi
  genome::mandala_grid[my_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_SCAR] =
      static_cast<Byte>(citta_select(is_corpse, scar_my_can, my_scar));
}

} // namespace intercellular
} // namespace zen
