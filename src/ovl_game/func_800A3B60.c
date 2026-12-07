/** Script_Cmd_EnterBorgLevelMode @ 0x800A3B60 (GAME.OVL) [confirmed]
 * Cmd 83, 0 args: 0x80058de4=1 = Borg level mode: read by Borg_UpdateLevel, Borg_DrawInterior,
 * Player_UpdateFlight, Ship_ApplyDamage; cleared by Borg_Shutdown, =2 in Borg_UpdateCoreDeathSequence. 2 uses,
 * MISS13 only.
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

extern M2C_UNK D_80058DE2;

s32 Script_Cmd_EnterBorgLevelMode(void) {
    M2C_FIELD(&D_80058DE2, s16 *, 2) = 1;
    return 1;
}
