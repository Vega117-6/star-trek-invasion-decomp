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

void func_800ED158(void *arg0, void *arg1, void *arg2) {
    s8 temp_v1;

    M2C_FIELD(arg0, void **, 0x2C) = arg1;
    M2C_FIELD(arg0, s32 *, 8) = (s32) ((M2C_FIELD(arg0, s32 *, 8) | 8) & ~2);
    temp_v1 = M2C_FIELD(arg1, s8 *, 0xD);
    if (temp_v1 > 0) {
        M2C_FIELD(arg0, s32 *, 0x30) = (s32) (M2C_FIELD(arg2, s32 *, 0) << temp_v1);
        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg2, s32 *, 4) << M2C_FIELD(arg1, s8 *, 0xD));
        M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg2, s32 *, 8) << M2C_FIELD(arg1, s8 *, 0xD));
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) ((s32) M2C_FIELD(arg2, s32 *, 0) >> -temp_v1);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) ((s32) M2C_FIELD(arg2, s32 *, 4) >> -M2C_FIELD(arg1, s8 *, 0xD));
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) ((s32) M2C_FIELD(arg2, s32 *, 8) >> -M2C_FIELD(arg1, s8 *, 0xD));
}
