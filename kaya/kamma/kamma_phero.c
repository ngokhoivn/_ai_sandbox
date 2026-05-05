// @dukkha: Cơ bắp chỉ biết xuất lực.
#ifdef __cplusplus
extern "C" {
#endif

#include "antara_setu.h"
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "kaya/kaya_mmap_bridge.h"
#include "kaya/alaya/cytoplasm_dich_bao.h"

// §h.3 — TUYẾN MÙI (Tiết mùi lên Màng)
// [EVO-46 §8.2] Necromone: Kiến chết in mùi xác vào Channel G
void kaya_kamma_set_scent(int cell_idx, unsigned char val) {
    unsigned short cx, cy;
    kaya_alaya_get_coords(cell_idx, &cx, &cy);
    int map_idx = cy * CAKKHU_W + cx;
    
    long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
    static zen_u8 dummy[4] = {0}; // Hứng an toàn 4 kênh RGBA
    zen_u8 *ptr_mem = (zen_u8 *)(((long)(g_membrane_map + map_idx * 4) & valid_mem) | ((long)dummy & ~valid_mem));
    
    // Ghi Necromone vào Kênh G (Hurt/Tổn thương)
    ptr_mem[MEMBRANE_G_HURT] = val;
}

void kaya_kamma_decay_scent(int decay_rate) { (void)decay_rate; }
void kaya_kamma_decay_courtship(int decay_rate) { (void)decay_rate; }
void kaya_kamma_set_grazing(int cell_idx, unsigned char val) {
    unsigned short cx, cy;
    kaya_alaya_get_coords(cell_idx, &cx, &cy);
    int map_idx = cy * CAKKHU_W + cx;
    
    long valid_mem = -(((long)g_membrane_map != -1) & ((long)g_membrane_map != 0));
    static zen_u8 dummy[4] = {0};
    zen_u8 *ptr_mem = (zen_u8 *)(((long)(g_membrane_map + map_idx * 4) & valid_mem) | ((long)dummy & ~valid_mem));
    
    // Cắn mặt đất: Trừ trực tiếp Ojas từ Kênh R
    int cur = ptr_mem[MEMBRANE_R_OJAS];
    int nxt = cur - (int)val;
    ptr_mem[MEMBRANE_R_OJAS] = (zen_u8)citta_formula_cascade_select(-(nxt < 0), 0, nxt);
}
void kaya_kamma_set_courtship(int cell_idx, unsigned char val) { (void)cell_idx; (void)val; }
void kaya_kamma_set_ojas(int ojas) { (void)ojas; }

#ifdef __cplusplus
}
#endif
