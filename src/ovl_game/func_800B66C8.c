/** Game_StopMediaStreams @ 0x800B66C8 (GAME.OVL) [confirmed]
 * Calls Game_StopMovie (Movie_Stop) and Cd_CancelAll; callers Game_Main, Mission_Complete, Mission_Fail.
 */
#include "common.h"

/* identical to StopCARD (matched), with its names changed by decomp.wtf */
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

M2C_UNK Cd_CancelAll();                    /* extern */
M2C_UNK Game_StopMovie();                                /* extern */

void Game_StopMediaStreams(void) {
    Game_StopMovie();
    Cd_CancelAll();
}
