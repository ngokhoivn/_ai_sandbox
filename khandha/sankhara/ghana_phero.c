// @dukkha: Mũi chỉ ngửi đồng loại.
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "khandha/khandha_mmap_bridge.h"
#include "khandha/vijnana/cytoplasm_dich_bao.h"

// §G.2 — MŨI (Ghana) — Đọc Pheromone (Mùi đồng loại)
static int read_effective_phero(int x, int y, int salt) {
  // [EVO-49 #49] Coordinate Clamp (SSOT)
  int cx = citta_formula_coord_clamp(x, CAKKHU_W);
  int cy = citta_formula_coord_clamp(y, CAKKHU_H);

  int map_idx = (cy * CAKKHU_W + cx) * LOKA_CHANNELS;

  long valid_loka = -(((long)g_loka_map != -1) & ((long)g_loka_map != 0));
  static zen_u8 dummy[LOKA_CHANNELS] = {0};
  zen_u8 *ptr_loka = (zen_u8 *)(((long)(g_loka_map + map_idx) & valid_loka) | ((long)dummy & ~valid_loka));
  
  return ptr_loka[LOKA_A_PHERO];
}

// [EVO-46] Đọc Pheromone từ kênh B (2) của Membrane
int indriya_cakkhu_get_phero(unsigned short cx, unsigned short cy) {
  int map_idx = (cy * CAKKHU_W + cx) * LOKA_CHANNELS;
  long valid_loka = -(((long)g_loka_map != -1) & ((long)g_loka_map != 0));
  static zen_u8 dummy[LOKA_CHANNELS] = {0};
  zen_u8 *ptr_loka = (zen_u8 *)(((long)(g_loka_map + map_idx) & valid_loka) | ((long)dummy & ~valid_loka));
  return ptr_loka[LOKA_A_PHERO];
}

// [EVO-72 §Round 1] Đọc Scent/Courtship từ màng MEMBRANE_A_TRAIL để phục hồi khả năng sinh sản
int indriya_cakkhu_get_scent(unsigned short cx, unsigned short cy) {
  int map_idx = (cy * CAKKHU_W + cx) * LOKA_CHANNELS;
  long valid_loka = -(((long)g_loka_map != -1) & ((long)g_loka_map != 0));
  static zen_u8 dummy[LOKA_CHANNELS] = {0};
  zen_u8 *ptr_loka = (zen_u8 *)(((long)(g_loka_map + map_idx) & valid_loka) | ((long)dummy & ~valid_loka));
  return ptr_loka[LOKA_A_PHERO];
}

int indriya_cakkhu_get_courtship(unsigned short cx, unsigned short cy) {
  return indriya_cakkhu_get_scent(cx, cy);
}

int indriya_cakkhu_read_phero_exported(int x, int y, int salt) {
  return read_effective_phero(x, y, salt);
}

#ifdef __cplusplus
}
#endif
