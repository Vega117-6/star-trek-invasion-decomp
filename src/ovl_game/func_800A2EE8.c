/** Script_Cmd_AnimateWormhole @ 0x800A2EE8 (GAME.OVL) [confirmed]
 * Cmd 58, 4 args: 0x8011e8ea=a0 (visible), ramp from a1<<8 to a2<<8 (0x8011e8d0/d4) over a3*30 frames (min 1,
 * 0x8011e8d8), step 0x8011e8e0, flag 0x8011e8e2=1; globals of Fx_CreateWormhole. 15 uses in 7 DSMs.
 */
#include "common.h"

extern s32 D_8011E8D0;
extern s32 D_8011E8D4;
extern s32 D_8011E8D8;
extern s16 D_8011E8E0;
extern s16 D_8011E8E2;
extern s16 D_8011E8EA;

s32 Script_Cmd_AnimateWormhole(s32 arg0, s32 *arg1) {
    s32 a2;
    s32 v0;
    s32 a0;
    s32 v1;

    a2 = *arg1;
    arg1++;
    v0 = *arg1;
    arg1++;
    a0 = *arg1;
    v1 = arg1[1];
    D_8011E8EA = (s16)a2;
    D_8011E8D0 = v0 << 8;
    D_8011E8D4 = a0 << 8;
    D_8011E8D8 = ((v1 << 4) - v1) << 1;
    if (D_8011E8D8 == 0) {
        D_8011E8D8 = 1;
    }
    D_8011E8E2 = 1;
    D_8011E8E0 = (s16)((D_8011E8D4 - D_8011E8D0) / D_8011E8D8);
    return 1;
}
