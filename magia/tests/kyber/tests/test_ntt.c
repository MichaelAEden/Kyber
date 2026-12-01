#include "test_ntt.h"

#include <stdint.h>

#include "mlkem.h"
#include "ntt.h"
#include "unit_test.h"

static uint16_t coef[MLKEM_N];
static uint16_t expected[MLKEM_N];
static polynomial_t p;

static void test_ntt(void)
{
    for (int i = 0; i < MLKEM_N; i++) {
        coef[i] = i;
    }
    polynomial_init(&p, coef);

    ntt(&p);

    // Only check first few values.
    expected[0] = 2429;
    expected[1] = 2845;
    expected[2] = 425;
    expected[3] = 795;
    expected[4] = 1865;

    EXPECT_ARRAY_EQ(expected, p.coef, 5);
}

void run_ntt_tests(void)
{
    test_ntt();
}
