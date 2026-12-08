#include "common.h"
/** Fx_InitAll @ 0x800D6690 (GAME.OVL) [confirmed]
 * Called by Game_Main (8006cfec) at startup: zeroes g8011e104 and g8011e0e0 (load-lightening timers, see
 * Fx_DrawAll), then calls 14 inits in order: Weapon_InitRaceTemplates, Trail_Init, Flash_Init,
 * WeaponCharge_Init, ShieldBubble_Init, MuzzleFlash_Init, Vortex_InitPool, Fx_InitExplosions, Fx_InitDebris,
 * Fx_InitShockwaves, Fx_InitSortGroups, Fx_InitImpactFlashes, Fx_InitFlares, Fx_InitHitBursts (verified in the
 * decompiled code).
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

M2C_UNK Flash_Init();                               /* extern */
M2C_UNK Fx_InitDebris();                            /* extern */
M2C_UNK Fx_InitExplosions();                        /* extern */
M2C_UNK Fx_InitFlares();                            /* extern */
M2C_UNK Fx_InitHitBursts();                         /* extern */
M2C_UNK Fx_InitImpactFlashes();                     /* extern */
M2C_UNK Fx_InitShockwaves();                        /* extern */
M2C_UNK Fx_InitSortGroups();                        /* extern */
M2C_UNK MuzzleFlash_Init();                         /* extern */
M2C_UNK ShieldBubble_Init();                        /* extern */
M2C_UNK Trail_Init();                               /* extern */
M2C_UNK Vortex_InitPool();                          /* extern */
M2C_UNK WeaponCharge_Init();                        /* extern */
M2C_UNK Weapon_InitFactionShotTemplates();          /* extern */
extern s32 D_8011E0E0;
extern s32 D_8011E104;

void Fx_InitAll(void) {
    D_8011E104 = 0;
    D_8011E0E0 = 0;
    Weapon_InitFactionShotTemplates();
    Trail_Init();
    Flash_Init();
    WeaponCharge_Init();
    ShieldBubble_Init();
    MuzzleFlash_Init();
    Vortex_InitPool();
    Fx_InitExplosions();
    Fx_InitDebris();
    Fx_InitShockwaves();
    Fx_InitSortGroups();
    Fx_InitImpactFlashes();
    Fx_InitFlares();
    Fx_InitHitBursts();
}
