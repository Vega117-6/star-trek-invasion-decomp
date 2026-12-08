#include "common.h"
/** Ai_ResetCloakAttackState @ 0x80113404 (GAME.OVL) [confirmed]
 * Resets the state fields obj+0x54+0xC..0x14 and inverts flag 0x2000 of obj+0x104; called by
 * Ai_UpdateCloakAttack.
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

void Ai_ResetCloakAttackState(void *arg0, void *arg1) {
    M2C_FIELD(arg1, s8 *, 0x10) = 1;
    M2C_FIELD(arg1, s16 *, 0xE) = 0;
    M2C_FIELD(arg1, s16 *, 0xC) = 0;
    M2C_FIELD(arg1, s16 *, 0x12) = 0;
    M2C_FIELD(arg1, s8 *, 0x11) = 0;
    M2C_FIELD(arg1, s16 *, 0x14) = -1;
    M2C_FIELD(arg0, s32 *, 0x104) = (s32) (M2C_FIELD(arg0, s32 *, 0x104) ^ 0x2000);
}
