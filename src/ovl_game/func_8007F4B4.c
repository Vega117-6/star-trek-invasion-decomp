#include "common.h"
/** Ai_TurnTowardsBearing @ 0x8007F4B4 (GAME.OVL) [confirmed]
 * Calls Ai_TurnAxis for yaw (obj+0xE) and pitch (obj+0x10); if param_3 (path work area obj+0x54) has flag
 * obj+0x104&0x20000 and (param_3+0x12)!=0 copies instead the precomputed angles obj+0xB8/+0xBA written by
 * Ai_FollowPath (not a formation leader).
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

M2C_UNK Ai_TurnAxis(void *, s32, s32, void *, s32, void *); /* extern */

void Ai_TurnTowardsBearing(void *arg0, s32 arg1, void *arg2) {
    s32 temp_a2;
    s32 temp_a2_2;

    if ((arg2 != NULL) && (M2C_FIELD(arg0, s32 *, 0x104) & 0x20000) && (M2C_FIELD(arg2, u8 *, 0x12) != 0)) {
        M2C_FIELD(arg0, u16 *, 0xE) = (u16) M2C_FIELD(arg2, u16 *, 0x64);
        M2C_FIELD(arg0, u16 *, 0x10) = (u16) M2C_FIELD(arg2, u16 *, 0x66);
        return;
    }
    temp_a2 = M2C_FIELD(arg0, s32 *, 0);
    Ai_TurnAxis(arg0, temp_a2 + 0x34, temp_a2 + 0x40, arg0 + 0xE, arg1, arg2);
    temp_a2_2 = M2C_FIELD(arg0, s32 *, 0);
    Ai_TurnAxis(arg0, temp_a2_2 + 0x38, temp_a2_2 + 0x44, arg0 + 0x10, arg1, arg2);
}
