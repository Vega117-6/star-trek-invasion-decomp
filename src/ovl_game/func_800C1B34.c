/** Ai_StartGetBehind @ 0x800C1B34 (GAME.OVL) [confirmed]
 * Sets ext+0x144 = 0, combat state ext+0x80 = 0x10, obj+0x104 |= 0x40 and computes the point behind the target
 * (param_2) in obj+0xA0 with Ai_SetPointBehindShip. Callers Ai_ChooseEvasion and Ai_UpdateCombat (state 6, only
 * if the target is the player).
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

M2C_UNK Ai_SetPointBehindShip();                    /* extern */

void Ai_StartGetBehind(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x144) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x80) = 0x10;
    M2C_FIELD(arg0, s32 *, 0x104) = (s32) (M2C_FIELD(arg0, s32 *, 0x104) | 0x40);
    Ai_SetPointBehindShip();
}
