#include "common.h"
/** Versus_Init @ 0x800C8B00 (GAME.OVL) [confirmed]
 * Read: 0x8011DAF6=1 (versus flag read by Mission_ActivateObject, Versus_AddKill etc.), round 1, timer
 * 0x8011DAEC = time option (0x8005BD3C)*30, zeroes the statistics of the two players (step 0x1C0); called by
 * Game_Main.
 */

extern void *Obj_Create(s32, s32, s32, s32, s32);
extern s32 D_8005BD3C;
extern s16 D_8005BD64;
extern u8 D_8005BE72[];
extern u8 D_8011DAF6[];
extern s32 D_8011DAC0;
extern s32 D_8011DAC4;
extern s32 D_8011DAC8;
extern s32 D_8011DADC;
extern s32 D_8011DAE0;
extern s16 D_8011DAE4;
extern s16 D_8011DAEC;
extern s16 D_8011DAEE;
extern s16 D_8011DAF0;
extern s16 D_8011DAF2;
extern s16 D_8011DAFA;
extern s32 D_8011DAFC;
extern s16 D_8011DB10;
extern s16 D_8011DB12;
extern s16 D_8011DB14;
extern void Versus_DrawRoundState(void);

void Versus_Init(void) {
    s32 timeLimit = 0x493E0;
    s32 count;
    u8 *base;
    s16 *t1;
    s16 *t0;
    s32 mult;
    s32 *a3;
    s32 offset;
    s16 v;

    count = 0;
    base = D_8011DAF6;
    t1 = (s16 *)(base + 0x16);
    t0 = (s16 *)(base + 0x12);
    mult = D_8005BD3C;
    a3 = (s32 *)(base + 0xA);
    offset = 0;
    *(s16 *)base = 1;
    D_8011DADC = 0x7530;
    D_8011DAFA = 0;
    D_8011DAE4 = 1;
    D_8011DAC0 = 0;
    D_8011DAC4 = 0;
    D_8011DAC8 = 0;
    D_8011DAE0 = timeLimit;
    D_8011DAF0 = 0;
    D_8011DAF2 = 0x3C;
    D_8011DAFC = 0;
    D_8011DAEE = 0;
    D_8011DAEC = mult * 0x1E;
    do {
        *(s16 *)(D_8005BE72 + offset) = 0;
        *a3 = 0;
        *t0 = 0;
        *t1 = 0;
        t1++;
        t0++;
        a3++;
        count++;
        offset += 0x1C0;
    } while (count < 2);
    D_8011DB10 = 0;
    if (D_8005BD64 == 0) {
        D_8011DB12 = 0x199;
        v = 0x11;
    } else {
        D_8011DB12 = 0xE5;
        v = 0x37;
    }
    D_8011DB14 = v;
    *(void **)((u8 *)Obj_Create(0, 0, 0, 0, 1) + 0x40) = (void *)Versus_DrawRoundState;
}
