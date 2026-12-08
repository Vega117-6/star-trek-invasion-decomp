#include "common.h"
/** Mission_NopPreSpawnHook @ 0x800A0468 (GAME.OVL) [confirmed]
 * Empty body (jr ra). 5 callers with (object, class 0/3/9/10): Script_WarpInObject 800a0a5c,
 * Script_Cmd_SpawnBackdropObject 800a1020, Script_Cmd_SpawnGroupAtGroup 800a1a84, Script_Cmd_SpawnWreck
 * 800a2cfc, Mission_SpawnDerelict 800a2d80.
 */

/* identical to func_80023524 (matched), with its names changed by decomp.wtf */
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

void Mission_NopPreSpawnHook(void) {

}
