// Number-Theoretic Transform (NTT). See Section 4.3 of FIPS 203.

#ifndef NTT_H
#define NTT_H

#include <stdint.h>

#include "mlkem.h"
#include "polynomial.h"

/**
 * Compute NTT of polynomial in place (Algorithm 9 of FIPS 203).
 */
void ntt(polynomial_t *p);

#endif // NTT_H
