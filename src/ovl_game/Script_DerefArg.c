#include "common.h"
/** Script_DerefArg @ 0x80096368 (GAME.OVL) [confirmed]
 * Returns *param_1: reads the value behind an argument passed by reference. Used only by
 * Script_CmdSetNodeTriggerEnabled (cmd 4) and Script_Cmd_KillTriggerThread (cmd 111) on *param_2 (arg0 = node
 * index, then *8 + 8011c29c). Not 'the first argument' in general.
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

s32 Script_DerefArg(s32 *arg0) {
    return *arg0;
}
