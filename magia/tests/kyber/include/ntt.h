// Number-Theoretic Transform (NTT). See Section 4.3 of FIPS 203.

#ifndef NTT_H
#define NTT_H

#include <stdint.h>

#include "mlkem.h"

/**
 * Compute NTT of polynomial in place (Algorithm 9 of FIPS 203).
 */
void ntt(int32_t p[MLKEM_N]);

#endif // NTT_H
