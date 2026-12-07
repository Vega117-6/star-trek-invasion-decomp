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

void func_800C820C(void *arg0) {
    void *temp_a0;
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x1C);
    M2C_FIELD(temp_a1, s32 *, 0xFC) = (s32) (M2C_FIELD(temp_a1, s32 *, 0xFC) | 0x800000);
    temp_a0 = M2C_FIELD(arg0, void **, 0x1C);
    M2C_FIELD(temp_a0, s32 *, 0x100) = (s32) (M2C_FIELD(temp_a0, s32 *, 0x100) | 0x10000000);
}
