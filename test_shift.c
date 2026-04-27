#include <stdio.h>
int main() {
    int i = 255;
    int not_last = (254 - i) >> 31;
    long comma_len = 1 + not_last;
    printf("i=%d, not_last=%d, comma_len=%ld\n", i, not_last, comma_len);
    return 0;
}
