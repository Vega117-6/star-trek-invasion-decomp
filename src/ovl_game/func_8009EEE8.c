#include "common.h"
/** Script_AllocTable @ 0x8009EEE8 (GAME.OVL) [confirmed]
 * Frees the old pointer *param_1 with Mem_Free and allocates param_2*param_3 bytes with Mem_Alloc; returns the
 * size.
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

s32 Mem_Alloc(s32);                                 /* extern */
M2C_UNK Mem_Free(s32);                              /* extern */

s32 Script_AllocTable(s32 *arg0, s32 arg1, s32 arg2) {
    s32 temp_a0;
    s32 temp_lo;

    temp_a0 = *arg0;
    if (temp_a0 != 0) {
        Mem_Free(temp_a0);
    }
    temp_lo = (arg1 & 0xFFFF) * (arg2 & 0xFFFF);
    *arg0 = Mem_Alloc(temp_lo);
    return temp_lo;
}
