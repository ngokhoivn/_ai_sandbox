// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#pragma once

#ifndef VEDANA_THO_UAN_HPP
#define VEDANA_THO_UAN_HPP

#include "dharma/ssot_constants.hpp"

// Cấu trúc Sensation (Cảm thọ)
struct VedanaSensation {
    int32_t dukkha_weight; // Trọng lượng Lực Căng (Dương = Khổ, Âm = Lạc)
    int32_t is_pleasant;   // 1 nếu Lạc, 0 nếu Khổ/Xả
    int32_t is_painful;    // 1 nếu Khổ, 0 nếu Lạc/Xả
};

#ifdef __cplusplus
extern "C" {
#endif

// Phân loại Phassa (Xúc) thành Vedana (Thọ)
// Không dùng rẽ nhánh.
struct VedanaSensation vedana_evaluate_phassa(int32_t phassa, int32_t threshold);

// Xử lý Cảm Thọ và Kích hoạt Hồi Máu (INV-CORE-017)
void vedana_process_sensation(struct VedanaSensation* v, int32_t* current_tension);

#ifdef __cplusplus
}
#endif

#endif // VEDANA_THO_UAN_HPP
