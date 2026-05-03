// @dukkha: Đây là cây cầu duy nhất để Kaya có thể truy cập được thư viện toán học thuần túy của Citta. Ngoại đạo không được nhìn thẳng mặt Trời.
#ifndef BARDO_ZEN_MATH_BRIDGE_H
#define BARDO_ZEN_MATH_BRIDGE_H

#include "citta/prajna_ganita.hpp"
#include "citta/formula_registry.hpp"

// BARDO PROXY: Ánh xạ tàn dư C Stdlib về Toán học Citta O(1)
#define memcmp citta_memcmp
#define strcmp citta_strcmp

static inline unsigned long citta_strlen(const char *s) {
    unsigned long len = 0;
    while (s[len]) len++;
    return len;
}

// [EVO-43] Động Lực Học Hạt Bụi (Q4 Fixed-Point Integrator)
// CẤM dùng float. CẤM lệnh rẽ nhánh. Dùng cho Kaya C thuần.
static inline int citta_formula_acceleration_q4(int thrust, int v_q4, int max_q4) {
    // Drag tỉ lệ thuận 1:1 với vận tốc pixel thực (v_q4 >> 4)
    int drag = v_q4 >> 4;
    int accel = thrust - drag;
    int new_v_q4 = v_q4 + accel;
    
    // Clamp [0, max_q4] branchless (A33)
    new_v_q4 = citta_select(new_v_q4 < 0, 0, new_v_q4);
    new_v_q4 = citta_select(new_v_q4 > max_q4, max_q4, new_v_q4);
    
    return new_v_q4;
}

#endif
