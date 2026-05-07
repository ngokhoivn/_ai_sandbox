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

// ─── Ψ_inter Type 1: SHOCKWAVE (ĐÃ BÃI BỎ TỪ EVO-64) ───────────
// Việc bắn sát thương xuyên không gian gây hiệu ứng Ouroboros Cascade lỗi.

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
  // [EVO-66 §Trụ3] Kiến con sinh ra với Màng nguyên vẹn
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE] =
      static_cast<Byte>(citta_select(do_birth, (int)zen::matrix::topology::VOID_FILLED,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE]));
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
  int epigenetic_load = ((int)mother_scar >> zen::matrix::physiology::EPIGENETIC_INHERITANCE_SHIFT) + ((int)partner_scar >> zen::matrix::physiology::EPIGENETIC_INHERITANCE_SHIFT);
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
  // [EVO-66 §Trụ3] Kiến con lai tạo sinh ra với Màng nguyên vẹn
  genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE] =
      static_cast<Byte>(citta_select(do_birth, (int)zen::matrix::topology::VOID_FILLED,
          genome::mandala_grid[child_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_MEMBRANE]));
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
  unsigned short mx = 0, my_y = 0;
  kaya_alaya_get_coords(my_idx, &mx, &my_y);
  int local_ojas = kaya_cakkhu_get_ojas(mx, my_y);
  int effective_shift = zen::matrix::physiology::TROPHALLAXIS_SHIFT;

  int transfer = citta_formula_trophallaxis(my_res, nb_res, effective_shift);
  transfer = transfer & apply & is_alive;  // CẤM chia sẻ nếu xác chết
  int res_my_troph = citta_clamp(my_res - transfer, 0, (int)zen::matrix::topology::VOID_FILLED);
  int res_nb_troph = citta_clamp(nb_res + transfer, 0, (int)zen::matrix::topology::VOID_FILLED);

  // ═══ NHÁNH 2: Cannibalism (Hàng xóm CHẾT) - ĐÃ BÃI BỎ ═══
  // [EVO-64] Việc gặm xác (Cannibalism) đã bị xóa để tránh Quantum Cannibalism Trauma.
  // Xác chỉ để lại Necromass tại chỗ (xử lý ở apoptosis), không còn tương tác liên bào.

  // ═══ GHI KẾT QUẢ: citta_select O(1) chọn nhánh ═══
  // Reserve bản thân: Nếu hàng xóm là xác chết, giữ nguyên my_res (không làm gì).
  // Nếu sống, nhận kết quả Trophallaxis.
  genome::mandala_grid[my_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
      static_cast<Byte>(citta_select(is_corpse, my_res, res_my_troph));

  // Reserve hàng xóm: Nếu là xác, giữ nguyên nb_res. Sống thì nhận transfer.
  genome::mandala_grid[neighbor_idx].shunyata_void[zen::matrix::topology::VOID_OFFSET_EPIGENETIC] =
      static_cast<Byte>(citta_select(is_corpse, nb_res, res_nb_troph));
}

} // namespace intercellular
} // namespace zen
