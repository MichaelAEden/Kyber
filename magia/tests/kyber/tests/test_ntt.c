#include "test_ntt.h"

#include <stdint.h>

#include "mlkem.h"
#include "ntt.h"
#include "unit_test.h"

static const uint16_t NTT_EXPECTED[] = {
#include "ntt_expected.inc"
};

static uint16_t coef[MLKEM_N];
static polynomial_t p;

static void test_ntt(void)
{
    for (int i = 0; i < MLKEM_N; i++) {
        coef[i] = i;
    }
    bool is_ntt = false;
    polynomial_init(&p, coef, is_ntt);

    ntt(&p);

    EXPECT_TRUE(p.is_ntt);
    EXPECT_ARRAY_EQ(NTT_EXPECTED, p.coef, MLKEM_N);
}

void run_ntt_tests(void)
{
    test_ntt();
}
