#include "common.h"
/** Script_Cmd_ShowOtherPlayerMarker @ 0x800A460C (GAME.OVL) [confirmed]
 * Cmd: 1 arg: writes 0x80059042 (default 1 from Game_ResetGlobals); Hud_DrawOtherPlayerMarker 0x800cadf8 line 25
 * draws the arrow toward the other ship only if !=0. 6 uses (DMISS4, DMISS5), values 1 x4 / 0 x2.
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

extern s16 D_80059042;

s32 Script_Cmd_ShowOtherPlayerMarker(s32 arg0, s32 *arg1) {
    D_80059042 = (s16) *arg1;
    return 1;
}
