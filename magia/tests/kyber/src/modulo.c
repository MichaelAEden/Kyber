#include <stdint.h>

#include "mlkem.h"
#include "modulo.h"

uint16_t modulo(const int32_t a) {
    int32_t m = a % MLKEM_Q;
    if (m < 0) m += MLKEM_Q;
    return m;
}

uint16_t modulo_product(const int16_t a, const uint16_t b) {
    int32_t m = (((int32_t) a) * b) % MLKEM_Q;
    if (m < 0) m += MLKEM_Q;
    return m;
}
