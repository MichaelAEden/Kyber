#include <stdint.h>
#include "tile.h"
#include "eventunit.h"

#include "ntt.h"
#include "mlkem.h"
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

    int32_t p[MLKEM_N];
    for (int i = 0; i < MLKEM_N; i++) {
        p[i] = i;
    }

    perf_init();
    int start = perf_get_cycles();

    ntt(p);

    int end = perf_get_cycles();
    printf("NTT cycles: %d\n", (int) (end - start));

    printf("NTT = ");
    for (int i = 0; i < MLKEM_N; i++) {
        printf("%d, ", p[i]);
    }
    printf("\n");

    return 0;
}
