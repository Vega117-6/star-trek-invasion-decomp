/** Ai_OrderAttachToParent @ 0x800ACAC4 (GAME.OVL) [confirmed]
 * Order 59: arg1 = parent ship -> Obj_AttachToParent(ship, parent); arg1 == -1 detaches it (flags 0x10000/0x80
 * according to obj+0x68/0x6C, rest) and Ai_FinishOrder. Both must be alive.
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
s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */
M2C_UNK Obj_AttachToParent(void *, s32);            /* extern */
extern M2C_UNK Callback_Nop;

void Ai_OrderAttachToParent(void *arg0) {
    void *temp_a0;
    void *temp_s0;
    void *temp_s1;
    void *temp_v1;

    temp_s1 = M2C_FIELD(arg0, void **, 4);
    temp_s0 = M2C_FIELD(arg0, void **, 8);
    if (Ai_IsPlacedObjectAlive(temp_s1) != 0) {
        if (temp_s0 == (void *)-1) {
            temp_a0 = M2C_FIELD(temp_s1, void **, 0x1C);
            if (M2C_FIELD(temp_a0, s32 *, 0x68) != 0) {
                M2C_FIELD(temp_a0, s32 *, 0xFC) = (s32) (M2C_FIELD(temp_a0, s32 *, 0xFC) | 0x10000);
            }
            if (M2C_FIELD(temp_a0, s32 *, 0x6C) != 0) {
                temp_v1 = M2C_FIELD(temp_s1, void **, 0x1C);
                M2C_FIELD(temp_v1, s32 *, 0xFC) = (s32) (M2C_FIELD(temp_v1, s32 *, 0xFC) | 0x80);
            }
            M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x1C), M2C_UNK **, 0x48) = &Callback_Nop;
            Ai_FinishOrder(M2C_FIELD(temp_s1, void **, 0x1C));
            return;
        }
        if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
            Obj_AttachToParent(M2C_FIELD(temp_s1, void **, 0x1C), M2C_FIELD(temp_s0, s32 *, 0x1C));
        }
    }
}
