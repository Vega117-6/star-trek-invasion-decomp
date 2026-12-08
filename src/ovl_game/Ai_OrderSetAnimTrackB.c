#include "common.h"
/** Ai_OrderSetAnimTrackB @ 0x800AA228 (GAME.OVL) [confirmed]
 * Order 39: Obj_SetAnimTrackB(ship, arg1, arg2, arg3) and Ai_FinishOrder.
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

M2C_UNK Ai_FinishOrder(s32);                        /* extern */
s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */
M2C_UNK Obj_SetAnimTrackB(s32, s32, s32, s32);      /* extern */

void Ai_OrderSetAnimTrackB(void *arg0) {
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    temp_s1 = M2C_FIELD(arg0, s32 *, 8);
    temp_s2 = M2C_FIELD(arg0, s32 *, 0xC);
    temp_s3 = M2C_FIELD(arg0, s32 *, 0x10);
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        temp_s0_2 = M2C_FIELD(temp_s0, s32 *, 0x1C);
        Obj_SetAnimTrackB(temp_s0_2, temp_s1, temp_s2, temp_s3);
        Ai_FinishOrder(temp_s0_2);
    }
}
