#include "common.h"
/** Trk_LoadByName @ 0x8002B00C (SLUS_009.24) [confirmed]
 * Res_FindByName + Trk_LoadByIndex(idx,1).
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

s32 Res_FindByName();                               /* extern */
M2C_UNK Trk_LoadByIndex(s32, M2C_UNK);              /* extern */

void Trk_LoadByName(void) {
    Trk_LoadByIndex(Res_FindByName() & 0xFFFF, 1);
}
