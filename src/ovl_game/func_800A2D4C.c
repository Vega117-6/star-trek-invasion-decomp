/** Script_Cmd_SpawnDerelict @ 0x800A2D4C (GAME.OVL) [confirmed]
 * Cmd 55, 1 arg: Mission_SpawnDerelict(a0). All 5 uses (5 DSMs) are on PICKUP objects (e.g. 'PICKUP Laser 3'),
 * often in the Destroyed trigger: leaves a spinning wreck/bonus.
 */
#include "common.h"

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

M2C_UNK Mission_SpawnDerelict(s32);                 /* extern */

s32 Script_Cmd_SpawnDerelict(s32 arg0, s32 *arg1) {
    Mission_SpawnDerelict(*arg1);
    return 1;
}
