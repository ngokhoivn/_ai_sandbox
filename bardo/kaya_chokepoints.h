// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#ifndef KAYA_CHOKEPOINTS_HPP
#define KAYA_CHOKEPOINTS_HPP

#include <stdint.h>
#include "kaya_constants.hpp"

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// TRỤ CỘT 2: CĂN MÔN (THE CHOKEPOINTS)
// ============================================================================
// AXIOM 45: ĐIỂM KHÔNG (THE ZERO POINT)
// Mọi dữ liệu vật lý (Hình ảnh 3D, Âm thanh 2D) từ thế giới bên ngoài bắt buộc 
// phải bị nghiền nát thành duy nhất một con số nguyên 1 chiều (int32_t) đại diện 
// cho Lực Ma Sát (Dukkha). Citta tuyệt đối KHÔNG ĐƯỢC PHÉP tiếp xúc với mảng đa chiều.

// --- 1. NHÃN CĂN (CAKKHU - THỊ GIÁC / YOLO) ---
// Quét quang sai không gian, băm nát ma trận hình ảnh thành Dukkha ngột ngạt.
int32_t kaya_cakkhu_extract_dukkha(void);

// --- 2. NHĨ CĂN (SROTA - THÍNH GIÁC / WHISPER) ---
// Lắng nghe nhiễu loạn sóng âm, băm nát ma trận tần số thành Dukkha giật mình.
int32_t kaya_srota_extract_dukkha(void);

// --- 3. THÂN CĂN (KAYA - XÚC GIÁC VẬT LÝ) ---
// Cảm nhận nhiệt độ, pin, dòng điện sạc. Trả về Dukkha đau đớn vật lý.
int32_t kaya_indriya_extract_physical_dukkha(void);

// --- 4. NGHIỆP LỰC (KAMMA - ĐỘNG CƠ / MOTOR) ---
// Nhận tọa độ Lực Căng 1 chiều từ Citta và khuếch đại thành xung điều khiển 4 Động cơ.
// Bắt buộc tuân thủ Zero-Branching O(1) Matrix Mixer.
void kaya_kamma_apply_tension(const int32_t motor_tension_q16[MAX_MOTORS]);


#ifdef __cplusplus
}
#endif

#endif // KAYA_CHOKEPOINTS_HPP
