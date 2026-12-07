/** Vec3_ApplyMatrixInPlace @ 0x80085C20 (GAME.OVL) [confirmed]
 * One-liner: ApplyMatrixLV(m,v,v), no direct caller in the decompile; sits among the Vec3_* helpers.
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

M2C_UNK ApplyMatrixLV(M2C_UNK, s32, s32);           /* extern */

void Vec3_ApplyMatrixInPlace(s32 arg0, M2C_UNK arg1) {
    ApplyMatrixLV(arg1, arg0, arg0);
}
