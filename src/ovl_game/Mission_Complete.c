#include "common.h"
/** Mission_Complete @ 0x800A04A4 (GAME.OVL) [confirmed]
 * Arg = outcome code (2/3, written to 8005bd10 by the results screen). Stops firing, closes the countdown
 * 80058cb8, Xa_Play(3), Voice_Queue(0x67a), 80066626=1, creates the results screen object (callback 8009899c);
 * in demo or mission 0x100 sets 8005bd10=9. Increments 8005bd14 if mission 0xd9..0xf6 is not already done.
 */

typedef struct Screen {
    u8 pad0[0x40 - 0];
    void *update;
    u8 pad1[0x54 - 0x44];
    s32 secs;
    s16 f58;
    s16 f5A;
    s16 f5C;
    s16 f5E;
    s16 id;
    s16 f62;
    u8 fade[0x84 - 0x64];
    s16 f84;
    s16 f86;
    u8 pad2[0x94 - 0x88];
    s32 f94;
    u8 pad3[0xB8 - 0x98];
    s32 fB8;
} Screen;

typedef struct Handler { u8 pad[0x4C]; void (*fn)(struct Handler *self); } Handler;

extern s16 D_80058E14;
extern s16 D_80058DCA;
extern s16 D_8011E164;
extern s16 D_80058DDA;
extern Handler *D_80058CB8;
extern s16 D_80058DCE[];
extern void *D_80115ED4;
extern void *D_80115ED8;
extern u16 D_8005BD1C;
extern s16 D_80066626;
extern s16 D_80058DD0;
extern s32 D_8005BCF8;
extern s32 D_8005BD10;
extern s16 D_8011D8FA;
extern u32 D_8005BD6C;
extern s32 D_8005BD14;
extern s32 D_800569C0;
extern s32 D_8011E1A0[];
extern s32 D_8011E1A4;

extern void Game_ClearPaused(void);
extern void Weapon_StopFiring(s16 i);
extern void Tractor_ReleaseHeldObjectOfShip(void *ship);
extern void Game_StopMediaStreams(void);
extern void Xa_Play(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void Voice_Stop(s32 a, s32 b);
extern void Voice_Queue(s32 id);
extern Screen *Obj_Create(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void Mission_UpdateResultsScreen(void);
extern void Color_InitFade(void *fade, s32 a, s32 b, s32 c, s32 d);
extern void Snd_Stop(s32 id);

void Mission_Complete(s32 arg) {
    s16 i;
    s32 one;
    s16 flag;
    Screen *scr;
    s32 mode;

    if (D_80058E14 != 0 && D_80058DCA == 1) {
        if (D_8011E164 == 0) return;
    }
    if (D_80058DDA != 0) Game_ClearPaused();
    if (D_80058CB8 != 0) D_80058CB8->fn(D_80058CB8);
    for (i = 0; i < D_80058DCA; i++) {
        Weapon_StopFiring(i);
    }
    if (D_80058DCE[0] != 0) return;
    if (D_80058E14 != 0 && D_80058DCA != 2) return;
    flag = 1;
    D_80058DCE[0] = flag;
    Tractor_ReleaseHeldObjectOfShip(D_80115ED4);
    if (D_80058DCA == 2) Tractor_ReleaseHeldObjectOfShip(D_80115ED8);
    Game_StopMediaStreams();
    one = 1;
    Xa_Play(3, D_8005BD1C, 1, 0, one);
    Voice_Stop(1, 1);
    Voice_Queue(0x67A);
    D_80066626 = flag;
    if (D_80058DD0 != 0 || D_8005BCF8 == 0x100) {
        D_8005BD10 = 9;
        return;
    }
    D_8011D8FA = flag;
    mode = D_8005BCF8 - 0xD9;
    if ((u32)mode < 0x1E && (D_8005BD6C & (one << mode)) == 0) {
        D_8005BD14++;
    }
    scr = Obj_Create(0, 0, 0, 0, 1);
    scr->update = Mission_UpdateResultsScreen;
    scr->fB8 = 0;
    scr->id = arg;
    scr->f94 = 0;
    scr->f86 = 0;
    scr->f84 = 0;
    scr->f5A = 0;
    scr->f58 = 0;
    scr->f5E = 0;
    scr->f5C = 0;
    scr->f62 = 0;
    scr->secs = D_800569C0 / 30;
    Color_InitFade(scr->fade, 0xFF80FF, 0x800000, 0xF, 0);
    if (D_8011E1A0[0] != 0) {
        Snd_Stop(D_8011E1A0[0]);
        D_8011E1A0[0] = 0;
    }
    if (D_8011E1A4 != 0) {
        Snd_Stop(D_8011E1A4);
        D_8011E1A4 = 0;
    }
}
