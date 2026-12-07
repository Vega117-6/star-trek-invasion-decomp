/** Ai_EndAttack @ 0x80082EF4 (GAME.OVL) [confirmed]
 * If obj+0x104&0x4000000 (order 4, Ai_OrderAttack) clears obj+0x100&0x18 and tries to retarget with
 * Ai_TryRetargetFromOrder; if none is found or the flag is off, calls Ai_FinishOrder. Sole caller
 * Ai_UpdateAttack.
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

M2C_UNK Ai_FinishOrder(void *);                     /* extern */
s32 Ai_TryRetargetFromOrder();                      /* extern */

void Ai_EndAttack(void *arg0) {
    if (!(M2C_FIELD(arg0, s32 *, 0x104) & 0x04000000) || (M2C_FIELD(arg0, s32 *, 0x100) = (s32) (M2C_FIELD(arg0, s32 *, 0x100) & ~0x18), (Ai_TryRetargetFromOrder() == 0))) {
        Ai_FinishOrder(arg0);
    }
}
