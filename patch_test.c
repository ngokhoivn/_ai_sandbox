#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/mman.h>

int main() {
    int fd = open("citta_membrane.bin", O_RDONLY);
    if (fd < 0) return 1;
    uint8_t *mem = mmap(NULL, 416*416*4, PROT_READ, MAP_SHARED, fd, 0);
    int ojas_count = 0;
    int max_ojas = 0;
    for (int i=0; i<416*416; i++) {
        if (mem[i*4] > 0) ojas_count++;
        if (mem[i*4] > max_ojas) max_ojas = mem[i*4];
    }
    printf("Ojas pixels > 0: %d\n", ojas_count);
    printf("Max Ojas: %d\n", max_ojas);
    return 0;
}
