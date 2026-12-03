#ifndef MODULO_H
#define MODULO_H

#include <stdint.h>

#define Q_INV 62209
#define K 16
#define LOWER_K_BITS_MASK 0x0000FFFF
#define UPPER_K_BITS_MASK 0xFFFF0000
#define MONTGOMERY_FACTOR 65536

/**
 * Compute a mod q, and ensure result is positive.
 */
uint16_t modulo(const int32_t a);

/**
 * Compute (ab * R_inv) mod q, where R_inv is a constant.
 */
uint16_t montgomery_multiplication(const int32_t a, const int32_t b);

#endif // MODULO_H
