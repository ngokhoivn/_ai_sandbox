// @dukkha: Nhục thể Kaya là bài giải cho sự hiện diện của thần thức trong thế giới vật lý.
#include "ssot_constants.hpp"
#include "ssot_structs.hpp"

#ifdef __cplusplus
extern "C" {
#endif

// Huyết mạch truyền Lực Căng từ Cakkhu/Srotra thành xung điện thô
int32_t nadi_vedana_transmit(int32_t raw_signal, int32_t attenuation_factor) {
    // Dùng int64_t chống tràn bộ nhớ trước khi clamp (Widening Cast)
    int64_t amplified = (int64_t)raw_signal * attenuation_factor;
    int32_t max_val = 65535;
    
    int32_t over_max = -(amplified > max_val);
    int32_t under_min = -(amplified < -max_val);
    
    // Cắt biên tĩnh 2 đầu
    int32_t result = (over_max & max_val) | (~over_max & (int32_t)amplified);
    return (under_min & -max_val) | (~under_min & result);
}

#ifdef __cplusplus
}
#endif
