/** Cd_RegisterDriver @ 0x80040308 (SLUS_009.24) [confirmed]
 * Read: if the slot for the type (table 0x800699A0[*param_1]) is empty, registers it and calls its init (+8).
 * Called from main and Res_Init.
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

extern M2C_UNK D_800699A0;

void Cd_RegisterDriver(void *arg0) {
    void **temp_v1;

    temp_v1 = (M2C_FIELD(arg0, u8 *, 0) * 4) + (u8 *)&D_800699A0;
    if (*temp_v1 == NULL) {
        *temp_v1 = arg0;
        M2C_FIELD(arg0, M2C_UNK (**)(), 8)();
    }
}
