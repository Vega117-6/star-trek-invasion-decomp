/** Ai_StartAvoidance @ 0x80083CF8 (GAME.OVL) [confirmed]
 * obj+0x100 |= 4, ext+0x146 = 0 (timeout counter), ext+0xDA = duration param_3, ext+0x150 = obstacle. Read by
 * Ai_MoveShip (turns off at 0x1C2 frames or <0x5DC from the point) and Ai_SteerTowards (turns toward ext+0x128).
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

void Ai_StartAvoidance(void *arg0, s32 arg1, s16 arg2) {
    M2C_FIELD(arg0, s32 *, 0x100) = (s32) (M2C_FIELD(arg0, s32 *, 0x100) | 4);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x146) = 0;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0xDA) = arg2;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x150) = arg1;
}
