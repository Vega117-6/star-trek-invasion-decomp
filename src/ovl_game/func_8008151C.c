/** Ship_AddForwardOffset @ 0x8008151C (GAME.OVL) [confirmed]
 * Read: param_2 += (+0x110,+0x116,+0x11c)*param_3>>12; callers Ai_SetPointBehindShip, Ai_StartPathToRandomNode,
 * Ai_StartRangePathLeg.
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

void Ship_AddForwardOffset(void *arg0, void *arg1, s32 arg2) {
    M2C_FIELD(arg1, s32 *, 0) = (s32) (M2C_FIELD(arg1, s32 *, 0) + ((s32) (M2C_FIELD(arg0, s16 *, 0x110) * arg2) >> 0xC));
    M2C_FIELD(arg1, s32 *, 4) = (s32) (M2C_FIELD(arg1, s32 *, 4) + ((s32) (M2C_FIELD(arg0, s16 *, 0x116) * arg2) >> 0xC));
    M2C_FIELD(arg1, s32 *, 8) = (s32) (M2C_FIELD(arg1, s32 *, 8) + ((s32) (M2C_FIELD(arg0, s16 *, 0x11C) * arg2) >> 0xC));
}
