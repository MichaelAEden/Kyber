#include "test_polynomial.h"

#include <stdint.h>

#include "mlkem.h"
#include "polynomial.h"
#include "unit_test.h"

static const uint16_t POLYNOMIAL_MUL_EXPECTED[] = {
#include "polynomial_mul_expected.inc"
};

static uint16_t f_coef[MLKEM_N];
static uint16_t g_coef[MLKEM_N];
static uint16_t expected[MLKEM_N];
static polynomial_t f, g, h;

// f[i] = i and g[i] = q - 1 - i.
static void set_up_polynomials(void)
{
    for (int i = 0; i < MLKEM_N; i++) {
        f_coef[i] = i;
        g_coef[i] = MLKEM_Q - 1 - i;
    }
    bool is_ntt = false;
    polynomial_init(&f, f_coef, is_ntt);
    polynomial_init(&g, g_coef, is_ntt);
}

static void test_polynomial_init(void)
{
    set_up_polynomials();

    EXPECT_ARRAY_EQ(f_coef, f.coef, MLKEM_N);
    EXPECT_TRUE(!f.is_ntt);
}

static void test_polynomial_add(void)
{
    set_up_polynomials();
    for (int i = 0; i < MLKEM_N; i++) {
        expected[i] = MLKEM_Q - 1;
    }

    polynomial_add(&h, &f, &g);

    EXPECT_ARRAY_EQ(expected, h.coef, MLKEM_N);
}

static void test_polynomial_sub(void)
{
    set_up_polynomials();
    // f[i] - g[i] = 2i + 1 - q = 2i + 1 (mod q).
    for (int i = 0; i < MLKEM_N; i++) {
        expected[i] = 2 * i + 1;
    }

    polynomial_sub(&h, &f, &g);

    EXPECT_ARRAY_EQ(expected, h.coef, MLKEM_N);
}

static void test_polynomial_mul(void)
{
    for (int i = 0; i < MLKEM_N; i++) {
        f_coef[i] = i;
        g_coef[i] = MLKEM_Q - i - 1;
    }
    bool is_ntt = true;
    polynomial_init(&f, f_coef, is_ntt);
    polynomial_init(&g, g_coef, is_ntt);

    polynomial_mul(&h, &f, &g);
    EXPECT_ARRAY_EQ(POLYNOMIAL_MUL_EXPECTED, h.coef, MLKEM_N);
}

static void test_polynomial_largest_values(void)
{
    for (int i = 0; i < MLKEM_N; i++) {
        f_coef[i] = 0;
        g_coef[i] = MLKEM_Q - 1;
    }
    bool is_ntt = false;
    polynomial_init(&f, f_coef, is_ntt);
    polynomial_init(&g, g_coef, is_ntt);

    // (q - 1) + (q - 1) = q - 2 (mod q).
    polynomial_add(&h, &g, &g);
    for (int i = 0; i < MLKEM_N; i++) {
        expected[i] = MLKEM_Q - 2;
    }
    EXPECT_ARRAY_EQ(expected, h.coef, MLKEM_N);

    // 0 - (q - 1) = 1 (mod q).
    polynomial_sub(&h, &f, &g);
    for (int i = 0; i < MLKEM_N; i++) {
        expected[i] = 1;
    }
    EXPECT_ARRAY_EQ(expected, h.coef, MLKEM_N);
}

void run_polynomial_tests(void)
{
    test_polynomial_init();
    test_polynomial_add();
    test_polynomial_sub();
    test_polynomial_mul();
    test_polynomial_largest_values();
}
