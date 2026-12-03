// Number-Theoretic Transform (NTT). See Section 4.3 of FIPS 203.

#include "modulo.h"
#include "ntt.h"
#include "polynomial.h"
#include "debug.h"

// See Appendix A of FIPS 203.
static const uint16_t ZETA_VALUES_NTT[] = {
#include "ntt_zeta_values.inc"
};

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
                int t = montgomery_multiplication(zeta, p->coef[j + length]);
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
