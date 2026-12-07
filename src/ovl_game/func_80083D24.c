/** Ai_StopAvoidance @ 0x80083D24 (GAME.OVL) [confirmed]
 * obj+0x100 &= ~0x404, ext+0xDA = 0 and ext+0x150 = 0: exact inverse of Ai_StartAvoidance. Callers Ai_MoveShip
 * (timeout), Ai_UpdateCombat, Ai_UpdateCloakAttack.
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

void Ai_StopAvoidance(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x100) = (s32) (M2C_FIELD(arg0, s32 *, 0x100) & ~0x404);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0xDA) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x150) = 0;
}
