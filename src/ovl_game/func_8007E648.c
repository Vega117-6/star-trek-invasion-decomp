#include "common.h"
/** Ai_OrderStrafeTargetPassive @ 0x8007E648 (GAME.OVL) [confirmed]
 * Handler of type 22: +0x64 = 0x10 (no fire: Ai_UpdateStrafeTargetOrder skips it and at state 3 goes to 7 = end
 * of order), then like type 16: a pass without firing.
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

M2C_UNK Ai_StartPathToRandomNode();                 /* extern */
extern M2C_UNK Ai_UpdateStrafeTargetOrder;

void Ai_OrderStrafeTargetPassive(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x1C);
    M2C_FIELD(temp_s0, s8 *, 0x64) = 0x10;
    Ai_StartPathToRandomNode();
    M2C_FIELD(temp_s0, M2C_UNK **, 0x48) = &Ai_UpdateStrafeTargetOrder;
}
