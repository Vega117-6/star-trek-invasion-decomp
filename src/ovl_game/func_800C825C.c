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

void func_800C825C(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;

    temp_v1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), void **, 0x144);
    M2C_FIELD(temp_v1, s32 *, 0x20) = (s32) (M2C_FIELD(temp_v1, s32 *, 0x20) & ~1);
    temp_v1_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), void **, 0x144);
    M2C_FIELD(temp_v1_2, s32 *, 0x20) = (s32) (M2C_FIELD(temp_v1_2, s32 *, 0x20) & ~2);
    temp_v1_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), void **, 0x144);
    M2C_FIELD(temp_v1_3, s32 *, 0x30) = (s32) (M2C_FIELD(temp_v1_3, s32 *, 0x30) & ~1);
    temp_v1_4 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), void **, 0x144);
    M2C_FIELD(temp_v1_4, s32 *, 0x30) = (s32) (M2C_FIELD(temp_v1_4, s32 *, 0x30) & ~2);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), s8 *, 0xC) = 0x67;
}
