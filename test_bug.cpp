#include "citta/samsara_boot.hpp"
#include <stdio.h>

extern "C" void _start() {
    zen::medulla::ignite_medulla();
    
    unsigned long long w_idx = 0;
    unsigned long long r_idx = 0;
    zen::Byte stream_buffer[1024];
    
    zen::samsara::boot(w_idx, r_idx, stream_buffer);

    int count = 0;
    for(int i=0; i<zen::genome::active_cell_count; i++) {
        unsigned long long *dna_raw = (unsigned long long *)&zen::genome::mandala_grid[i];
        unsigned long long dna_or = 0;
        for (unsigned int k = 0; k < (32 / 8); ++k) {
            dna_or |= dna_raw[k];
        }
        if (dna_or != 0) {
            printf("Cell %d is alive\n", i);
            count++;
        }
    }
    printf("Total alive: %d\n", count);
    printf("active_segments: %d\n", zen::genome::active_segments);
    printf("active_cell_count: %d\n", zen::genome::active_cell_count);
    
    zen::syscall::exit(0);
}
