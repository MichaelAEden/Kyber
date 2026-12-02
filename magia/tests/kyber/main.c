#include <stdint.h>
#include "tile.h"
#include "eventunit.h"

#include "test_modulo.h"
#include "test_ntt.h"
#include "test_polynomial.h"
#include "test_kyber_task_bin.h"

int main(void)
{
    // Initialize Spatz.
    printf("[CV32] Initializing Event Unit\n");
    eu_init();
    printf("[CV32] Initializing Spatz Event Unit\n");
    eu_spatz_init(0);
    printf("[CV32] Initializing Spatz\n");
    spatz_init(SPATZ_BINARY_START);
    spatz_clk_dis();

    // Run unit tests on a single tile.
    if (get_hartid() == 0) {
        run_modulo_tests();
        run_ntt_tests();
        run_polynomial_tests();
        printf("Unit tests finished.\n");
    }

    return 0;
}
