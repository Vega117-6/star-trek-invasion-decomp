#include "common.h"
/** Script_Cmd_SetCollisionAvoidance @ 0x800A2938 (GAME.OVL) [confirmed]
 * Cmd 47, 2 args: a0=-1 -> 0x8011b420=(a1!=0), which lets Ai_UpdateCollisionAvoidance run even when
 * 0x8011c36c!=0; otherwise callback 800a298c per ship. a1: 0 x30, 1 x4. 34 uses in 11 DSMs.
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

M2C_UNK Script_ApplyToTargetReset(s32, void *, M2C_UNK *); /* extern */
extern s8 D_8011B420;
extern M2C_UNK Script_SetShipAvoidanceEnabled;

s32 Script_Cmd_SetCollisionAvoidance(s32 arg0, void *arg1) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg1, s32 *, 0);
    if (temp_a0 != -1) {
        Script_ApplyToTargetReset(temp_a0, arg1 + 4, &Script_SetShipAvoidanceEnabled);
    } else {
        D_8011B420 = M2C_FIELD(arg1, s32 *, 4) != 0;
    }
    return 1;
}
