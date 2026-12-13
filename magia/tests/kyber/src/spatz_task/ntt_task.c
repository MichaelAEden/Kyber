#include "tile.h"
#include "ntt_params.h"

int ntt_task(void)
{
    volatile ntt_params_t *params;
    uintptr_t params_addr;
    _Float16 *A;
    _Float16 *B;
    _Float16 *C;

    params_addr = mmio32(SPATZ_DATA);
    params      = (volatile ntt_params_t *)params_addr;

    A   = (_Float16 *)params->chunk_A;
    B   = (_Float16 *)params->chunk_B;
    C   = (_Float16 *)params->chunk_C;

    // Load A, B into vector registers v0, v8.
    asm volatile("vle16.v v0, (%0)" ::"r"(A));
    asm volatile("vle16.v v8, (%0)" ::"r"(B));

    // Add A, B, store result in vector register v16.
    asm volatile("vfadd.vv v16, v0, v8");

    // Store result into memory.
    asm volatile("vse16.v v16, (%0)" ::"r"(C));

    return 0;
}
