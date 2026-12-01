#include <stdint.h>
#include "tile.h"
#include "eventunit.h"

#include "ntt.h"
#include "mlkem.h"
#include "test_ntt.h"
#include "test_polynomial.h"
#include "test_kyber_task_bin.h"

int main(void)
{
    printf("[CV32] Initializing Event Unit\n");
    eu_init();

    printf("[CV32] Initializing Spatz Event Unit\n");
    eu_spatz_init(0);

    printf("[CV32] Initializing Spatz\n");
    spatz_init(SPATZ_BINARY_START);

    spatz_clk_dis();

    // Run unit tests on a single tile.
    if (get_hartid() == 0) {
        run_ntt_tests();
        run_polynomial_tests();
        printf("Unit tests finished.\n");
    }

    uint16_t coef[MLKEM_N];
    for (int i = 0; i < MLKEM_N; i++) {
        coef[i] = i;
    }
    polynomial_t p = {};
    polynomial_init(&p, coef);

    perf_init();
    int start = perf_get_cycles();

    ntt(&p);

    int end = perf_get_cycles();
    printf("NTT cycles: %d\n", (int) (end - start));

    printf("NTT = ");
    for (int i = 0; i < MLKEM_N; i++) {
        printf("%d, ", p.coef[i]);
    }
    printf("\n");

    return 0;
}
