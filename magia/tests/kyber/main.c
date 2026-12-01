// Copyright 2025-2026 ETH Zurich, University of Bologna and Fondazione Chips-IT.
// Licensed under the Apache License, Version 2.0, see LICENSE for details.
// SPDX-License-Identifier: Apache-2.0
//
// Alberto Dequino <alberto.dequino@unibo.it>

#include <stdint.h>
#include "tile.h"
#include "eventunit.h"

#include "test_kyber_task_bin.h"

// See Appendix A of FIPS 203.
static const uint16_t ZETA_VALUES_NTT[] = {
    1, 1729, 2580, 3289, 2642, 630, 1897, 848,
    1062, 1919, 193, 797, 2786, 3260, 569, 1746,
    296, 2447, 1339, 1476, 3046, 56, 2240, 1333,
    1426, 2094, 535, 2882, 2393, 2879, 1974, 821,
    289, 331, 3253, 1756, 1197, 2304, 2277, 2055,
    650, 1977, 2513, 632, 2865, 33, 1320, 1915,
    2319, 1435, 807, 452, 1438, 2868, 1534, 2402,
    2647, 2617, 1481, 648, 2474, 3110, 1227, 910,
    17, 2761, 583, 2649, 1637, 723, 2288, 1100,
    1409, 2662, 3281, 233, 756, 2156, 3015, 3050,
    1703, 1651, 2789, 1789, 1847, 952, 1461, 2687,
    939, 2308, 2437, 2388, 733, 2337, 268, 641,
    1584, 2298, 2037, 3220, 375, 2549, 2090, 1645,
    1063, 319, 2773, 757, 2099, 561, 2466, 2594,
    2804, 1092, 403, 1026, 1143, 2150, 2775, 886,
    1722, 1212, 1874, 1029, 2110, 2935, 885, 2154
};

/**
 * Compute a mod b, and ensure result is positive.
 */
int modulo(const int a, const int b) {
    int m = a % b;
    if (m < 0) m += b;
    return m;
}

/**
 * Compute NTT of arbitrary polynomial.
 */
int main(void)
{
    int errors;

    printf("[CV32] Hello Spatz Test\n");

    errors = 0;

    printf("[CV32] Initializing Event Unit\n");
    eu_init();

    printf("[CV32] Initializing Spatz Event Unit\n");
    eu_spatz_init(0);

    printf("[CV32] Initializing Spatz\n");
    spatz_init(SPATZ_BINARY_START);

    printf("[CV32] Launching SPATZ Task\n");
    spatz_run_task(HELLO_TASK);

    eu_spatz_wait(WFE);

    if (spatz_get_exit_code() != 0) {
        printf("[CV32] SPATZ TASK ENDED with exit code: 0x%03x\n", spatz_get_exit_code());
        errors++;
    } else {
        printf("[CV32] SPATZ TASK ENDED successfully\n");
    }

    spatz_clk_dis();

    return errors;

    const int q = 3329;
    const int n = 256;

    int32_t p[n];
    for (int i = 0; i < n; i++) {
        p[i] = i;
    }

    perf_init();
    int start = perf_get_cycles();

    int i = 1;
    int length = 128;
    while (length >= 2) {
        int start = 0;
        while (start < 256) {
            const int zeta = ZETA_VALUES_NTT[i];
            i++;
            int j = start;
            while (j < start + length) {
                int t = modulo(zeta * p[j + length], q);
                p[j + length] = modulo(p[j] - t, q);
                p[j] = modulo(p[j] + t, q);
                j++;
            }
            start += 2 * length;
        }
        length /= 2;
    }

    int end = perf_get_cycles();
    printf("NTT cycles: %d\n", (int) (end - start));

    printf("NTT = ");
    for (int i = 0; i < n; i++) {
        printf("%d, ", p[i]);
    }
    printf("\n");

    return 0;
}
