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

void polynomial_init(polynomial_t *p, const uint16_t coef[MLKEM_N], bool is_ntt)
{
    require_coefficients_below_q(coef);

    polynomial_t output = {.is_ntt = is_ntt};
    for (size_t i = 0; i < MLKEM_N; i++) {
        output.coef[i] = coef[i];
    }

    *p = output;
}

void polynomial_add(polynomial_t *result, const polynomial_t *a, const polynomial_t *b)
{
    // In both the NTT and non-NTT case, addition is element-wise.
    // However, both polynomials must be in the same domain.
    ASSERT(a->is_ntt == b->is_ntt, "Polynomials must be in same domain.");

    polynomial_t output = {.is_ntt = a->is_ntt};
    for (size_t i = 0; i < MLKEM_N; i++) {
        const int32_t sum = (int32_t)a->coef[i] + (int32_t)b->coef[i];
        output.coef[i] = (uint16_t)(sum % MLKEM_Q);
    }

    *result = output;
}

void polynomial_sub(polynomial_t *result, const polynomial_t *a, const polynomial_t *b)
{
    // In both the NTT and non-NTT case, subtraction is element-wise.
    // However, both polynomials must be in the same domain.
    ASSERT(a->is_ntt == b->is_ntt, "Polynomials must be in same domain.");

    polynomial_t output = {.is_ntt = a->is_ntt};
    for (size_t i = 0; i < MLKEM_N; i++) {
        // In C, % can return a negative value, so add q to keep the dividend
        // positive.
        const int32_t difference = (int32_t)a->coef[i] - (int32_t)b->coef[i] + MLKEM_Q;
        output.coef[i] = (uint16_t)(difference % MLKEM_Q);
    }

    *result = output;
}
