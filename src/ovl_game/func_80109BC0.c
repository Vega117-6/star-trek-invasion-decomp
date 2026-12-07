/** Fx_FreeSortGroups @ 0x80109BC0 (GAME.OVL) [confirmed]
 * Sole caller Fx_FreeAll (0x800D6860): Mem_Free(*0x80121180), the pool of 29 sort groups.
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

M2C_UNK Mem_Free(s32);                              /* extern */
extern s32 D_80121180;

void Fx_FreeSortGroups(void) {
    Mem_Free(D_80121180);
}
