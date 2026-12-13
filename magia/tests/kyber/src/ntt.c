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

// See Appendix A of FIPS 203.
static const uint16_t ZETA_VALUES_NTT[] = {
#include "ntt_zeta_values.inc"
};

static float16 A[] = {1, 2, 3, 4};
static float16 B[] = {1, 2, 3, 4};
static float16 C[] = {0, 0, 0, 0};

static void init_vector_unit_params(void *params)
{
    volatile ntt_params_t *ntt_params;

    ntt_params = (volatile ntt_params_t *)params;

    idma_memcpy_1d(0, (uint32_t)(A), CHUNK_A_BASE, CHUNK_A_SIZE);
    eu_idma_wait_a2o(WFE);
    idma_memcpy_1d(0, (uint32_t)(B), CHUNK_B_BASE, CHUNK_B_SIZE);
    eu_idma_wait_a2o(WFE);

    ntt_params->chunk_A = CHUNK_A_BASE;
    ntt_params->chunk_B = CHUNK_B_BASE;
    ntt_params->chunk_C = CHUNK_C_BASE;
}

void ntt(polynomial_t *p)
{
    ASSERT(!p->is_ntt, "Cannot perform NTT on polynomial already in NTT domain.");

    volatile ntt_params_t *params;

    int i = 1;
    int length = 128;
    while (length >= 2) {
        int start = 0;
        while (start < MLKEM_N) {
            const int zeta = ZETA_VALUES_NTT[i];
            i++;
            int j = start;
            while (j < start + length) {
                int t = montgomery_multiplication(zeta, p->coef[j + length]);
                p->coef[j + length] = modulo((int32_t) p->coef[j] - t);
                p->coef[j] = modulo((int32_t) p->coef[j] + t);
                j++;

                params = (volatile ntt_params_t *) NTT_PARAMS_BASE;
                init_vector_unit_params((void *)params);

                spatz_run_task_with_params(NTT_TASK, NTT_PARAMS_BASE);
                eu_spatz_wait(WFE);
                int ret = spatz_get_exit_code();

                ASSERT(ret == 0, "Spatz task FAILED with non-zero exit code.");

                uint16_t result = mmio16(params->chunk_C);
                printf("C[0]: %d\n", result);
            }
            start += 2 * length;
        }
        length /= 2;
    }

    p->is_ntt = true;
}
