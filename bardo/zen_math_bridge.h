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

// [EVO-57 §FOSSIL] Động Lực Học Hạt Bụi (Q4 Fixed-Point Integrator)
// CẤM dùng lệnh rẽ nhánh. Không giới hạn trần vận tốc, chỉ cân bằng lực đẩy và ma sát.
static inline int citta_formula_acceleration_q4(int thrust, int v_q4, int size_drag) {
    int current_v = v_q4 >> 4;
    // Lực cản = ma sát động (current_v) + ma sát nhớt do kích thước (size_drag)
    int drag = current_v + size_drag;
    int accel = thrust - drag;
    int new_v_q4 = v_q4 + accel;
    
    // Clamp [0, vô cực) bằng Bitwise
    int mask = ~(new_v_q4 >> 31);
    return new_v_q4 & mask;
}

#endif
