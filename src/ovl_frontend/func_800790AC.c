/** Tween_InitGrow @ 0x800790AC (FRONTEND.OVL) [confirmed]
 * Two axes: x from 0 to widget width (+0x1C<<16) and y from 0 to height (+0x1E<<16), step = distance/param_3,
 * delay +0x18=param_4; callers *_InitPanelWidget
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

void Tween_InitGrow(void *arg0, void *arg1, s16 arg2, s32 arg3) {
    s32 temp_v0;
    s32 temp_v0_2;

    M2C_FIELD(arg1, s32 *, 0x18) = arg3;
    M2C_FIELD(arg1, s32 *, 0) = 0;
    temp_v0 = M2C_FIELD(arg0, s16 *, 0x1C) << 0x10;
    M2C_FIELD(arg1, s32 *, 0xC) = 0;
    M2C_FIELD(arg1, s32 *, 4) = temp_v0;
    M2C_FIELD(arg1, s32 *, 8) = (s32) (temp_v0 / arg2);
    temp_v0_2 = M2C_FIELD(arg0, s16 *, 0x1E) << 0x10;
    M2C_FIELD(arg1, s32 *, 0x10) = temp_v0_2;
    M2C_FIELD(arg1, s32 *, 0x14) = (s32) (temp_v0_2 / arg2);
}
