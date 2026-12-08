#include "common.h"
/** Tween_InitFadeIn @ 0x80079054 (FRONTEND.OVL) [confirmed]
 * Value 0 -> target 0x800000 with step 0x800000/param_2 (division, traps if 0), delay +0x18=param_3; callers
 * AudioMenu_Init*Bar, DualAiMenu_InitRowItemWidget, PadConfig_InitButton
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

void Tween_InitFadeIn(void *arg0, s16 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x18) = arg2;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0x800000;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 8) = (s32) (0x800000 / arg1);
}
