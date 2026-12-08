#include "common.h"
/** Fx_FreeAll @ 0x800D6860 (GAME.OVL) [confirmed]
 * Called at shutdown by Game_Main: 13 frees in order Weapon_FreeRaceTemplates, Trail_Free, Flash_Free,
 * WeaponCharge_Free, ShieldBubble_Free, MuzzleFlash_Free, Fx_FreeExplosions, Fx_FreeDebris, Fx_FreeShockwaves,
 * Fx_FreeSortGroups, Fx_FreeImpactFlashes, Fx_ShutdownFlares, Fx_FreeHitBursts; no free for Vortex_InitPool.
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

M2C_UNK Flash_Free();                               /* extern */
M2C_UNK Fx_FreeDebris();                            /* extern */
M2C_UNK Fx_FreeExplosions();                        /* extern */
M2C_UNK Fx_FreeHitBursts();                         /* extern */
M2C_UNK Fx_FreeImpactFlashes();                     /* extern */
M2C_UNK Fx_FreeShockwaves();                        /* extern */
M2C_UNK Fx_FreeSortGroups();                        /* extern */
M2C_UNK Fx_ShutdownFlares();                        /* extern */
M2C_UNK MuzzleFlash_Free();                         /* extern */
M2C_UNK ShieldBubble_Free();                        /* extern */
M2C_UNK Trail_Free();                               /* extern */
M2C_UNK WeaponCharge_Free();                        /* extern */
M2C_UNK Weapon_FreeFactionShotTemplates();          /* extern */

void Fx_FreeAll(void) {
    Weapon_FreeFactionShotTemplates();
    Trail_Free();
    Flash_Free();
    WeaponCharge_Free();
    ShieldBubble_Free();
    MuzzleFlash_Free();
    Fx_FreeExplosions();
    Fx_FreeDebris();
    Fx_FreeShockwaves();
    Fx_FreeSortGroups();
    Fx_FreeImpactFlashes();
    Fx_ShutdownFlares();
    Fx_FreeHitBursts();
}
