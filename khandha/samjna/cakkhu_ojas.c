// @dukkha: Mắt chỉ nhìn mặt đất.
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "khandha/vijnana/cytoplasm_dich_bao.h"
#include "khandha/khandha_mmap_bridge.h"

// §G.1 — MẮT (Cakkhu) — Đọc Ojas (Thức ăn / Mặt đất)
static int read_effective_ojas(int x, int y, int salt) {
  // [EVO-49 #49] Coordinate Clamp (SSOT)
  int cx = citta_formula_coord_clamp(x, CAKKHU_W);
  int cy = citta_formula_coord_clamp(y, CAKKHU_H);

  int map_idx = (cy * CAKKHU_W + cx) * LOKA_CHANNELS;

  long valid_loka =
      -(((long)g_loka_map != -1) & ((long)g_loka_map != 0));
  static zen_u8 dummy[LOKA_CHANNELS] = {0};
  zen_u8 *ptr_loka =
      (zen_u8 *)(((long)(g_loka_map + map_idx) & valid_loka) |
                 ((long)dummy & ~valid_loka));

  // [EVO-76] Đọc Nhiệt (Ojas) từ kênh R của Loka Matrix
  int eff_ojas = ptr_loka[LOKA_R_OJAS];
  
  int density = alaya_get_density(cx, cy);
  int noise = ((cx * 13) ^ (cy * 17) ^ salt) & 3; // 0..3 noise
  int weighted_ojas = citta_formula_ojas_weighted(eff_ojas);
  return citta_formula_density_crush(weighted_ojas, density,
                                     CROWDING_PENALTY_ALPHA, noise);
}

// [EVO-76] Đọc Ojas từ kênh R của Loka
int indriya_cakkhu_get_ojas(unsigned short cx, unsigned short cy) {
  int map_idx = (cy * CAKKHU_W + cx) * LOKA_CHANNELS;
  long valid_loka =
      -(((long)g_loka_map != -1) & ((long)g_loka_map != 0));
  static zen_u8 dummy[LOKA_CHANNELS] = {0};
  zen_u8 *ptr_loka =
      (zen_u8 *)(((long)(g_loka_map + map_idx) & valid_loka) |
                 ((long)dummy & ~valid_loka));
  return ptr_loka[LOKA_R_OJAS];
}

int indriya_cakkhu_read_ojas_exported(int x, int y, int salt) {
  return read_effective_ojas(x, y, salt);
}

#ifdef __cplusplus
}
#endif
