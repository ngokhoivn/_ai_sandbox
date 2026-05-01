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

#endif
