/** Tractor_DestroyShipLink @ 0x8008C800 (GAME.OVL) [confirmed]
 * Destructor +0x4c: source ext+0xBA=0, restores callbacks +0x48/+0x40 saved in +0x5c/+0x60, clears 0x1000 and
 * 0x2000000 from +0xfc of the captured ship and, if rest+0x200000, calls Ai_DispatchOrders, then Obj_Destroy.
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

M2C_UNK Ai_DispatchOrders(void *, void *);          /* extern */
M2C_UNK Obj_Destroy(void *);                        /* extern */
extern M2C_UNK Callback_Nop;
extern s16 D_80058E14;
extern s16 D_80058E16;

void Tractor_DestroyShipLink(void *arg0) {
    s32 temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_a1;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, void **, 0x54);
    temp_a1 = arg0 + 0x54;
    if ((temp_v1 != NULL) && (M2C_FIELD(temp_v1, s8 *, 0xC) != 0)) {
        temp_v0 = M2C_FIELD(temp_v1, void **, 0);
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, s16 *, 0xBA) = 0;
        }
    }
    temp_v1_2 = M2C_FIELD(temp_a1, void **, 4);
    if ((temp_v1_2 != NULL) && (M2C_FIELD(temp_v1_2, s8 *, 0xC) != 0)) {
        temp_a0 = M2C_FIELD(temp_v1_2, s32 *, 0xFC);
        if ((!(temp_a0 & 0x20000) || (D_80058E14 == 0)) && (!(temp_a0 & 0x40000) || (D_80058E16 == 0))) {
            M2C_FIELD(temp_v1_2, s32 *, 0x48) = (s32) M2C_FIELD(temp_a1, s32 *, 8);
            M2C_FIELD(M2C_FIELD(temp_a1, void **, 4), s32 *, 0x40) = (s32) M2C_FIELD(temp_a1, s32 *, 0xC);
        }
        temp_a0_2 = M2C_FIELD(temp_a1, void **, 4);
        M2C_FIELD(temp_a0_2, s32 *, 0xFC) = (s32) (M2C_FIELD(temp_a0_2, s32 *, 0xFC) & ~0x1000);
        temp_a0_3 = M2C_FIELD(temp_a1, void **, 4);
        M2C_FIELD(temp_a0_3, s32 *, 0xFC) = (s32) (M2C_FIELD(temp_a0_3, s32 *, 0xFC) & 0xFDFFFFFF);
        temp_a0_4 = M2C_FIELD(temp_a1, void **, 4);
        if ((M2C_FIELD(temp_a0_4, s32 *, 0x48) == &Callback_Nop) && (M2C_FIELD(temp_a0_4, s32 *, 0xFC) & 0x200000)) {
            Ai_DispatchOrders(temp_a0_4, temp_a1);
        }
    }
    Obj_Destroy(arg0);
}
