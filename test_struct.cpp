#include <iostream>
#include <cstdint>

struct AlayaCell {
    uint16_t cx;
    uint16_t cy;
    int16_t mass;
    uint8_t iq;
    uint8_t ls;
    uint8_t rad;
    uint8_t res;
    uint8_t ten;
    uint8_t scar;
    uint8_t gen;
    uint8_t pad;
};

int main() {
    std::cout << sizeof(AlayaCell) << std::endl;
    return 0;
}
