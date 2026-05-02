// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế
// giới vật lý.
#ifndef NADI_CAKKHU_H
#define NADI_CAKKHU_H
#include "kaya/kaya_constants.hpp"

// Xóa bỏ stddef.h, chọc thẳng vào Ultimate Dummy LibC
#include "bardo/zen_math_bridge.h"
#include "bardo/ssot_constants.h"
#include "kaya/pratitya/pratitya_samutpada.hpp"
// =========================================================================
// AXIOM 17: ZERO-HEAP BSS ARENA O(1)
// =========================================================================
extern char caksu_bss_arena[CAKSU_ARENA_MEMORY_LIMIT];
extern size_t caksu_arena_offset;

void *caksu_alloc(size_t size);

// Toàn bộ xương tủy (Structs) đã được rút gọn và quy về Bảng Tu Thư SSOT nội
// bộ:
#include "kaya/kaya_structs.hpp"

// Khối Quang Hợp Điểm Ảnh Nét (Phototropism)
int32_t citta_ema_filter(int32_t current_val, int32_t *last_val, int32_t alpha_q16, int32_t *is_first_run);
void citta_extract_blob_o1(int32_t *graph, int size, int32_t currentGate, int32_t solidMultiplier, int32_t gapTolerance, int32_t *out_min, int32_t *out_max);
void citta_extract_edge_o1(int32_t *vision_buffer, int w, int h, int32_t *hist_x, int32_t *hist_y);

// Khối Trường Ma Sát 2D
void citta_extract_pheromone_map_native(int32_t *vision_buffer, int w, int h, uint8_t *out_phero_map, uint8_t *out_ojas_map);
void citta_phototropism_sense(int32_t *vision_buffer, int w, int h, int32_t *out_x, int32_t *out_y, uint8_t *out_phero_map, uint8_t *out_ojas_map, uint8_t *out_rupa_map);

// Bridge Ouroboros (Bầu Cử Vật Lý)
int kaya_cakkhu_read_pressure(int cell_idx);

#endif
