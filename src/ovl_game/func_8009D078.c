#include "common.h"
/** Ai_ClearOrderFlags @ 0x8009D078 (GAME.OVL) [confirmed]
 * obj+0x100 &= 0xFFFFFFA7 (clears 0x58), obj+0x104 &= 0x7BFFFFFF (clears 0x84000000), ext+0xDA = 0. Called by
 * Ai_PushOrder and Ai_FinishOrder.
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

void Ai_ClearOrderFlags(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x100) = (s32) (M2C_FIELD(arg0, s32 *, 0x100) & ~0x58);
    M2C_FIELD(arg0, s32 *, 0x104) = (s32) (M2C_FIELD(arg0, s32 *, 0x104) & 0x7BFFFFFF);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0xDA) = 0;
}
