#include "common.h"
/** Game_SetPaused @ 0x80026A78 (SLUS_009.24) [confirmed]
 * sets 0x80058DDA=1 (pause, read by Gfx_EndFrame and Fx_DrawSuns) and clears DAT_8005C390 and DAT_8005C408,
 * which are the isbg bytes of the two DRAWENVs (0x8005C378+0x18 and 0x8005C3F0+0x18): the background is no
 * longer cleared; called from Game_PauseMenu and Script_Cmd_SetPaused.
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

void Game_SetPaused(void) {
    D_8005C390 = 0;
    D_8005C408 = 0;
    D_80058DDA = 1;
}
