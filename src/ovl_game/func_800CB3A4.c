/** Snd_InitGameAudio @ 0x800CB3A4 (GAME.OVL) [confirmed]
 * Read in part: zeroes the loop handles (0x80058D60 etc.) and variables 0x80115F88..90, then
 * Snd_ResetWarbleLoop, Borg_ClearBeamSound and Snd_ClearDelayedQueue; called by Game_Main.
 */
#include "common.h"

extern void Snd_ResetWarbleLoop(void);
extern void Borg_ClearBeamSound(s32 a, void *b, s32 c);
extern void Snd_ClearDelayedQueue(void);
extern u8 D_80058CF0[];
extern u8 D_80058D60[];
extern s32 D_80058CE4;
extern s32 D_80058D94;
extern s32 D_80058D98;
extern s32 D_80058D9C;
extern s32 D_80058DA0;
extern s32 D_80115F88;
extern s32 D_80115F8C;
extern s32 D_80115F90;
extern s32 D_80117034;
extern s32 D_8011E1A0;
extern s32 D_8011E1A4;

void Snd_InitGameAudio(void) {
    s32 base;
    u8 *slot;
    s32 group;
    s32 off;
    s32 i;
    u8 *p;

    D_80115F88 = 0;
    D_80115F8C = 0;
    D_80115F90 = 0;
    Snd_ResetWarbleLoop();
    group = 0;
    slot = D_80058D60;
    base = 0;
    do {
        i = 4;
        off = base + 0x30;
        do {
            *(s32 *)(D_80058CF0 + off) = 0;
            off -= 0xC;
            i -= 1;
        } while (i >= 0);
        i = 2;
        p = slot + 8;
        do {
            *(s32 *)p = 0;
            p -= 4;
            i -= 1;
        } while (i >= 0);
        slot += 0xC;
        group += 1;
        base += 0x3C;
    } while (group < 2);
    D_8011E1A0 = 0;
    D_8011E1A4 = 0;
    D_80058D94 = 0;
    D_80058D98 = 0;
    D_80058D9C = 0;
    D_80058DA0 = 0;
    D_80058CE4 = 0;
    D_80117034 = 0;
    Borg_ClearBeamSound(base, slot, group);
    Snd_ClearDelayedQueue();
}
