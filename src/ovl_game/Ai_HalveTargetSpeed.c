#include "common.h"
/** Ai_HalveTargetSpeed @ 0x80081A7C (GAME.OVL) [confirmed]
 * If ext+0x2C >= (obj+0x60)/2 sets ext+0x28 = ext+0x2C/2 (halves the target speed; obj+0x60 = path speed,
 * written by Ai_InitPathFollow). Callers Ai_FollowPath and Ai_UpdateStrafeTargetOrder.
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

void Ai_HalveTargetSpeed(void **arg0, void *arg1) {
    s32 temp_v1;
    void *temp_a0;

    temp_a0 = *arg0;
    temp_v1 = M2C_FIELD(temp_a0, s32 *, 0x2C);
    if (temp_v1 >= ((s32) M2C_FIELD(arg1, s32 *, 0xC) >> 1)) {
        M2C_FIELD(temp_a0, s32 *, 0x28) = (s32) (temp_v1 >> 1);
    }
}
