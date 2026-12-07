/** Versus_EndRound @ 0x800C9D60 (GAME.OVL) [confirmed]
 * Read: assigns the round (win A 0x8011DB0C, B 0x8011DB0E or tie 0x8011DB10) based on the scores (param 0) or
 * tie (param 1), zeroes the statistics, state 3 and decides the match end by comparing the remaining rounds
 * (option 0x8005BD40) with the lead.
 */
#include "common.h"

typedef struct Slot {
    s16 a;
    s16 p1;
    s16 b;
    s16 p2;
    s16 c;
    u8 p3[0x46];
    s16 score;
    u8 p4[0x20];
    s16 d;
    u8 p5[0x1C0 - 0x74];
} Slot;

typedef struct ResObj {
    u8 pad0[0x40];
    void *update;
    u8 pad44[0x10];
    s32 ptr54;
    s16 f58;
    s16 f5A;
    s16 f5C;
    s16 f5E;
    s16 f60;
    s16 f62;
    u8 fade[0x20];
    s16 f84;
    s16 f86;
    s16 f88;
    s16 f8A;
    u8 pad8C[0xC];
    s16 f98;
    u8 f9A;
    u8 f9B;
    u8 pad9C[0x1C];
    s32 fB8;
} ResObj;

extern void Msg_Reset(void);
extern void Weapon_StopFiring(s32);
extern ResObj *Obj_Create(s32, s32, s32, s32, s32);
extern void Color_InitFade(void *, s32, s32, s32, s32);
extern void Mission_UpdateResultsScreen();
extern s32 D_80058CA0;
extern s16 D_80058DCA;
extern s16 D_80058DCE;
extern s32 D_8005BD40;
extern Slot D_8005BE00[2];
extern s16 D_8011DAF0;
extern s16 D_8011DAFA;
extern u16 D_8011DB0C[2];
extern u16 D_8011DB10;

void Versus_EndRound(s32 arg0) {
    s16 i;
    s32 left;
    s32 diff;
    s32 t;
    u16 w0, w1, w2;
    u16 *p;
    ResObj *o;

    Msg_Reset();
    if (arg0 == 0) {
        if (D_8005BE00[0].score > D_8005BE00[1].score) {
            p = &D_8011DB0C[0];
        } else if (D_8005BE00[1].score > D_8005BE00[0].score) {
            p = &D_8011DB0C[1];
        } else {
            goto other;
        }
    } else {
other:
        p = &D_8011DB10;
    }
    *p += 1;
    do { i = 0; } while (0);
    for (; i < 2; i++) {
        D_8005BE00[i].a = 0;
        D_8005BE00[i].b = 0;
        D_8005BE00[i].c = 0;
        D_8005BE00[i].d = 1;
    }
    for (i = 0; i < D_80058DCA; i++) {
        Weapon_StopFiring(i);
    }
    o = Obj_Create(0, 0, 0, 0, 1);
    *(void **)((u8 *)o + 0x40) = Mission_UpdateResultsScreen;
    *(s32 *)((u8 *)o + 0xB8) = 0;
    *(s16 *)((u8 *)o + 0x5A) = 0;
    *(s16 *)((u8 *)o + 0x58) = 0;
    *(s16 *)((u8 *)o + 0x8A) = 1;
    *(s16 *)((u8 *)o + 0x88) = 1;
    *(s16 *)((u8 *)o + 0x60) = 0xB;
    o->ptr54 = D_80058CA0;
    o->f5C = 0;
    o->f5E = 0;
    o->f98 = 0;
    o->f9B = 0;
    o->f9A = 0;
    o->f62 = 0;
    o->f86 = 0;
    o->f84 = 0;
    Color_InitFade(o->fade, 0xFF80FF, 0x800000, 0xF, 0);
    t = D_8005BD40;
    w0 = D_8011DB0C[0];
    w1 = D_8011DB0C[1];
    w2 = D_8011DB10;
    t -= w2 + (w1 + w0);
    D_8011DAF0 = 3;
    diff = __builtin_abs((s16)w0 - (s16)w1);
    if ((s16)t < diff || (s16)t == 0) {
        D_8011DAFA = 1;
        D_80058DCE = 1;
    }
}
