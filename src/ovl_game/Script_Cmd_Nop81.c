#include "common.h"
/** Script_Cmd_Nop81 @ 0x800A3AC4 (GAME.OVL) [confirmed]
 * Cmd 81, 1 arg: empty body, returns 1. 0 uses in the DSMs.
 */

/* identical to func_800409B4 (matched), with its names changed by decomp.wtf */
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

s32 Script_Cmd_Nop81(void) {
    return 1;
}
