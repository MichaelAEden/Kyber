#ifndef NTT_MEM_LAYOUT
#define NTT_MEM_LAYOUT

#include <stdint.h>

#include "magia_tile_utils.h"
#include "magia_utils.h"
#include "mlkem.h"
#include "ntt_params.h"

#define ALIGNMENT            (4)

/* Aligns the given address to 4-byte  */
#define ALIGN_4B(addr)       (((addr) + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1))

#define L1_BASE_TILE         (L1_BASE + (get_hartid() * L1_TILE_OFFSET))

/* Define contiguous memory layout for NTT params and data */
#define NTT_PARAMS_BASE       (L1_BASE_TILE)
#define NTT_PARAMS_SIZE       ALIGN_4B(sizeof(ntt_params_t))

#define NTT_COEF_BASE         ALIGN_4B(NTT_PARAMS_BASE + NTT_PARAMS_SIZE)
#define NTT_COEF_SIZE         ALIGN_4B(MLKEM_N * sizeof(uint16_t))

#define NTT_ZETA_BASE         ALIGN_4B(NTT_COEF_BASE + NTT_COEF_SIZE)
#define NTT_ZETA_SIZE         ALIGN_4B(NTT_SPATZ_ZETA_LEN * sizeof(uint16_t))

#define NTT_ZETA_QINV_BASE    ALIGN_4B(NTT_ZETA_BASE + NTT_ZETA_SIZE)
#define NTT_ZETA_QINV_SIZE    ALIGN_4B(NTT_SPATZ_ZETA_LEN * sizeof(uint16_t))

#endif /* NTT_MEM_LAYOUT */
