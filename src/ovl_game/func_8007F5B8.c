#include "common.h"
/** Ai_GetRollMatchAngle @ 0x8007F5B8 (GAME.OVL) [confirmed]
 * Returns ratan2(obj+0x112,+0x114) + ratan2 of the reference ship (sum, 16 bit) and with param_3 saves the roll
 * in ext+0x13E; callers Ai_StartRollMatch and Ai_RollDecelerate.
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

s16 ratan2(s16, s16);                               /* extern */

s16 Ai_GetRollMatchAngle(void *arg0, void *arg1, s32 arg2) {
    s16 temp_s1;
    s16 temp_v1;

    temp_s1 = ratan2(M2C_FIELD(arg0, s16 *, 0x112), M2C_FIELD(arg0, s16 *, 0x114));
    temp_v1 = ratan2(M2C_FIELD(arg1, s16 *, 0x112), M2C_FIELD(arg1, s16 *, 0x114));
    if (arg2 & 0xFF) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x13E) = temp_v1;
    }
    return (s16) (temp_s1 + temp_v1);
}
