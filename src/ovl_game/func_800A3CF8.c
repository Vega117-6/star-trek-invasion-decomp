/** Script_Cmd_AnimateRift @ 0x800A3CF8 (GAME.OVL) [confirmed]
 * Cmd 92, 4 args: 0x8011e8ec=a0 (rift visible), scale 0x8011e8f0=a1<<8 with step (a2-a1)*256/(a3*30) in e8f4 and
 * counter e8f8; read by Fx_DrawRift (0x800f9930 l.71-76). 2 uses in MISS16 (1,0,255,80).
 */
#include "common.h"

extern s16 D_8011E8EC;
extern s32 D_8011E8F0;
extern s32 D_8011E8F4;
extern s32 D_8011E8F8;

s32 Script_Cmd_AnimateRift(void *ctx, s32 *args) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;

    a = *args;
    args++;
    b = *args;
    args++;
    c = args[0];
    d = args[1];
    D_8011E8F8 = d * 0x1E;
    D_8011E8EC = (s16) a;
    D_8011E8F0 = b << 8;
    D_8011E8F4 = ((c - b) << 8) / (d * 0x1E);
    return 1;
}
