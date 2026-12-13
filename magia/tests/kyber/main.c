#include <stdint.h>
#include "tile.h"
#include "eventunit.h"
#include "idma.h"

#include "test_modulo.h"
#include "test_ntt.h"
#include "test_polynomial.h"
#include "test_kyber_task_bin.h"

int main(void)
{
    // Initialize Spatz, Data Movement Accelerator (DMA).
    // TODO: should this be done once, or for every invocation?
    eu_init();
    eu_spatz_init(0);
    spatz_init(SPATZ_BINARY_START);
    idma_init();
    eu_idma_init(0);

    // Run unit tests on a single tile.
    if (get_hartid() == 0) {
        run_modulo_tests();
        run_ntt_tests();
        run_polynomial_tests();
        printf("Unit tests finished.\n");
    }

    return 0;
}
