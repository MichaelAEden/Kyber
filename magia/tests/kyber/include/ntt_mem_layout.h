#ifndef NTT_MEM_LAYOUT
#define NTT_MEM_LAYOUT

#include "magia_tile_utils.h"
#include "magia_utils.h"
#include "ntt_params.h"

#define ALIGNMENT            (4)

/* Aligns the given address to 4-byte  */
#define ALIGN_4B(addr)       (((addr) + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1))

#define L1_BASE_TILE         (L1_BASE + (get_hartid() * L1_TILE_OFFSET))
#define IN_CHUNK_ELEMS       4
#define IN_CHUNK_SIZE        (IN_CHUNK_ELEMS * sizeof(float16))
#define OUT_CHUNK_SIZE       (IN_CHUNK_SIZE)

/* Define contiguous memory layout for NTT params, inputs, outputs */
#define NTT_PARAMS_BASE (L1_BASE_TILE)
#define NTT_PARAMS_SIZE ALIGN_4B(sizeof(ntt_params_t))

#define CHUNK_A_BASE         ALIGN_4B(NTT_PARAMS_BASE + NTT_PARAMS_SIZE)
#define CHUNK_A_SIZE         ALIGN_4B(IN_CHUNK_SIZE)

#define CHUNK_B_BASE         ALIGN_4B(CHUNK_A_BASE + CHUNK_A_SIZE)
#define CHUNK_B_SIZE         ALIGN_4B(IN_CHUNK_SIZE)

#define CHUNK_C_BASE         ALIGN_4B(CHUNK_B_BASE + CHUNK_B_SIZE)
#define CHUNK_C_SIZE         ALIGN_4B(OUT_CHUNK_SIZE)

#endif /* NTT_MEM_LAYOUT */
