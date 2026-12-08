#include "common.h"
/** Ai_StartCapitalAttack @ 0x80084AB4 (GAME.OVL) [confirmed]
 * Clears obj+0x54+0x6C and installs Ai_UpdateCapitalAttack in obj+0x48. Sole caller Ai_StartAttack, for
 * attackers with +0xFC&0x100000 against non-capital targets.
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

extern M2C_UNK Ai_UpdateCapitalAttack;

void Ai_StartCapitalAttack(void *arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, s8 *, 0x6C) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x48) = &Ai_UpdateCapitalAttack;
}
