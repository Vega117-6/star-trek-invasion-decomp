#include "common.h"
/** Math_ScaleMatrixRot @ 0x800199F0 (SLUS_009.24) [confirmed]
 * multiplies the 9 rotation shorts by param_3 and divides by 256 (8.8 scale).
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

void Math_ScaleMatrixRot(void *arg0, void *arg1, s32 arg2) {
    M2C_FIELD(arg1, s16 *, 0) = (s16) ((s32) (M2C_FIELD(arg0, s16 *, 0) * arg2) >> 8);
    M2C_FIELD(arg1, s16 *, 6) = (s16) ((s32) (M2C_FIELD(arg0, s16 *, 6) * arg2) >> 8);
    M2C_FIELD(arg1, s16 *, 0xC) = (s16) ((s32) (M2C_FIELD(arg0, s16 *, 0xC) * arg2) >> 8);
    M2C_FIELD(arg1, s16 *, 2) = (s16) ((s32) (M2C_FIELD(arg0, s16 *, 2) * arg2) >> 8);
    M2C_FIELD(arg1, s16 *, 8) = (s16) ((s32) (M2C_FIELD(arg0, s16 *, 8) * arg2) >> 8);
    M2C_FIELD(arg1, s16 *, 0xE) = (s16) ((s32) (M2C_FIELD(arg0, s16 *, 0xE) * arg2) >> 8);
    M2C_FIELD(arg1, s16 *, 4) = (s16) ((s32) (M2C_FIELD(arg0, s16 *, 4) * arg2) >> 8);
    M2C_FIELD(arg1, s16 *, 0xA) = (s16) ((s32) (M2C_FIELD(arg0, s16 *, 0xA) * arg2) >> 8);
    M2C_FIELD(arg1, s16 *, 0x10) = (s16) ((s32) (M2C_FIELD(arg0, s16 *, 0x10) * arg2) >> 8);
}
