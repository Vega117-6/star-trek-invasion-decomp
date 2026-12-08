#include "common.h"
/** SetIntrMask @ 0x8004869C (SLUS_009.24) [guessed]
 * swaps and returns I_MASK (0x1F801074); called by libgpu functions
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

extern u16 *D_80051128;

u16 SetIntrMask(u16 arg0) {
    u16 temp_v0;

    temp_v0 = *D_80051128;
    *D_80051128 = arg0;
    return temp_v0;
}
