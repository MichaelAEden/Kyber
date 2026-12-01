#include "polynomial.h"

#include "debug.h"
#include "mlkem.h"

// See Appendix A of FIPS 203.
static const int16_t ZETA_VALUES_MUL[] = {
    17, -17, 2761, -2761, 583, -583, 2649, -2649,
    1637, -1637, 723, -723, 2288, -2288, 1100, -1100,
    1409, -1409, 2662, -2662, 3281, -3281, 233, -233,
    756, -756, 2156, -2156, 3015, -3015, 3050, -3050,
    1703, -1703, 1651, -1651, 2789, -2789, 1789, -1789,
    1847, -1847, 952, -952, 1461, -1461, 2687, -2687,
    939, -939, 2308, -2308, 2437, -2437, 2388, -2388,
    733, -733, 2337, -2337, 268, -268, 641, -641,
    1584, -1584, 2298, -2298, 2037, -2037, 3220, -3220,
    375, -375, 2549, -2549, 2090, -2090, 1645, -1645,
    1063, -1063, 319, -319, 2773, -2773, 757, -757,
    2099, -2099, 561, -561, 2466, -2466, 2594, -2594,
    2804, -2804, 1092, -1092, 403, -403, 1026, -1026,
    1143, -1143, 2150, -2150, 2775, -2775, 886, -886,
    1722, -1722, 1212, -1212, 1874, -1874, 1029, -1029,
    2110, -2110, 2935, -2935, 885, -885, 2154, -2154
};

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

void polynomial_mul(polynomial_t *result, const polynomial_t *a, const polynomial_t *b)
{
    // Multiplication is only performed in the NTT domain.
    ASSERT(a->is_ntt && b->is_ntt, "Polynomials must be in NTT domain.");

    polynomial_t output = {.is_ntt = true};
    for (size_t i = 0; i < MLKEM_N / 2; i++) {
        uint32_t a0 = a->coef[2 * i];
        uint32_t a1 = a->coef[2 * i + 1];
        uint32_t b0 = b->coef[2 * i];
        uint32_t b1 = b->coef[2 * i + 1];
        uint32_t zeta = ZETA_VALUES_MUL[i] < 0 ? ZETA_VALUES_MUL[i] + MLKEM_Q : ZETA_VALUES_MUL[i];

        uint32_t c0 = (a0 * b0 + ((a1 * b1) % MLKEM_Q) * zeta) % MLKEM_Q;
        uint32_t c1 = (a0 * b1 + a1 * b0) % MLKEM_Q;

        output.coef[2 * i] = (uint16_t)(c0);
        output.coef[2 * i + 1] = (uint16_t)(c1);
    }

    *result = output;
}
