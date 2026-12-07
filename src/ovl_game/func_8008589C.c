/** Cutscene_RequestSkip @ 0x8008589C (GAME.OVL) [confirmed]
 * Read: 0x8011B428=1, saves param in 0x8011B42C and starts with Color_InitFade a fade to white in 15 frames
 * (0x80058D78, 0x80058D90=1); called by Player_CheckCinematicSkip.
 */
#include "common.h"

extern s32 D_80058D78[];
extern s32 D_80058D7C;
extern s32 D_80058D80;
extern s16 D_80058D90;
extern s16 D_80058D92;
extern s8 D_8011B428;
extern s8 D_8011B429;
extern s32 D_8011B42C;

s32 Color_InitFade(s32 *, s32, s32, s32, s32);

void Cutscene_RequestSkip(s32 arg0) {
    D_8011B428 = 1;
    D_8011B42C = arg0;
    Color_InitFade(D_80058D78, (D_80058D78[0] >> 8) + ((D_80058D7C >> 8) << 8) + ((D_80058D80 >> 8) << 16), 0xFFFFFF, 0xF, 1);
    D_80058D90 = 1;
    D_80058D92 = 0;
    D_8011B429 = 0;
}
