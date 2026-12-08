#include "common.h"
/** Fx_DrawAll @ 0x800D6728 (GAME.OVL) [confirmed]
 * Called by Game_Main (8006cfec) once per viewport: decrements the timers g8011e104/g8011e0e0 and sets them to
 * 10 if DAT_8005c478>0x200 (vsync elapsed) or DAT_80059068>0x50 (primitive buffer fill); then 5 draws
 * (Trail_DrawAll, Flash_DrawAll, WeaponCharge_DrawAll, ShieldBubble_DrawAll, MuzzleFlash_DrawAll) and 7 updates
 * (Shockwaves, SortGroups, Explosions, Debris, ImpactFlashes, Flares, HitBursts) = 12 subsystems; Vortex is not
 * here. At the end an infinite loop if DAT_80056aa4!=0 && DAT_80058dca==2 && DAT_800569bc>600 (purpose unclear).
 */

void Flash_DrawAll(void);
void Fx_UpdateDebris(void);
void Fx_UpdateExplosions(void);
void Fx_UpdateFlares(void);
void Fx_UpdateHitBursts(void);
void Fx_UpdateImpactFlashes(void);
void Fx_UpdateShockwaves(void);
void Fx_UpdateSortGroups(void);
void MuzzleFlash_DrawAll(void);
void ShieldBubble_UpdateDrawAll(void);
void Trail_DrawAll(void);
void WeaponCharge_DrawAll(void);
extern s32 g_FrameCounter;
extern s32 D_80056AA4;
extern s16 D_80058DCA;
extern s32 D_80059068;
extern s32 D_8005C478;
extern s32 D_8011E0E0;
extern s32 D_8011E104;

void Fx_DrawAll(void) {
    s32 limit = 0x200;

    if (D_8011E104 != 0) {
        D_8011E104 -= 1;
    }
    if (D_8011E0E0 != 0) {
        D_8011E0E0 -= 1;
    }
    if (limit < D_8005C478) {
        D_8011E104 = 0xA;
    }
    if (D_80059068 >= 0x51) {
        D_8011E0E0 = 0xA;
    }
    Trail_DrawAll();
    Flash_DrawAll();
    WeaponCharge_DrawAll();
    ShieldBubble_UpdateDrawAll();
    MuzzleFlash_DrawAll();
    Fx_UpdateShockwaves();
    Fx_UpdateSortGroups();
    Fx_UpdateExplosions();
    Fx_UpdateDebris();
    Fx_UpdateImpactFlashes();
    Fx_UpdateFlares();
    Fx_UpdateHitBursts();
    if ((D_80056AA4 != 0) && (D_80058DCA == 2) && (g_FrameCounter >= 0x259)) {
loop_11:
        goto loop_11;
    }
}
