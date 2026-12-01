#ifndef POLYNOMIAL_RING_H
#define POLYNOMIAL_RING_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#include "mlkem.h"

/**
 * Polynomial with coefficients modulo q.
 */
typedef struct {
    bool is_ntt;
    uint16_t coef[MLKEM_N]; // Coefficients in order of ascending degree.
} polynomial_t;

/**
 * Create and validate polynomial.
 */
void polynomial_init(polynomial_t *p, const uint16_t coef[MLKEM_N], bool is_ntt);

void polynomial_add(polynomial_t *result, const polynomial_t *a, const polynomial_t *b);
void polynomial_sub(polynomial_t *result, const polynomial_t *a, const polynomial_t *b);

/**
 * Compute product of two polynomials in NTT domain (Algorithm 11 of FIPS 203).
 */
void polynomial_mul(polynomial_t *result, const polynomial_t *a, const polynomial_t *b);

#endif // POLYNOMIAL_RING_H
