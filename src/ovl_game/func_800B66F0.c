/** Game_StopMovie @ 0x800B66F0 (GAME.OVL) [confirmed]
 * One-line wrapper of Movie_Stop 80041f84; callers Game_StopMediaStreams and Mission_FailFriendlyFire.
 */
#include "common.h"

/* identical to CdFlush (matched), with its names changed by decomp.wtf */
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

M2C_UNK Movie_Stop();                                 /* extern */

void Game_StopMovie(void) {
    Movie_Stop();
}
