// Number-Theoretic Transform (NTT). See Section 4.3 of FIPS 203.

#include "ntt.h"
#include "polynomial.h"
#include "debug.h"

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
 * Compute a mod q, and ensure result is positive.
 */
static uint16_t modulo(const int32_t a) {
    int32_t m = a % MLKEM_Q;
    if (m < 0) m += MLKEM_Q;
    return m;
}

void ntt(polynomial_t *p)
{
    ASSERT(!p->is_ntt, "Cannot perform NTT on polynomial already in NTT domain.");

    int i = 1;
    int length = 128;
    while (length >= 2) {
        int start = 0;
        while (start < MLKEM_N) {
            const int zeta = ZETA_VALUES_NTT[i];
            i++;
            int j = start;
            while (j < start + length) {
                int t = modulo((int32_t) zeta * p->coef[j + length]);
                p->coef[j + length] = modulo((int32_t) p->coef[j] - t);
                p->coef[j] = modulo((int32_t) p->coef[j] + t);
                j++;
            }
            start += 2 * length;
        }
        length /= 2;
    }

    p->is_ntt = true;
}
