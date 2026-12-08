#include "common.h"
/** Script_Cmd_InitBorgLevel @ 0x800A32D4 (GAME.OVL) [confirmed]
 * Cmd 62, 0 args: calls Borg_InitLevel (0x800d3690). 1 use (MISS13 CreatedObjects), together with cmd 83.
 */

/* identical to CdMix (matched), with its names changed by decomp.wtf */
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

M2C_UNK Borg_InitLevel();                                   /* extern */

s32 Script_Cmd_InitBorgLevel(void) {
    Borg_InitLevel();
    return 1;
}
