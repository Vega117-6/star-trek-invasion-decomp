#include "common.h"
/** Lib_McrdIsIdle @ 0x80093120 (FRONTEND.OVL) [confirmed]
 * libmcrd internal: returns 1 if the event stack is empty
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

extern u32 D_800AA94C;

u32 Lib_McrdIsIdle(void) {
    return (u32) D_800AA94C >> 0x1F;
}
