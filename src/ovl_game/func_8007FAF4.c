/** Math_ScaleVectorMulDiv @ 0x8007FAF4 (GAME.OVL) [confirmed]
 * v = (((v*param_2)>>12)*param_3)/param_4 for the three components (division-by-zero trap), then multiplied by
 * param_5 if !=1; in Path_BuildSplineControls with factors 10 and -10 for the tangents.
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

void Math_ScaleVectorMulDiv(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((s32) (((s32) (M2C_FIELD(arg0, s32 *, 0) * arg1) >> 0xC) * arg2) / arg3);
    M2C_FIELD(arg0, s32 *, 4) = (s32) ((s32) (((s32) (M2C_FIELD(arg0, s32 *, 4) * arg1) >> 0xC) * arg2) / arg3);
    M2C_FIELD(arg0, s32 *, 8) = (s32) ((s32) (((s32) (M2C_FIELD(arg0, s32 *, 8) * arg1) >> 0xC) * arg2) / arg3);
    if (arg4 != 1) {
        M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) * arg4);
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) * arg4);
        M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) * arg4);
    }
}
