#include "common.h"
/** Ai_OrderStartShipArcs @ 0x800ABA6C (GAME.OVL) [confirmed]
 * Order 43: if ext+0x164 is empty it allocates it (0x164 bytes) and calls Fx_InitShipArcs(ship, arg1, arg3,
 * arg2*30, 8, block); then Ai_FinishOrder. Electric arcs on the ship.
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

M2C_UNK Ai_FinishOrder(void **);                    /* extern */
s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */
M2C_UNK Fx_InitShipArcs(void **, s32, s32, s32, s32, s32); /* extern */
s32 Mem_Alloc(M2C_UNK);                             /* extern */

void Ai_OrderStartShipArcs(void *arg0) {
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    void **temp_s0_2;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    temp_s2 = M2C_FIELD(arg0, s32 *, 8);
    temp_s3 = M2C_FIELD(arg0, s32 *, 0x10);
    temp_s1 = M2C_FIELD(arg0, s32 *, 0xC) * 0x1E;
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        temp_s0_2 = M2C_FIELD(temp_s0, void ***, 0x1C);
        if (M2C_FIELD(*temp_s0_2, s32 *, 0x164) == 0) {
            M2C_FIELD(*temp_s0_2, s32 *, 0x164) = Mem_Alloc(0x164);
            Fx_InitShipArcs(temp_s0_2, temp_s2, temp_s3, temp_s1, 8, M2C_FIELD(*temp_s0_2, s32 *, 0x164));
        }
        Ai_FinishOrder(temp_s0_2);
    }
}
