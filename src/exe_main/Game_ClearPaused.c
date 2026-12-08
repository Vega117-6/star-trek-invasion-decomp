#include "common.h"
/** Game_ClearPaused @ 0x80026A9C (SLUS_009.24) [confirmed]
 * inverse of Game_SetPaused: 0x80058DDA=0 and isbg=1 on the two DRAWENVs (0x8005C390 and 0x8005C408, as in
 * Gfx_InitDoubleBuffer); called from Game_PauseMenu, Mission_Complete, Script_Cmd_MissionFail,
 * Script_Cmd_SetPaused.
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

extern s16 D_80058DDA;
extern s8 D_8005C390;
extern s8 D_8005C408;

void Game_ClearPaused(void) {
    D_8005C390 = 1;
    D_8005C408 = 1;
    D_80058DDA = 0;
}
