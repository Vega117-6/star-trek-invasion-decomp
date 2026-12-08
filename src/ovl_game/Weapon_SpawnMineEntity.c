#include "common.h"
/** Weapon_SpawnMineEntity @ 0x800AF644 (GAME.OVL) [confirmed]
 * Obj_Create(model param_4, pos, 2); if param_7 sets +0x100|=0x80000 (loaded variant),
 * Weapon_InitProjectileEntity, WeaponType_OnProjectileSpawn; all callers are mines
 * (DeployGravitic/TrilithiumMine, DropMineBehind, FireChargedGravitic/TrilithiumMines).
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

void *Obj_Create(M2C_UNK, s32, s32, s32, s32);      /* extern */
M2C_UNK WeaponType_OnProjectileSpawn(s32);          /* extern */
M2C_UNK Weapon_InitMineEntity(void *, s32, M2C_UNK, s32, s32); /* extern */

void *Weapon_SpawnMineEntity(s32 arg0, void *arg1, M2C_UNK arg2, M2C_UNK arg3, s32 arg4, s32 arg5, s32 arg6) {
    void *temp_v0;

    temp_v0 = Obj_Create(arg3, M2C_FIELD(arg1, s32 *, 0), M2C_FIELD(arg1, s32 *, 4), M2C_FIELD(arg1, s32 *, 8), 2);
    if (temp_v0 != NULL) {
        if (arg6 != 0) {
            M2C_FIELD(temp_v0, s32 *, 0x100) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x100) | 0x80000);
        }
        Weapon_InitMineEntity(temp_v0, arg0, arg2, arg4, arg5);
        WeaponType_OnProjectileSpawn(arg4);
    }
    return temp_v0;
}
