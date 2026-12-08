#include "common.h"
/** Script_Cmd_SetPaused @ 0x800A1BB0 (GAME.OVL) [confirmed]
 * Native command 22 (1 arg): Game_SetPaused or Game_ClearPaused.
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

M2C_UNK Game_ClearPaused();                         /* extern */
M2C_UNK Game_SetPaused();                           /* extern */

s32 Script_Cmd_SetPaused(s32 arg0, s32 *arg1) {
    if (*arg1 != 0) {
        Game_SetPaused();
    } else {
        Game_ClearPaused();
    }
    return 1;
}
