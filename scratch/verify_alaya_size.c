#include <stdio.h>
typedef struct {
  unsigned short x;
  unsigned short y;
  short mass;
  unsigned char is_pacemaker;
  unsigned char last_step;
  unsigned char radius;
  unsigned char reserve;
  unsigned char tension;
  unsigned char scar;
  unsigned char gen;
} AlayaState;
int main() {
  printf("Size: %lu\n", sizeof(AlayaState));
  return 0;
}
