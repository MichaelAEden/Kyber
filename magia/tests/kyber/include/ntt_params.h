#ifndef NTT_PARAMS_H
#define NTT_PARAMS_H

#include <stdint.h>

typedef struct {
    uintptr_t chunk_A; /* Tile's first operand chunk       */
    uintptr_t chunk_B; /* Tile's second operand chunk      */
    uintptr_t chunk_C; /* Tile's computed result chunk     */
} ntt_params_t;

#endif /* NTT_PARAMS_H */
