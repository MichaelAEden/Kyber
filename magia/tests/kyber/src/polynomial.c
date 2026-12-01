#include "polynomial.h"

#include "debug.h"
#include "mlkem.h"

static void require_coefficients_below_q(const uint16_t coef[MLKEM_N])
{
    for (size_t i = 0; i < MLKEM_N; i++) {
        ASSERT(coef[i] < MLKEM_Q, "Polynomial coefficients must be less than q");
    }
}

static void require_valid_polynomial(const polynomial_t *p)
{
    require_coefficients_below_q(p->coef);
}

void polynomial_init(polynomial_t *p, const uint16_t coef[MLKEM_N])
{
    ASSERT(p != NULL, "Polynomial must not be NULL");
    ASSERT(coef != NULL, "Coefficients must not be NULL");
    require_coefficients_below_q(coef);

    polynomial_t output = {.is_ntt = false};
    for (size_t i = 0; i < MLKEM_N; i++) {
        output.coef[i] = coef[i];
    }

    *p = output;
}

void polynomial_add(polynomial_t *result, const polynomial_t *a, const polynomial_t *b)
{
    ASSERT(result != NULL, "Result must not be NULL");

    polynomial_t output = {.is_ntt = false};
    for (size_t i = 0; i < MLKEM_N; i++) {
        const int32_t sum = (int32_t)a->coef[i] + (int32_t)b->coef[i];
        output.coef[i] = (uint16_t)(sum % MLKEM_Q);
    }

    *result = output;
}

void polynomial_sub(polynomial_t *result, const polynomial_t *a, const polynomial_t *b)
{
    ASSERT(result != NULL, "Result must not be NULL");

    polynomial_t output = {.is_ntt = false};
    for (size_t i = 0; i < MLKEM_N; i++) {
        // In C, % can return a negative value, so add q to keep the dividend
        // positive.
        const int32_t difference = (int32_t)a->coef[i] - (int32_t)b->coef[i] + MLKEM_Q;
        output.coef[i] = (uint16_t)(difference % MLKEM_Q);
    }

    *result = output;
}
