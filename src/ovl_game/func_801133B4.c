#include "common.h"
/** Ai_TryArmCloakAttack @ 0x801133B4 (GAME.OVL) [guessed]
 * If *(obj54+0x17)==0 and Ai_IsFrontClearOfCapitalShips gives the go-ahead writes +0x1A=1,+0x17=1,+0x18=0;
 * caller Ai_UpdateCloakAttack, meaning of the fields not proven.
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

s32 Ai_IsFrontClearOfCapitalShips();                /* extern */

void Ai_TryArmCloakAttack(s32 arg0, void *arg1) {
    if ((M2C_FIELD(arg1, u8 *, 0x17) == 0) && (Ai_IsFrontClearOfCapitalShips() != 0)) {
        M2C_FIELD(arg1, s8 *, 0x1A) = 1;
        M2C_FIELD(arg1, u8 *, 0x17) = 1U;
        M2C_FIELD(arg1, s16 *, 0x18) = 0;
    }
}
