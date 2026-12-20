// Number-Theoretic Transform (NTT). See Section 4.3 of FIPS 203.

#include "tile.h"
#include "eventunit.h"
#include "idma.h"

#include "modulo.h"
#include "ntt.h"
#include "polynomial.h"
#include "debug.h"
#include "ntt_mem_layout.h"
#include "test_kyber_task_bin.h"

static const uint16_t NTT_ZETA_VALUES[] = {
#include "ntt_zeta_values.inc"
};
static const uint16_t NTT_ZETA_QINV_VALUES[] = {
#include "ntt_zeta_qinv_values.inc"
};

static void ntt_spatz_layers(polynomial_t *p)
{
    volatile ntt_params_t *params = (volatile ntt_params_t *)NTT_PARAMS_BASE;

    // TODO: can Spatz directly modify the array rather than using a copy?
    for (int i = 0; i < MLKEM_N; i++) {
        mmio16(NTT_COEF_BASE + i * sizeof(uint16_t)) = p->coef[i];
    }

    // Copy precomputed zeta values to L1.
    // TODO: pipeline?
    idma_memcpy_1d(0, (uint32_t)(NTT_ZETA_VALUES), NTT_ZETA_BASE, NTT_ZETA_SIZE);
    eu_idma_wait_a2o(WFE);
    idma_memcpy_1d(0, (uint32_t)(NTT_ZETA_QINV_VALUES), NTT_ZETA_QINV_BASE, NTT_ZETA_QINV_SIZE);
    eu_idma_wait_a2o(WFE);

    params->coef = NTT_COEF_BASE;
    params->zeta = NTT_ZETA_BASE;
    params->zeta_qinv = NTT_ZETA_QINV_BASE;

    spatz_run_task_with_params(NTT_TASK, NTT_PARAMS_BASE);
    eu_spatz_wait(WFE);
    ASSERT(spatz_get_exit_code() == 0, "Spatz task FAILED with non-zero exit code.");

    // Copy back computed NTT values.
    for (int i = 0; i < MLKEM_N; i++) {
        p->coef[i] = mmio16(NTT_COEF_BASE + i * sizeof(uint16_t));
    }
}

void ntt(polynomial_t *p)
{
    ASSERT(!p->is_ntt, "Cannot perform NTT on polynomial already in NTT domain.");

    // Compute NTT on larger layers with Spatz.
    ntt_spatz_layers(p);

    // Compute remaining shorter layers on tile controller.
    int i = NTT_SPATZ_ZETA_LEN;
    for (int len = NTT_SPATZ_MIN_LEN / 2; len >= 2; len /= 2) {
        for (int start = 0; start < MLKEM_N; start += len * 2) {
            const uint16_t zeta = NTT_ZETA_VALUES[i];
            i++;
            for (int j = start; j < start + len; j++) {
                // TODO: remove branching logic to avoid side channel attacks.
                uint16_t t = montgomery_multiplication(zeta, p->coef[j + len]);
                p->coef[j + len] = (p->coef[j] < t) ?
                    p->coef[j] + MLKEM_Q - t
                    : p->coef[j] - t;
                p->coef[j] = (p->coef[j] + t >= MLKEM_Q) ?
                    p->coef[j] + t - MLKEM_Q
                    : p->coef[j] + t;
            }
        }
    }

    p->is_ntt = true;
}
