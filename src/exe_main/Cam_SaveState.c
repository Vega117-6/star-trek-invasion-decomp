/** Cam_SaveState @ 0x8001F328 (SLUS_009.24) [confirmed]
 * copies target, mode (+0x98), pos, offset, up and matrix of camera param_1 into 0x8005B474+param_1*0x5C (+0x4
 * pos, +0x14 offset, +0x24 up, +0x34 matrix); does not write flag 0x8005B470, which is set elsewhere.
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

M2C_UNK Math_CopyMatrixRot(void *, void *);         /* extern */
M2C_UNK Math_CopyVector(void *, void *);            /* extern */
extern M2C_UNK D_8005B470;
extern M2C_UNK D_8005B538;

void Cam_SaveState(s32 arg0) {
    void *temp_s0;
    void *temp_s1;

    temp_s1 = (arg0 * 0xB0) + (u8 *)&D_8005B538;
    temp_s0 = (arg0 * 0x5C) + (u8 *)&D_8005B470;
    M2C_FIELD(temp_s0, s32 *, 4) = (s32) M2C_FIELD(temp_s1, s32 *, 0);
    M2C_FIELD(temp_s0, u16 *, 0x58) = (u16) M2C_FIELD(temp_s1, u16 *, 0x98);
    Math_CopyVector(temp_s1 + 8, temp_s0 + 8);
    Math_CopyVector(temp_s1 + 0x38, temp_s0 + 0x18);
    Math_CopyVector(temp_s1 + 0x48, temp_s0 + 0x28);
    Math_CopyMatrixRot(temp_s1 + 0x58, temp_s0 + 0x38);
}
