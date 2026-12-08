#include "common.h"
/** Player_DestroyTurretShip @ 0x800DF490 (GAME.OVL) [confirmed]
 * Destructor +0x4C installed by Mission_SpawnPlayerTurret: zeroes the model index obj+0x160 and calls
 * Obj_Destroy.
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

M2C_UNK Obj_Destroy();                              /* extern */

void Player_DestroyTurretShip(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x160) = 0;
    Obj_Destroy();
}
