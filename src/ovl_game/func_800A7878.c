/** Obj_UpdateAttachedOffset @ 0x800A7878 (GAME.OVL) [confirmed]
 * Callback (no direct caller): child +0xd0 placed at parent +0xd8 position plus offset +0xac rotated by its
 * matrix +0x10c; if +0x54!=0 also combined matrix MulMatrix0; if either is not alive (+0xc) calls +0x4c.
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

M2C_UNK ApplyMatrixLV(void *, void *, void *);      /* extern */
M2C_UNK MulMatrix0(void *, void *, void *);         /* extern */

void Obj_UpdateAttachedOffset(void *arg0) {
    void *temp_s0;
    void *temp_s1;
    void *temp_s3;

    temp_s3 = M2C_FIELD(arg0, void **, 0xD8);
    temp_s1 = M2C_FIELD(arg0, void **, 0xD0);
    if ((M2C_FIELD(temp_s3, s8 *, 0xC) != 0) && (M2C_FIELD(temp_s1, s8 *, 0xC) != 0)) {
        if (M2C_FIELD(arg0, s32 *, 0x54) != 0) {
            temp_s0 = temp_s3 + 0x10C;
            ApplyMatrixLV(temp_s0, arg0 + 0xAC, temp_s1 + 0x14);
            M2C_FIELD(temp_s1, s32 *, 0x14) = (s32) (M2C_FIELD(temp_s1, s32 *, 0x14) + M2C_FIELD(temp_s3, s32 *, 0x14));
            M2C_FIELD(temp_s1, s32 *, 0x18) = (s32) (M2C_FIELD(temp_s1, s32 *, 0x18) + M2C_FIELD(temp_s3, s32 *, 0x18));
            M2C_FIELD(temp_s1, s32 *, 0x1C) = (s32) (M2C_FIELD(temp_s1, s32 *, 0x1C) + M2C_FIELD(temp_s3, s32 *, 0x1C));
            MulMatrix0(temp_s0, arg0 + 0x10C, temp_s1 + 0x10C);
            return;
        }
        ApplyMatrixLV(temp_s3 + 0x10C, arg0 + 0xAC, temp_s1 + 0x14);
        M2C_FIELD(temp_s1, s32 *, 0x14) = (s32) (M2C_FIELD(temp_s1, s32 *, 0x14) + M2C_FIELD(temp_s3, s32 *, 0x14));
        M2C_FIELD(temp_s1, s32 *, 0x18) = (s32) (M2C_FIELD(temp_s1, s32 *, 0x18) + M2C_FIELD(temp_s3, s32 *, 0x18));
        M2C_FIELD(temp_s1, s32 *, 0x1C) = (s32) (M2C_FIELD(temp_s1, s32 *, 0x1C) + M2C_FIELD(temp_s3, s32 *, 0x1C));
        return;
    }
    M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x4C)(arg0);
}
