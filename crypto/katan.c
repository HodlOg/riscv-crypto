#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

void katan32_round(uint32_t *L1, uint32_t *L2) {
    uint32_t ka = 0, kb = 1, IR = 1;
    uint32_t temp_fa = ((*L1 >> 12) & 1) ^ ((*L1 >> 7) & 1) ^ (((*L1 >> 8) & 1) & ((*L1 >> 5) & 1)) ^
           (((*L1 >> 3) & 1) & IR) ^ ka;
    uint32_t temp_fb = ((*L2 >> 18) & 1) ^ ((*L2 >> 7) & 1) ^ (((*L2 >> 12) & 1) & ((*L2 >> 10) & 1)) ^
           (((*L2 >> 8) & 1) & ((*L2 >> 3) & 1));

    printf("temp_fb: %d\n", temp_fb);
    printf("temp_fa: %d\n", temp_fa);
    temp_fb = temp_fb ^ kb;
    *L1 = ((*L1 << 1) & 0x1FFF) | temp_fb;
    *L2 = ((*L2 << 1) & 0x7FFFF) | temp_fa;
}

int main(int argc, char *argv[]) {
    uint32_t initial_state = 0x12345678;
    uint32_t l1 = (initial_state >> 19) & 0x1FFF;
    printf("l1: %x\n", l1);
    uint32_t l2 = initial_state & 0x7FFFF;
    printf("l2: %x\n", l2);
    uint32_t ka = 0, kb = 1, IR = 1;
    katan32_round(&l1, &l2);
    printf("L1 = 0x%04x (expected: 0x048d)\n", l1);
    printf("L2 = 0x%05x (expected: 0x0acf0)\n", l2);
    return 0;
}
