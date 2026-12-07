/** Tween_InitPulse @ 0x80079020 (FRONTEND.OVL) [confirmed]
 * Writes +0=0 (value), +4=0xC00000 (target 0xC0), +8=0x88888 (step), +0x18=delay, +0x1C=0x800000 (rest 0x80);
 * callers ModelScreen_AnimateIn and PadConfig_InitPulseWidget; read by Tween_ApplyPulse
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

void Tween_InitPulse(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x1C) = 0x800000;
    M2C_FIELD(arg0, s32 *, 0x18) = arg1;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0xC00000;
    M2C_FIELD(arg0, s32 *, 8) = 0x88888;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
}
