#include "test_ntt.h"

#include <stdint.h>
#include "tile.h"

#include "mlkem.h"
#include "modulo.h"
#include "ntt.h"
#include "unit_test.h"

static void test_modulo_product(void)
{
    int16_t a = 32767;
    uint16_t b = 3328;

    uint16_t r = modulo_product(a, b);

    EXPECT_EQ(523, r);
}

void run_modulo_tests(void)
{
    test_modulo_product();
}
