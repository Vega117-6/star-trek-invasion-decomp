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

extern M2C_UNK Mother_OnDestroyed;

void func_800C68A4(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, void **, 0x1C);
    if ((temp_v1 != NULL) && (M2C_FIELD(temp_v1, s32 *, 0) != 0)) {
        M2C_FIELD(temp_v1, M2C_UNK **, 0x50) = &Mother_OnDestroyed;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x1C);
        M2C_FIELD(temp_v1_2, s32 *, 0x104) = (s32) (M2C_FIELD(temp_v1_2, s32 *, 0x104) | 8);
    }
}
