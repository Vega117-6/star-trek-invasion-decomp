#include "common.h"
/** Script_Cmd_ClearCurrentGate @ 0x800A4398 (GAME.OVL) [confirmed]
 * Cmd: 0 args: Gate_SetCurrent(0) clears the current gate (the old gate's fields are wiped by Gate_SetCurrent);
 * returns 1. 0 uses in the DSMs.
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

M2C_UNK Gate_SetCurrent(M2C_UNK);                   /* extern */

s32 Script_Cmd_ClearCurrentGate(void) {
    Gate_SetCurrent(0);
    return 1;
}
