#include "common.h"
/** Lib_McrdLatchSwEvent8000 @ 0x8009314C (FRONTEND.OVL) [confirmed]
 * Registered by Lib_McrdOpenEvents for class 0xF4000001 and spec 0x8000. Writes 1 to 0x800AFC94.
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

extern s32 D_800AFC94;

s32 Lib_McrdLatchSwEvent8000(void) {
    D_800AFC94 = 1;
    return 0;
}
