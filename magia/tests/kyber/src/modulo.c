#include <stdint.h>

#include "mlkem.h"
#include "modulo.h"

uint16_t modulo(const int32_t a) {
    int32_t m = a % MLKEM_Q;
    if (m < 0) m += MLKEM_Q;
    return m;
}

uint16_t montgomery_multiplication(const int32_t a, const int32_t b) {
    int32_t c = a * b;
    int32_t cl = c & LOWER_K_BITS_MASK;
    int32_t ch = (c & UPPER_K_BITS_MASK) >> K;

    int32_t m = (cl * Q_INV) & LOWER_K_BITS_MASK;
    int32_t t = (m * MLKEM_Q) >> K;
    int16_t r = ch - t;

    if (r < 0) r += MLKEM_Q;

    return r;
}
