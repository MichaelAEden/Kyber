// First layers of the NTT (Algorithm 9 of FIPS 203) on Spatz.

#include <stddef.h>
#include <stdint.h>
#include "tile.h"

#include "mlkem.h"
#include "ntt_params.h"

/**
 * Compute NTT Cooley-Tukey (CT) butterflies for one layer.
 *
 * zeta is in Montgomery form (pre-multiplied by Montgomery factor, R).
 * zeta_qinv is zeta * q^-1 mod 2^16.
 * The inputs and outputs are in [0, q).
 */
static void butterflies(uint16_t *lo, uint16_t *hi, uint16_t zeta, uint16_t zeta_qinv, size_t len)
{
    size_t vl;

    for (; len > 0; len -= vl, lo += vl, hi += vl) {
        // Set vector length.
        // TODO: what does this command do?
        asm volatile("vsetvli %0, %1, e16, m4, ta, ma" : "=r"(vl) : "r"(len));

        // v0 = a, v4 = b.
        // TODO: register naming convention?
        asm volatile("vle16.v v0, (%0)" ::"r"(lo) : "memory");
        asm volatile("vle16.v v4, (%0)" ::"r"(hi) : "memory");

        // v8 = t = zeta * b mod q, using Montgomery multiplication.
        asm volatile("vmul.vx v8, v4, %0" ::"r"(zeta_qinv));
        asm volatile("vmulh.vx v12, v4, %0" ::"r"(zeta));
        asm volatile("vmulh.vx v8, v8, %0" ::"r"(MLKEM_Q));
        asm volatile("vsub.vv v8, v12, v8");

        // t is in (-q, q).
        // TODO: confirm that t is in (-q, q).
        // To compute t mod q, take the unsigned minimum of t and
        // t + q, since a negative number is larger than any non-negative
        // number when read as unsigned.
        asm volatile("vadd.vx v12, v8, %0" ::"r"(MLKEM_Q));
        asm volatile("vminu.vv v8, v8, v12");

        // v4 = a - t mod q
        // Same process as above for modulo computation.
        asm volatile("vsub.vv v4, v0, v8");
        asm volatile("vadd.vx v16, v4, %0" ::"r"(MLKEM_Q));
        asm volatile("vminu.vv v4, v4, v16");

        // v0 = a + t mod q
        // Same process as above for modulo computation, except q is subtracted.
        asm volatile("vadd.vv v0, v0, v8");
        asm volatile("vsub.vx v16, v0, %0" ::"r"(MLKEM_Q));
        asm volatile("vminu.vv v0, v0, v16");

        asm volatile("vse16.v v0, (%0)" ::"r"(lo) : "memory");
        asm volatile("vse16.v v4, (%0)" ::"r"(hi) : "memory");
    }
}

int ntt_task(void)
{
    volatile ntt_params_t *params;
    uint16_t *coef;
    const uint16_t *zeta;
    const uint16_t *zeta_qinv;

    params      = (volatile ntt_params_t *)(uintptr_t)mmio32(SPATZ_DATA);
    coef        = (uint16_t *)params->coef;
    zeta        = (const uint16_t *)params->zeta;
    zeta_qinv   = (const uint16_t *)params->zeta_qinv;

    int i = 1;
    for (int len = 128; len >= NTT_SPATZ_MIN_LEN; len /= 2) {
        for (int start = 0; start < MLKEM_N; start += len * 2) {
            butterflies(
                &coef[start],
                &coef[start + len],
                zeta[i],
                zeta_qinv[i],
                len
            );
            i++;
        }
    }

    return 0;
}
