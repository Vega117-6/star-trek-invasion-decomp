/** Fx_SpawnDebris @ 0x8010B8D4 (GAME.OVL) [confirmed]
 * Param (pos*, vel*, haveModel, trailFlag, altIdx, mode, scaleShift, sortObj). Fills a slot from
 * Fx_AllocDebrisSlot: pos +4..+0xC and reference +0x28 = pos, vel +0x10..+0x18, model +0x1C = (haveModel ?
 * 8011A1A0[xorshift(0x8005695C)%6] : 0) (table of 6 u16: Trk_LoadByIndex(0x88..0x8D,1) in
 * Mission_LoadExtraModels 0x8006FD28, zeroed by Game_ResetGlobals 0x8006EABC), trail color +0x24 = 0x8011A06C if
 * 0x8011A060 != 0, otherwise 0 if trailFlag == 0, otherwise 0x8011A064[altIdx], mode +2, scale +0xFE, group
 * +0xF8 = Fx_AcquireSortGroup(sortObj), no attached object, life 0x1A. Callers: Fx_SpawnSpark,
 * Fx_SpawnDebrisPiece, Fx_EmitSeamSparks (0x80086224), Fx_EmitWreckEdgeSparks (0x80087870).
 */
#include "common.h"

extern s32 D_8011A060;
extern s32 D_8011A064[];
extern s32 D_8011A06C;
extern u16 D_8011A1A0[];
extern s32 D_8005695C;
u8 *Fx_AllocDebrisSlot(void);
s32 Fx_AcquireSortGroup(s32);

typedef struct { s32 a, b, c, d; } V4;
u8 *Fx_SpawnDebris(s32 *pos, s32 *vel, s16 a2, s16 a3, s16 a4, u16 a5, u16 a6, s32 a7) {
    u8 *d;
    s32 r;

    d = Fx_AllocDebrisSlot();
    *(V4 *)(d + 0x28) = *(V4 *)pos;
    if (D_8011A060 != 0) {
        *(s32 *)(d + 0x24) = D_8011A06C;
    } else if (a3 != 0) {
        *(s32 *)(d + 0x24) = D_8011A064[a4];
    } else {
        *(s32 *)(d + 0x24) = 0;
    }
    if (a2 != 0) {
        r = (-D_8005695C >> 3) ^ (D_8005695C << 5);
        D_8005695C = r;
        *(u16 *)(d + 0x1C) = D_8011A1A0[(r & 0x7FFFFFFF) % 6];
    } else {
        *(u16 *)(d + 0x1C) = 0;
    }
    *(s16 *)(d + 0xFC) = 0;
    *(s32 *)(d + 0x104) = 0;
    *(s32 *)(d + 0x108) = 0;
    *(s32 *)(d + 0x10C) = 0;
    *(s32 *)(d + 0x100) = 0;
    *(u16 *)(d + 2) = a5;
    *(u16 *)(d + 0xFE) = a6;
    *(s32 *)(d + 0xF8) = Fx_AcquireSortGroup(a7);
    *(s16 *)(d + 0) = 0x1A;
    *(s32 *)(d + 4) = pos[0];
    *(s32 *)(d + 8) = pos[1];
    *(s32 *)(d + 0xC) = pos[2];
    *(s32 *)(d + 0x10) = vel[0];
    *(s32 *)(d + 0x14) = vel[1];
    *(s32 *)(d + 0x18) = vel[2];
    return d;
}
