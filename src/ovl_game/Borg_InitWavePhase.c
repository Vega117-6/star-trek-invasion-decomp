#include "common.h"
/** Borg_InitWavePhase @ 0x80107434 (GAME.OVL) [confirmed]
 * Sets 801206B2=-0x46, state 801206B4=0, timer 60, color 801206C0=0, pod radius 0xA000 and zeroes
 * pod+0x58/+0x5C; called from Borg_SpawnRingPods and driver 80107BBC (jal 80107CDC).
 */

extern s32 D_8011FDB8;
extern s32 D_80120650;
extern s32 D_80120654;
extern s32 D_80120658;
extern s16 D_801206B2;
extern s16 D_801206B4;
extern s16 D_801206B6;
extern s32 D_801206C0;
extern s16 D_801206CA[];

void Borg_InitWavePhase(void) {
    s16 *base;
    s32 *ptr;
    s32 i;
    s32 off;
    s32 flag;

    i = 0;
    flag = 0xA000;
    base = D_801206CA;
    ptr = (s32 *)((u8 *)base - 0x92A);
    off = 0;
    base[0] = 0;
    D_801206B2 = -0x46;
    D_801206B4 = 0;
    D_801206B6 = 0x3C;
    D_801206C0 = 0;
    D_8011FDB8 = 0;
    do {
        if (*ptr != 0) {
            *(s32 *)((u8 *)&D_80120650 + off) = 0;
            *(s32 *)((u8 *)&D_80120654 + off) = 0;
            *(s32 *)((u8 *)&D_80120658 + off) = flag;
            *(s32 *)(*ptr + 0x58) = 0;
            *(s32 *)(*ptr + 0x5C) = 0;
        }
        ptr++;
        i++;
        off += 0x10;
    } while (i < 6);
}
