#include "common.h"
/** Mem_Reset @ 0x8003D104 (SLUS_009.24) [confirmed]
 * Descriptor +8/+0xC = first block, +0x14 free = size-4 and header of the first block = size-4 (a single free
 * block). Only caller: Mem_Init.
 */

/* machine draft (m2c), tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void *D_80056AAC;

void Mem_Reset(void) {
    s32 *temp_a0;
    s32 temp_v1;

    temp_a0 = M2C_FIELD(D_80056AAC, s32 **, 0);
    temp_v1 = M2C_FIELD(D_80056AAC, s32 *, 0x10) - 4;
    M2C_FIELD(D_80056AAC, s32 **, 0xC) = temp_a0;
    M2C_FIELD(D_80056AAC, s32 **, 8) = temp_a0;
    M2C_FIELD(D_80056AAC, s32 *, 0x14) = temp_v1;
    *M2C_FIELD(D_80056AAC, s32 **, 0) = temp_v1;
}
