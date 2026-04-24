// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
// 
#ifndef PRATITYA_SAMUTPADA_H
#define PRATITYA_SAMUTPADA_H

#include "rupa_khandha.h"

// ☸️ [KINH TẠNG] PHASE 3: SỢI DÂY PRATĪTYA (DUYÊN KHỞI)
// Tuyệt đối không dùng Hàm Khởi tạo Khát ái (std::vector hay OOP). Đơn thuần là Mảng Tĩnh (Kamma-Niyama).

#define MAX_HETU_INPUTS 8  // HETU: Nhân (Gốc Rễ)
#define MAX_PHALA_OUTPUTS 4 // PHALA: Quả (Kết Cục)

// ☸️ SANKHĀRA NODE (HÀNH - KHỚP THẦN KINH)
// Nơi nghiệp lực (Math Operator) được gieo rắc.
typedef struct {
    uint32_t builtin_opcode; // Luân Hồi Code (Conv, Dense, v.v...)
    
    // Liên kết Duyên Khởi: Tọa độ Dữ liệu Đầu vào (Hetu/Nhân)
    int32_t inputs[MAX_HETU_INPUTS];
    size_t num_inputs;

    // Liên kết Duyên Khởi: Tọa độ Dữ liệu Đầu ra (Phala/Quả)
    int32_t outputs[MAX_PHALA_OUTPUTS];
    size_t num_outputs;

} sankhara_node_t;

// ☸️ VIÑÑĀṆA VESSEL (THỨC - VẬT CHỨA TENSOR)
// Trải qua thảm sát Semantic Death, Vikalpa giờ chỉ còn là Khối dữ liệu Vô ngã.
typedef struct {
    int32_t shape[6];     // Lục Đạo Luân Hồi (6 chiều tối đa) thay vì Vector động
    size_t num_dims;
    
    uint8_t type;         // Bản thể Dữ liệu (FLOAT32, INT8)

    // Mỡ thừa Semantic (Tên Tensors) ĐÃ BỊ TỊCH THU (Anātman)

    // Tọa độ Mù lòa (Avidyā) trỏ thẳng vào Bục BSS Arena.
    // Dữ liệu Vô Thường (Trung gian - Intermediate) có offset = 0.
    size_t arena_offset; 
    size_t weights_bytes;

} vinnana_vessel_t;

// ☸️ LÒ BÁT QUÁI - BỂ CHỨA NGHIỆP TĨNH
#define MAX_VIKALPA_TENSORS 1000
#define MAX_SANKHARA_OPERATORS 500

#ifdef __cplusplus
extern "C" {
#endif

extern vinnana_vessel_t alaya_g_kamma_tensors[MAX_VIKALPA_TENSORS];
extern unsigned long alaya_g_num_tensors;

extern sankhara_node_t alaya_g_kamma_operators[MAX_SANKHARA_OPERATORS];
extern unsigned long alaya_g_num_operators;

#ifdef __cplusplus
}
#endif

#define g_kamma_tensors alaya_g_kamma_tensors
#define g_num_tensors alaya_g_num_tensors
#define g_kamma_operators alaya_g_kamma_operators
#define g_num_operators alaya_g_num_operators

#endif
