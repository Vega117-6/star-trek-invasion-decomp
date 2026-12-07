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

M2C_UNK MulMatrix0(void *, s32, s32);               /* extern */
M2C_UNK Obj_DrawModel(s32);                         /* extern */
extern s32 D_80056964;
extern s16 D_80058DCC;
extern M2C_UNK D_8005BDA8;

void func_800E31C0(s32 arg0) {
    void *temp_a0;

    temp_a0 = (D_80058DCC * 0x1C0) + (u8 *)&D_8005BDA8;
    MulMatrix0(temp_a0 + 0x1C, M2C_FIELD(temp_a0, s32 *, 0x150) + 0x34, arg0 + 0x10C);
    D_80056964 = 0x803080;
    Obj_DrawModel(arg0);
    D_80056964 = 0;
}
