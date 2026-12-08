#include "common.h"
/** Cd_ReadDrvInit @ 0x80040E2C (SLUS_009.24) [confirmed]
 * Pointer to +8 (init) of the READ driver struct 0x8004FA88: Mem_AllocTop(0x800) into 0x800699BC and 0x80056C2C
 * = buffer+0x7F0.
 */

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

s32 Mem_AllocTop(M2C_UNK);                          /* extern */
extern s32 D_80056C2C;
extern s32 D_800699BC;

void Cd_ReadDrvInit(void) {
    s32 temp_v0;

    temp_v0 = Mem_AllocTop(0x800);
    D_800699BC = temp_v0;
    D_80056C2C = temp_v0 + 0x7F0;
}
