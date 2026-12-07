/** Stars_Free @ 0x8003B11C (SLUS_009.24) [confirmed]
 * Verified: if 0x80056BE0!=0 Mem_Free and zeroes it. Callers: Game_Main and MissionSelect_Close (OVL_FE
 * 0x8008A9E0).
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
s32 D_80056BE0;

void Stars_Free(void) {
    if (D_80056BE0 != 0) {
        Mem_Free(D_80056BE0);
        D_80056BE0 = 0;
    }
}
