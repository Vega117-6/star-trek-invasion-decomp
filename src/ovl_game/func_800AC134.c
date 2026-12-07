/** Ai_OrderReleaseShips @ 0x800AC134 (GAME.OVL) [confirmed]
 * Order 52: for the receiver and for live objects arg1/arg2 sets ext+0x2C = current speed<<8, ext+0x28 = 0,
 * obj+0x48 = Ai_UpdateIdle and detaches them (Obj_Detach; the receiver with Ai_FinishOrder); sets 3 and 1 in the
 * part flags obj+0x144+0x10.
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
M2C_UNK Obj_Detach(void *);                         /* extern */
s32 Obj_GetSpeed(void *);                           /* extern */
extern M2C_UNK Ai_UpdateIdle;

void Ai_OrderReleaseShips(void *arg0) {
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s1;
    void *temp_s2;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    temp_s1 = M2C_FIELD(arg0, void **, 8);
    temp_s2 = M2C_FIELD(arg0, void **, 0xC);
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        temp_s0_2 = M2C_FIELD(temp_s0, void **, 0x1C);
        M2C_FIELD(M2C_FIELD(temp_s0_2, void **, 0), s32 *, 0x2C) = (s32) (Obj_GetSpeed(temp_s0_2) << 8);
        M2C_FIELD(M2C_FIELD(temp_s0_2, void **, 0), s32 *, 0x28) = 0;
        M2C_FIELD(temp_s0_2, M2C_UNK **, 0x48) = &Ai_UpdateIdle;
        Ai_FinishOrder(temp_s0_2);
        temp_v1 = M2C_FIELD(temp_s0_2, void **, 0x144);
        M2C_FIELD(temp_v1, s32 *, 0x10) = (s32) (M2C_FIELD(temp_v1, s32 *, 0x10) | 1);
        temp_v1_2 = M2C_FIELD(temp_s0_2, void **, 0x144);
        M2C_FIELD(temp_v1_2, s32 *, 0x10) = (s32) (M2C_FIELD(temp_v1_2, s32 *, 0x10) | 2);
    }
    if (Ai_IsPlacedObjectAlive(temp_s1) != 0) {
        temp_s0_3 = M2C_FIELD(temp_s1, void **, 0x1C);
        M2C_FIELD(M2C_FIELD(temp_s0_3, void **, 0), s32 *, 0x2C) = (s32) (Obj_GetSpeed(temp_s0_3) << 8);
        M2C_FIELD(M2C_FIELD(temp_s0_3, void **, 0), s32 *, 0x28) = 0;
        M2C_FIELD(temp_s0_3, M2C_UNK **, 0x48) = &Ai_UpdateIdle;
        Obj_Detach(temp_s0_3);
        temp_v1_3 = M2C_FIELD(temp_s0_3, void **, 0x144);
        M2C_FIELD(temp_v1_3, s32 *, 0x10) = (s32) (M2C_FIELD(temp_v1_3, s32 *, 0x10) | 1);
        temp_v1_4 = M2C_FIELD(temp_s0_3, void **, 0x144);
        M2C_FIELD(temp_v1_4, s32 *, 0x10) = (s32) (M2C_FIELD(temp_v1_4, s32 *, 0x10) | 2);
    }
    if (Ai_IsPlacedObjectAlive(temp_s2) != 0) {
        temp_s0_4 = M2C_FIELD(temp_s2, void **, 0x1C);
        M2C_FIELD(M2C_FIELD(temp_s0_4, void **, 0), s32 *, 0x2C) = (s32) (Obj_GetSpeed(temp_s0_4) << 8);
        M2C_FIELD(M2C_FIELD(temp_s0_4, void **, 0), s32 *, 0x28) = 0;
        M2C_FIELD(temp_s0_4, M2C_UNK **, 0x48) = &Ai_UpdateIdle;
        Obj_Detach(temp_s0_4);
    }
}
