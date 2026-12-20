#ifndef NTT_PARAMS_H
#define NTT_PARAMS_H

#include <stdint.h>

// Spatz computes NTT layers with `len` of at least this value, which is the
// maximum number of coefficients per vector register.
#define NTT_SPATZ_MIN_LEN 16

// Total number of zeta values required by Spatz.
#define NTT_SPATZ_ZETA_LEN (MLKEM_N / NTT_SPATZ_MIN_LEN)

// TODO: should all pointers be passed, or can only the first pointer be passed
//  and the rest assumed to be contiguous?
typedef struct {
    uintptr_t coef;         /* Polynomial coefficients. */
    uintptr_t zeta;         /* Zeta values in Montgomery form (pre-multiplied by Montgomery factor, R). */
    uintptr_t zeta_qinv;    /* Computed as zeta * q^-1 mod R */
} ntt_params_t;

#endif /* NTT_PARAMS_H */
