#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

extern void rectangle_round(uint64_t *state, uint64_t round_key);

void print_state_matrix(uint64_t state) {
    printf("State matrix:\n");
    for (int row = 0; row < 4; row++) {
        uint16_t row_val = (state >> (row * 16)) & 0xFFFF;
        for (int col = 0; col < 16; col++) {
            printf("%d", (row_val >> (15 - col)) & 1);
        }
        printf("\n");
    }
    printf("\n");
}
// Row 0: 0110011001110111 = 0x6677
// Row 1: 0100010001010101 = 0x4455
// Row 2: 0010001000110011 = 0x2233
// Row 3: 0000000000010001 = 0x0011

// Row 0: 11101110 11111111 = 0xeeff 
// Row 1: 1100110011011101 = 0xccdd
// Row 2: 1010101010111011 = 0xaabb
// Row 3: 1000100010011001 = 0x8899

int main() {
    struct {
        uint64_t initial_state;
        uint64_t round_key;
        uint64_t expected_state;
    } test_vectors[] = {
        {0x000000007867beda, 0x00000000766a0ee1, 0xa1c16fff8392b032},
        {0x000000007015f3e8, 0x000000000a3f93a8, 0x4f45f9ffcb2b0040},
        {0x000000001de87185, 0x000000007eee13ea, 0xcc6099dffd2d0069},
        // Original test vector
        {0x0011223344556677, 0x8899aabbccddeeff, 0x00007777ffff0000}
    };

    int num_tests = sizeof(test_vectors) / sizeof(test_vectors[0]);
    int tests_passed = 0;

    for (int i = 0; i < num_tests; i++) {
        // printf("\nTest Vector %d:\n", i + 1);
        uint64_t state = test_vectors[i].initial_state;
        uint64_t round_key = test_vectors[i].round_key;
        
        // printf("Initial state:      0x%016llx\n", (unsigned long long)state);
        // print_state_matrix(state);
        
        // printf("Round key:          0x%016llx\n", (unsigned long long)round_key);
        // print_state_matrix(round_key);
        
        rectangle_round(&state, round_key);
        
        // printf("Result state:       0x%016llx\n", (unsigned long long)state);
        // print_state_matrix(state);
        
        // printf("Expected state:     0x%016llx\n", (unsigned long long)test_vectors[i].expected_state);
        // print_state_matrix(test_vectors[i].expected_state);
        
        if (state == test_vectors[i].expected_state) {
            printf("Test PASSED!\n");
            tests_passed++;
        } else {
            printf("Test FAILED!\n");
        }
    }
    
    printf("\n%d/%d tests passed\n", tests_passed, num_tests);
    return tests_passed == num_tests ? 0 : 1;
}