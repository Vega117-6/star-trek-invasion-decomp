#include "common.h"
/** Ai_OrderStartShockwave @ 0x800ACA48 (GAME.OVL) [confirmed]
 * Order 58: obj+0xFC |= 0x800000 (no damage) and Fx_StartShockwave(ship, arg1*30, arg2*30). Does not call
 * Ai_FinishOrder (the order stays until the effect replaces the update).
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

s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */
M2C_UNK Fx_StartShockwave(void *, s32, s32);        /* extern */

void Ai_OrderStartShockwave(void *arg0) {
    s32 temp_s1;
    s32 temp_s2;
    void *temp_a0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    temp_s1 = M2C_FIELD(arg0, s32 *, 8);
    temp_s2 = M2C_FIELD(arg0, s32 *, 0xC);
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        temp_a0 = M2C_FIELD(temp_s0, void **, 0x1C);
        M2C_FIELD(temp_a0, s32 *, 0xFC) = (s32) (M2C_FIELD(temp_a0, s32 *, 0xFC) | 0x800000);
        Fx_StartShockwave(temp_a0, temp_s1 * 0x1E, temp_s2 * 0x1E);
    }
}
