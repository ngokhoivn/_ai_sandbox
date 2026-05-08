#include <assert.h>

static inline int citta_min(int a, int b) {
    int diff = a - b;
    int mask = -(diff < 0);
    return (a & mask) | (b & ~mask);
}

#ifdef __cplusplus
static_assert(citta_min(5, 10) == 5, "min works");
#endif

int main() { return 0; }
