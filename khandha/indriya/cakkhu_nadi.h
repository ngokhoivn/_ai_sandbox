
// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế
// giới vật lý.
#ifndef NADI_CAKKHU_H
#define NADI_CAKKHU_H
#include "khandha/khandha_constants.hpp"

#ifdef __cplusplus
extern "C" {
#endif

// Xóa bỏ stddef.h, chọc thẳng vào Ultimate Dummy LibC
#include "bardo/ssot_constants.h"
#include "bardo/zen_math_bridge.h"
#include "khandha/pratitya/pratitya_samutpada.hpp"
// =========================================================================
// AXIOM 17: ZERO-HEAP BSS ARENA O(1)
// =========================================================================
extern char caksu_bss_arena[CAKSU_ARENA_MEMORY_LIMIT];
extern size_t caksu_arena_offset;

void *caksu_alloc(size_t size);

// Toàn bộ xương tủy (Structs) đã được rút gọn và quy về Bảng Tu Thư SSOT nội
// bộ:
#include "khandha/khandha_structs.hpp"

// Khối Quang Hợp Điểm Ảnh Nét (Phototropism) - Bị phế bỏ Blob Tracking
int32_t citta_ema_filter(int32_t current_val, int32_t *last_val,
                         int32_t alpha_q16, int32_t *is_first_run);

// Khối Trường Ma Sát 2D
void citta_extract_pheromone_map_native(int32_t *vision_buffer, int w, int h,
                                        uint8_t *out_loka_matrix);
void citta_phototropism_sense(int32_t *vision_buffer, int w, int h,
                              uint8_t *out_loka_matrix);

// Bridge Ouroboros (Bầu Cử Vật Lý)
int kaya_cakkhu_read_pressure(int cell_idx);

// [EVO-77 §9] Bounded Instability: Khung truyền Motor Cố Định
#pragma pack(push, 1)
typedef struct {
  uint8_t sync1; // Bắt buộc 0xAA
  uint8_t sync2; // Bắt buộc 0x55
  uint8_t motor_l;
  uint8_t motor_r;
  uint8_t checksum; // XOR 4 byte đầu
} KammaMotorFrame;
#pragma pack(pop)

// [INV-EARTH-024] Máy chém biên dịch: Khung truyền thần kinh phải đúng 5-bytes.
static_assert(sizeof(KammaMotorFrame) == 5,
               "Nervous System Seizure: Motor Frame MUST be exactly 5 bytes "
               "for Double Sync Anchor");

// Cổng phát Motor ra STDOUT
void kaya_kamma_motor_emit(int32_t motor_l, int32_t motor_r);

#ifdef __cplusplus
}
#endif

#endif
