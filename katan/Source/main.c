#include <stdio.h>
#include <stdint.h>

extern void katan32_round(uint32_t *l1, uint32_t *l2);

int main() {
    struct {
        uint32_t input;
        uint32_t expected_l1;
        uint32_t expected_l2;
    } test_vectors[] = {
        {0x12365677, 0x048d, 0x4acee},
        {0x12345678, 0x048d, 0x0acf0},
        {0x00000001, 0x0001, 0x00002},
        {0xfffffff0, 0x1ffe, 0x7ffe0},
        {0x55555555, 0x1555, 0x2aaaa}
    };
    int num_tests = sizeof(test_vectors) / sizeof(test_vectors[0]);
    int tests_passed = 0;
    for (int i = 0; i < num_tests; i++) {
        printf("Test Vector %d (Input: 0x%08x)\n", i + 1, test_vectors[i].input);
        uint32_t l1 = test_vectors[i].input;
        uint32_t l2 = test_vectors[i].input;
        katan32_round(&l1, &l2);
        printf("Result:   L1 = 0x%04x, L2 = 0x%05x\n", l1, l2);
        printf("Expected: L1 = 0x%04x, L2 = 0x%05x\n", test_vectors[i].expected_l1, test_vectors[i].expected_l2);
        if (l1 == test_vectors[i].expected_l1 && l2 == test_vectors[i].expected_l2) {
            printf("PASSED :)\n");
            tests_passed++;
        } else printf("FAILED :<\n");
        printf("\n");
    }
    printf("%d/%d passed\n", tests_passed, num_tests);
    return tests_passed == num_tests ? 0 : 1;
}