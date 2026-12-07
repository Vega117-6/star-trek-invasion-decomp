/** Trk_ReadArray @ 0x8002B854 (SLUS_009.24) [confirmed]
 * Trk_ReadArray(cursor, destination, count, element size): if count!=0 allocates count*size with Mem_Alloc,
 * memcpy from the cursor and advances it. Used by Trk_Parse for many slot tables (elements of 4, 8, 0x14, 0x2C,
 * 0xC, 0x10 bytes), not only LODC.
 */
#include "common.h"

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

s32 Mem_Alloc(s32);                                 /* extern */
M2C_UNK memcpy(s32, s32, s32);                      /* extern */

void Trk_ReadArray(s32 *arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s32 temp_lo;
    s32 temp_v0;

    if (arg2 != 0) {
        temp_lo = arg2 * arg3;
        temp_v0 = Mem_Alloc(temp_lo);
        *arg1 = temp_v0;
        memcpy(temp_v0, *arg0, temp_lo);
        *arg0 += temp_lo;
    }
}
