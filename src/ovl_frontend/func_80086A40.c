/** MissionSelect_CheckReset @ 0x80086A40 (FRONTEND.OVL) [confirmed]
 * Read: if (pad & 9)==9 (Select+Start) for 60 frames: 0x8005BD5C=0, Game_ResetSession, Settings_LoadFromGlobals;
 * called from Screen_MissionSelect_Handler.
 */
#include "common.h"

extern s32 D_80056BC0;
extern u16 D_80059074[];
extern s16 D_8005BD5A[];
extern s32 D_800AAA18;
extern s32 D_800AAA2C;
extern s32 D_800AAA34;

extern void Game_ResetSession(void);
extern void Settings_LoadFromGlobals(void *);

void MissionSelect_CheckReset(void) {
    u16 count;

    if ((D_80056BC0 & 9) == 9) {
        count = D_80059074[0] + 1;
        D_80059074[0] = count;
        if ((s16)count >= 0x3C) {
            D_8005BD5A[1] = 0;
            Game_ResetSession();
            Settings_LoadFromGlobals(&D_800AAA18);
            D_800AAA34 = 0;
            D_800AAA2C = 1;
        }
    } else {
        D_80059074[0] = 0;
    }
}
