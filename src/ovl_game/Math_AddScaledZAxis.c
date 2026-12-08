#include "common.h"
/** Math_AddScaledZAxis @ 0x80081580 (GAME.OVL) [confirmed]
 * param_2 += Z column of MATRIX param_1 (shorts +4,+0xa,+0x10) * (param_3>>6) >>6; called by
 * Ai_ComputeAvoidPoint, Ai_SetEvadeWaypoint, Ai_UpdateStrafeTargetOrder to shift a point along the forward axis.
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

void Math_AddScaledZAxis(void *arg0, void *arg1, s32 arg2) {
    s32 temp_a2;

    temp_a2 = arg2 >> 6;
    M2C_FIELD(arg1, s32 *, 0) = (s32) (M2C_FIELD(arg1, s32 *, 0) + ((s32) (M2C_FIELD(arg0, s16 *, 4) * temp_a2) >> 6));
    M2C_FIELD(arg1, s32 *, 4) = (s32) (M2C_FIELD(arg1, s32 *, 4) + ((s32) (M2C_FIELD(arg0, s16 *, 0xA) * temp_a2) >> 6));
    M2C_FIELD(arg1, s32 *, 8) = (s32) (M2C_FIELD(arg1, s32 *, 8) + ((s32) (M2C_FIELD(arg0, s16 *, 0x10) * temp_a2) >> 6));
}
