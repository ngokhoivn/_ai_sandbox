// @dukkha: Mắt chỉ nhìn mặt đất.
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "kaya/alaya/cytoplasm_dich_bao.h"
#include "kaya/kaya_mmap_bridge.h"

// §G.1 — MẮT (Cakkhu) — Đọc Ojas (Thức ăn / Mặt đất)
static int read_effective_ojas(int x, int y, int salt) {
  // [EVO-49 #49] Coordinate Clamp (SSOT)
  int cx = citta_formula_coord_clamp(x, CAKKHU_W);
  int cy = citta_formula_coord_clamp(y, CAKKHU_H);

  int map_idx = cy * CAKKHU_W + cx;

  long valid_mem =
      -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
  static zen_u8 dummy[4] = {0};
  zen_u8 *ptr_mem =
      (zen_u8 *)(((long)(g_membrane_map + map_idx * 4) & valid_mem) |
                 ((long)dummy & ~valid_mem));

  int dynamic_ojas = ptr_mem[MEMBRANE_R_OJAS];
  
  // [EVO-64] Đọc Ojas Tĩnh (Đồng cỏ) từ Bin Rupa
  long valid_rupa = -(((long)g_rupa_map != -1) & ((long)g_rupa_map != 0));
  zen_u8 *ptr_rupa = (zen_u8 *)(((long)(g_rupa_map + map_idx) & valid_rupa) | ((long)dummy & ~valid_rupa));
  int static_ojas = *ptr_rupa;

  int combined_ojas = citta_max(dynamic_ojas, static_ojas);
  
  int density = kaya_alaya_get_density(cx, cy);
  int noise = ((cx * 13) ^ (cy * 17) ^ salt) & 3; // 0..3 noise
  int weighted_ojas = citta_formula_ojas_weighted(combined_ojas);
  int eff_ojas = citta_formula_density_crush(weighted_ojas, density,
                                             CROWDING_PENALTY_ALPHA, noise);
  return eff_ojas;
}

// [EVO-46] Đọc Ojas từ kênh R (0) của Membrane
int kaya_cakkhu_get_ojas(unsigned short cx, unsigned short cy) {
  int map_idx = cy * CAKKHU_W + cx;
  long valid_mem =
      -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
  static zen_u8 dummy[4] = {0};
  zen_u8 *ptr_mem =
      (zen_u8 *)(((long)(g_membrane_map + map_idx * 4) & valid_mem) |
                 ((long)dummy & ~valid_mem));
  int dynamic = ptr_mem[MEMBRANE_R_OJAS];

  long valid_rupa = -(((long)g_rupa_map != -1) & ((long)g_rupa_map != 0));
  zen_u8 *ptr_rupa = (zen_u8 *)(((long)(g_rupa_map + map_idx) & valid_rupa) | ((long)dummy & ~valid_rupa));
  int static_ojas = *ptr_rupa;

  return citta_max(dynamic, static_ojas);
}

int kaya_cakkhu_read_ojas_exported(int x, int y, int salt) {
  return read_effective_ojas(x, y, salt);
}

#ifdef __cplusplus
}
#endif
