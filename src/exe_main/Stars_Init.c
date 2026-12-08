#include "common.h"
/** Stars_Init @ 0x8003B0A8 (SLUS_009.24) [confirmed]
 * Verified: zeroes 0x80056BE0, stores the star count in 0x80056A98, calls Stars_Generate (allocates/fills the
 * star array), Stars_InitDust, Stars_ComputeBudget. Callers: Game_Main (GAME 0x8006CFEC) and MissionSelect_Open
 * (OVL_FE 0x8008A6F4).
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

M2C_UNK Stars_ComputeBudget();                      /* extern */
M2C_UNK Stars_Generate();                           /* extern */
M2C_UNK Stars_InitDust();                           /* extern */
s32 D_80056A98;
s32 D_80056BE0;

void Stars_Init(s32 arg0) {
    D_80056A98 = arg0;
    D_80056BE0 = 0;
    Stars_Generate();
    Stars_InitDust();
    Stars_ComputeBudget();
}
