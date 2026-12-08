#include "common.h"
/** Cutscene_UpdateSkip @ 0x80085938 (GAME.OVL) [confirmed]
 * When the fade to white is done: Mission_PostShipEvent(record, 0x28), Cutscene_FastForwardTimers(1),
 * Cutscene_Abort (queue discarded), then fade from white. From Game_Main after Script_UpdateThreads.
 */

void Mission_PostShipEvent(s32, s32, s32, s32, s32);
void Cutscene_FastForwardTimers(s32);
void Cutscene_Abort(void);
void Color_InitFade(void *, s32, s32, s32, s32);
extern s16 D_80058D8A;
extern u8 D_80058D78[];
extern s16 D_80058D90;
extern s16 D_80058D92;
extern u8 D_8011B428;
extern u8 D_8011B429;
extern s32 D_8011B42C;

void Cutscene_UpdateSkip(void) {
    u8 remaining;

    if (D_80058D8A == 1) {
        if (D_8011B428 != 0) {
            D_8011B428 = 0;
            D_8011B429 = 8;
            Mission_PostShipEvent(D_8011B42C, 0x28, 0, 0, 0);
            Cutscene_FastForwardTimers(1);
            Cutscene_Abort();
        } else {
            D_8011B42C = 0;
        }
    }
    if (D_8011B429 != 0) {
        remaining = D_8011B429 - 1;
        D_8011B429 = remaining;
        Color_InitFade(D_80058D78, 0xFFFFFF, 0, 0xF, 1);
        D_80058D90 = 1;
        D_80058D92 = 0;
    }
}
