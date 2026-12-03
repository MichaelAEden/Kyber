#include "test_ntt.h"

#include <stdint.h>
#include "tile.h"

#include "mlkem.h"
#include "modulo.h"
#include "ntt.h"
#include "unit_test.h"

static void test_montgomery_multiplication_small_integers(void)
{
    int32_t a = 2;
    int32_t b = 3;

    uint16_t r = montgomery_multiplication(a, b);

    EXPECT_EQ(6, (r * MONTGOMERY_FACTOR) % MLKEM_Q);
}

static void test_montgomery_multiplication_large_positive_integers(void)
{
    int32_t a = 3328;
    int32_t b = 3328;

    uint16_t r = montgomery_multiplication(a, b);

    EXPECT_EQ(1, (r * MONTGOMERY_FACTOR) % MLKEM_Q);
}

static void test_montgomery_multiplication_large_mixed_sign_integers(void)
{
    int32_t a = -3328;
    int32_t b = 3328;

    uint16_t r = montgomery_multiplication(a, b);

    EXPECT_EQ(3328, (r * MONTGOMERY_FACTOR) % MLKEM_Q);
}

static void test_montgomery_multiplication_large_negative_integers(void)
{
    int32_t a = -3328;
    int32_t b = -3328;

    uint16_t r = montgomery_multiplication(a, b);

    EXPECT_EQ(1, (r * MONTGOMERY_FACTOR) % MLKEM_Q);
}

void run_modulo_tests(void)
{
    test_montgomery_multiplication_small_integers();
    test_montgomery_multiplication_large_positive_integers();
    test_montgomery_multiplication_large_mixed_sign_integers();
    test_montgomery_multiplication_large_negative_integers();
}
