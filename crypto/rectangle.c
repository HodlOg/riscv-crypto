#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

static const uint8_t sbox[16] = {0x6, 0x5, 0xC, 0xA, 0x1, 0xE, 0x7, 0x9, 0xB, 0x0, 0x3, 0xD, 0x8, 0xF, 0x4, 0x2};
static inline void add_round_key(uint64_t *state, uint64_t round_key) {
    *state ^= round_key;
}

static inline uint16_t get_row(uint64_t state, int row) {
    return (state >> (row * 16)) & 0xFFFF;
}

static inline uint64_t set_row(uint64_t state, int row, uint16_t value) {
    uint64_t mask = ~(0xFFFFULL << (row * 16));
    return (state & mask) | ((uint64_t)value << (row * 16));
}

static inline void sub_column(uint64_t *state) {
    uint16_t A0 = get_row(*state, 0);
    uint16_t A1 = get_row(*state, 1);
    uint16_t A2 = get_row(*state, 2);
    uint16_t A3 = get_row(*state, 3);
    uint16_t T1, T2, T3, T5, T6, T8, T9, T11;
    uint16_t B0, B1, B2, B3;
    
    T1 = ~A1;
    T2 = A0 & T1;
    T3 = A2 ^ A3;
    B0 = T2 ^ T3;
    T5 = A3 | T1;
    T6 = A0 ^ T5;
    B1 = A2 ^ T6;
    T8 = A1 ^ A2;
    T9 = T3 & T6;
    B3 = T8 ^ T9;
    T11 = B0 | T8;
    B2 = T6 ^ T11;

    printf("B0: %015x, B1: %015x, B2: %015x, B3: %015x\n", B0, B1, B2, B3);
    
    *state = 0;
    *state = set_row(*state, 0, B0);
    *state = set_row(*state, 1, B1);
    *state = set_row(*state, 2, B2);
    *state = set_row(*state, 3, B3);
}

static inline uint16_t rotate_left(uint16_t value, unsigned int count) {
    return (value << count) | (value >> (16 - count));
}

static inline void shift_row(uint64_t *state) {
    uint16_t B0 = get_row(*state, 0);
    uint16_t B1 = get_row(*state, 1);
    uint16_t B2 = get_row(*state, 2);
    uint16_t B3 = get_row(*state, 3);
    
    uint16_t C0 = B0;                    // no rotation
    uint16_t C1 = rotate_left(B1, 1);    // left by 1
    uint16_t C2 = rotate_left(B2, 12);   // left by 12
    uint16_t C3 = rotate_left(B3, 13);   // left by 13
    
    *state = 0;
    *state = set_row(*state, 0, C0);
    *state = set_row(*state, 1, C1);
    *state = set_row(*state, 2, C2);
    *state = set_row(*state, 3, C3);
}

void print_state_matrix(uint64_t state) {
    printf("State matrix:\n");
    for (int row = 0; row < 4; row++) {
        uint16_t row_val = get_row(state, row);
        for (int col = 0; col < 16; col++) {
            printf("%d", (row_val >> (15 - col)) & 1);
        }
        printf("\n");
    }
    printf("\n");
}

void rectangle_round(uint64_t *state, uint64_t round_key) {
    printf("Initial state:      0x%016lx\n", *state);
    print_state_matrix(*state);
    printf("Round key:          0x%016lx\n", round_key);
    print_state_matrix(round_key);
    
    add_round_key(state, round_key);
    printf("After AddRoundKey:  0x%016lx\n", *state);
    print_state_matrix(*state);
    
    sub_column(state);
    printf("After SubColumn:    0x%016lx\n", *state);
    print_state_matrix(*state);
    
    shift_row(state);
    printf("After ShiftRow:     0x%016lx\n", *state);
    print_state_matrix(*state);
}


int main() {
    srand(time(NULL));  // Seed random number generator with current time
    uint64_t state = rand();
    uint64_t round_key = rand();
    printf("State: %016lx\n", state);
    printf("Round key: %016lx\n", round_key);
    rectangle_round(&state, round_key);
    printf("After round: %016lx\n", state);
}
 