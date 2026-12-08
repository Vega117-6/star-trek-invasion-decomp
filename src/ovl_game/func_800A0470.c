#include "common.h"
/** Script_Cmd_MissionComplete @ 0x800A0470 (GAME.OVL) [confirmed]
 * Native command 0 (table 0x801162ac, 1 arg): calls Mission_Complete(arg?3:2).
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

M2C_UNK Mission_Complete(M2C_UNK);                  /* extern */

s32 Script_Cmd_MissionComplete(s32 arg0, s32 *arg1) {
    M2C_UNK var_a0;

    var_a0 = 3;
    if (*arg1 == 0) {
        var_a0 = 2;
    }
    Mission_Complete(var_a0);
    return 1;
}
