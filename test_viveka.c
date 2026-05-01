#include <stdio.h>
#include <stdint.h>
#include "bardo/antara_setu.h"

// Define the function from viveka_gabhira_v2.c
extern long viveka_gabhira_v2(void** out_grid, int* out_fan_out, int* out_depth);

int main() {
    void* grid;
    int fan_out, depth;
    long cells = viveka_gabhira_v2(&grid, &fan_out, &depth);
    printf("Cells: %ld, fan_out: %d, depth: %d\n", cells, fan_out, depth);
    return 0;
}
