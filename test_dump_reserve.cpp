#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

int main() {
    int fd = open("/dev/shm/citta_alaya.bin", O_RDONLY);
    if(fd < 0) { printf("No alaya\n"); return 0; }
    close(fd);
    printf("I can't read mandala_grid from SHM because it's anonymous memory inside the f0 process!\n");
    return 0;
}
