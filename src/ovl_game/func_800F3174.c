#include "common.h"
/** Hud_AdjustIconOffset @ 0x800F3174 (GAME.OVL) [confirmed]
 * With 80058DCA==2 moves x by -10 (ship with byte +0x2D==1) or -8 and y by -5; otherwise, if 80059046==0 and
 * layout of type 4 (8011E5E4+0x17) x+0x12 and y-3; callers Hud_Draw and Radar_Draw.
 */

extern s16 D_80058DCA;
extern s16 D_80059046;
extern void *D_8011E5E4;

void Hud_AdjustIconOffset(u8 *arg0, s32 *arg1, s32 *arg2) {
    s32 value;

    if (D_80058DCA == 2) {
        if (arg0[0x2D] == 1) {
            *arg1 -= 0xA;
            *arg2 -= 5;
        } else {
            *arg1 -= 8;
            *arg2 -= 5;
        }
        return;
    }
    if (D_80059046 == 0) {
        if (((s8 *)D_8011E5E4)[0x17] != 4) {
            return;
        }
        *arg1 += 0x12;
    }
    *arg2 -= 3;
}
