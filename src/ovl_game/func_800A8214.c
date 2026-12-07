/** Ai_OrderStartCaptureBeam @ 0x800A8214 (GAME.OVL) [confirmed]
 * Order 12: creates two objects: debris vent (Ai_UpdateDebrisVenting: arg1 times, every arg2*30 frames,
 * parameters arg3/arg4) and capture beam (Ai_UpdateCaptureBeam, closing Ai_FreeCaptureBeam, buffer 0x98);
 * changes the part flags ext+0x144 (+0x10/0x20/0x30/0x40) and calls Fx_ExplodeAtPartPoints. Ai_FinishOrder
 * immediately.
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
M2C_UNK Fx_ExplodeAtPartPoints(void *, M2C_UNK);    /* extern */
s32 Mem_Alloc(M2C_UNK);                             /* extern */
void *Obj_Create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
extern M2C_UNK Ai_FreeCaptureBeam;
extern M2C_UNK Ai_UpdateCaptureBeam;
extern M2C_UNK Ai_UpdateDebrisVenting;

void Ai_OrderStartCaptureBeam(void *arg0) {
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_v1;
    void *temp_s1;
    void *temp_s4;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;
    void *temp_v1_7;
    void *temp_v1_8;
    void *temp_v1_9;

    temp_s4 = M2C_FIELD(arg0, void **, 4);
    temp_s3 = M2C_FIELD(arg0, s32 *, 8);
    temp_s2 = M2C_FIELD(arg0, s32 *, 0xC);
    temp_s5 = M2C_FIELD(arg0, s32 *, 0x10);
    temp_s6 = M2C_FIELD(arg0, s32 *, 0x14);
    if (Ai_IsPlacedObjectAlive(temp_s4) != 0) {
        temp_s1 = M2C_FIELD(temp_s4, void **, 0x1C);
        temp_v0 = Obj_Create(0, 0, 0, 0, 1);
        M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Ai_UpdateDebrisVenting;
        temp_v1 = temp_s2 * 0x1E;
        M2C_FIELD(temp_v0, s32 *, 0x54) = temp_s3;
        M2C_FIELD(temp_v0, s32 *, 0x58) = temp_v1;
        M2C_FIELD(temp_v0, s32 *, 0x5C) = temp_v1;
        M2C_FIELD(temp_v0, s32 *, 0x60) = temp_s5;
        M2C_FIELD(temp_v0, s32 *, 0x64) = temp_s6;
        M2C_FIELD(temp_v0, void **, 0xD0) = temp_s1;
        M2C_FIELD(temp_v0, s32 *, 0xD4) = (s32) M2C_FIELD(temp_s1, s16 *, 0x164);
        temp_v1_2 = M2C_FIELD(temp_s1, void **, 0x144);
        M2C_FIELD(temp_v1_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_v1_2, s32 *, 0x40) & ~1);
        temp_v1_3 = M2C_FIELD(temp_s1, void **, 0x144);
        M2C_FIELD(temp_v1_3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_v1_3, s32 *, 0x40) & ~2);
        temp_v1_4 = M2C_FIELD(temp_s1, void **, 0x144);
        M2C_FIELD(temp_v1_4, s32 *, 0x10) = (s32) (M2C_FIELD(temp_v1_4, s32 *, 0x10) & ~1);
        temp_v1_5 = M2C_FIELD(temp_s1, void **, 0x144);
        M2C_FIELD(temp_v1_5, s32 *, 0x10) = (s32) (M2C_FIELD(temp_v1_5, s32 *, 0x10) & ~2);
        temp_v1_6 = M2C_FIELD(temp_s1, void **, 0x144);
        M2C_FIELD(temp_v1_6, s32 *, 0x20) = (s32) (M2C_FIELD(temp_v1_6, s32 *, 0x20) | 1);
        temp_v1_7 = M2C_FIELD(temp_s1, void **, 0x144);
        M2C_FIELD(temp_v1_7, s32 *, 0x20) = (s32) (M2C_FIELD(temp_v1_7, s32 *, 0x20) | 2);
        temp_v1_8 = M2C_FIELD(temp_s1, void **, 0x144);
        M2C_FIELD(temp_v1_8, s32 *, 0x30) = (s32) (M2C_FIELD(temp_v1_8, s32 *, 0x30) | 1);
        temp_v1_9 = M2C_FIELD(temp_s1, void **, 0x144);
        M2C_FIELD(temp_v1_9, s32 *, 0x30) = (s32) (M2C_FIELD(temp_v1_9, s32 *, 0x30) | 2);
        Fx_ExplodeAtPartPoints(temp_s1, -2);
        temp_v0_2 = Obj_Create(0, 0, 0, 0, 1);
        M2C_FIELD(temp_v0_2, M2C_UNK **, 0x48) = &Ai_UpdateCaptureBeam;
        M2C_FIELD(temp_v0_2, void **, 0xD0) = temp_s1;
        M2C_FIELD(temp_v0_2, M2C_UNK **, 0x4C) = &Ai_FreeCaptureBeam;
        M2C_FIELD(temp_v0_2, s32 *, 0x54) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0x5C) = Mem_Alloc(0x98);
        M2C_FIELD(temp_v0_2, s32 *, 0x58) = 0;
        Ai_FinishOrder(M2C_FIELD(temp_s4, void **, 0x1C));
    }
}
