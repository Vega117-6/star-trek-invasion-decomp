/** Script_Cmd_AnimateRiftWormhole @ 0x800A3894 (GAME.OVL) [confirmed]
 * Cmd 75, 5 args: as cmd 58 on the rift's wormhole (a0 -> 0x8011e8ec: 0 hides the rift in Fx_DrawRift), and
 * 0x8011e8ee = time + a3*30 (0 = none): deadline Mission_Fail(4) of the rift, not a start delay. a4*30 duration.
 * 3 uses in 2 DSMs.
 */
#include "common.h"

/* Script command: animates the slit wormhole (arguments: start frame, positions, duration). */
extern s32 g_FrameCounter;
extern s32 D_8011E8D0[];
extern s32 D_8011E8D4[];
extern s32 D_8011E8D8[];
extern s16 D_8011E8E0[];
extern s16 D_8011E8E2[];
extern s16 D_8011E8EC[];
extern s16 D_8011E8EE[];

s32 Script_Cmd_AnimateRiftWormhole(void *ctx, s32 *args) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;

    a = *args;
    args++;
    b = *args;
    args++;
    c = *args;
    args++;
    d = *args;
    e = args[1];

    D_8011E8E2[0] = 1;
    D_8011E8EC[0] = (s16)a;
    D_8011E8D0[0] = b << 8;
    D_8011E8D4[0] = c << 8;
    if (d != 0) {
        D_8011E8EE[0] = (s16)(d * 30 + g_FrameCounter);
    } else {
        D_8011E8EE[0] = 0;
    }
    D_8011E8D8[0] = e * 30;
    if (D_8011E8D8[0] == 0) {
        D_8011E8D8[0] = 1;
    }
    D_8011E8E0[0] = (s16)((D_8011E8D4[0] - D_8011E8D0[0]) / D_8011E8D8[0]);
    return 1;
}
