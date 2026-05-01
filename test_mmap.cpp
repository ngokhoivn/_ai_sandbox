#include "bardo/zen_abi.h"
#include <stdio.h>

extern "C" void _start() {
    long cells = 335923;
    long EEPROM_CELL_SIZE = 32;
    void* addr = zen_abi_mmap(0, 
                              cells * EEPROM_CELL_SIZE, 
                              ZEN_PROT_READ | ZEN_PROT_WRITE, 
                              ZEN_MAP_ANONYMOUS | ZEN_MAP_PRIVATE, 
                              -1, 0);
    
    int count = 0;
    unsigned char* p = (unsigned char*)addr;
    for(long i=0; i<cells * EEPROM_CELL_SIZE; i++) {
        if(p[i] != 0) {
            count++;
        }
    }
    printf("Non-zero bytes: %d\n", count);
    zen_abi_exit(0);
}
