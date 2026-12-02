#ifndef MODULO_H
#define MODULO_H

#include <stdint.h>

/**
 * Compute a mod q, and ensure result is positive.
 */
uint16_t modulo(const int32_t a);

/**
 * Compute ab mod q, and ensure result is positive.
 *
 * Note that a is signed, b is unsigned.
 */
uint16_t modulo_product(const int16_t a, const uint16_t b);

#endif // MODULO_H
