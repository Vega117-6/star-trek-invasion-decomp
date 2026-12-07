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

extern void *D_80056C48;
extern M2C_UNK Xa_OnFadeToNextDone;

void func_8004143C(void) {
    void *temp_v0;

    if ((D_80056C48 != NULL) && ((u8) M2C_FIELD(D_80056C48, u8 *, 8) >= 2U) && (M2C_FIELD(D_80056C48, s32 *, 4) != 0)) {
        temp_v0 = M2C_FIELD(D_80056C48, void **, 0x10);
        M2C_FIELD(temp_v0, M2C_UNK **, 0xC) = &Xa_OnFadeToNextDone;
        M2C_FIELD(temp_v0, s8 *, 5) = 0;
        M2C_FIELD(temp_v0, s8 *, 7) = (s8) (((u8) M2C_FIELD(temp_v0, u8 *, 6) >> 5) | 1);
    }
}
