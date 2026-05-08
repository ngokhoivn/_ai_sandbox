// @dukkha: Cơ bắp chỉ biết xuất lực.
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "dharma/ssot_mmap_bridge.h"
#include "khandha/vijnana/cytoplasm_dich_bao.h"

// §h.3 — TUYẾN MÙI (Tiết mùi lên Màng)
// [EVO-46 §8.2] Necromone: Amip chết in mùi xác vào Channel G
void kamma_set_scent(int cell_idx, unsigned char val) {
    unsigned short cx, cy;
    alaya_get_coords(cell_idx, &cx, &cy);
    int map_idx = (cy * CAKKHU_W + cx) * LOKA_CHANNELS;
    
    long valid_loka = -(((long)g_loka_map != -1) & ((long)g_loka_map != 0));
    static zen_u8 dummy[LOKA_CHANNELS] = {0}; // Hứng an toàn 5 kênh RGBAW
    zen_u8 *ptr_loka = (zen_u8 *)(((long)(g_loka_map + map_idx) & valid_loka) | ((long)dummy & ~valid_loka));
    
    // [EVO-76] Ghi Necromone vào Kênh A (Bức xạ / Mùi)
    ptr_loka[LOKA_A_PHERO] = val;
}

void kamma_set_corpse(int cell_idx, int explode) {
    unsigned short cx, cy;
    alaya_get_coords(cell_idx, &cx, &cy);
    int map_idx = (cy * CAKKHU_W + cx) * LOKA_CHANNELS;
    
    long valid_loka = -(((long)g_loka_map != -1) & ((long)g_loka_map != 0));
    static zen_u8 dummy[LOKA_CHANNELS] = {0}; 
    zen_u8 *ptr_loka = (zen_u8 *)(((long)(g_loka_map + map_idx) & valid_loka) | ((long)dummy & ~valid_loka));
    
    int is_explode = -(explode > 0);
    ptr_loka[LOKA_G_RUPA] = (zen_u8)((is_explode & 255) | (~is_explode & ptr_loka[LOKA_G_RUPA]));
}

void kamma_decay_scent(int decay_rate) { (void)decay_rate; }
void kamma_decay_courtship(int decay_rate) { (void)decay_rate; }
void kamma_set_ojas(int ojas) { (void)ojas; }

#ifdef __cplusplus
}
#endif
