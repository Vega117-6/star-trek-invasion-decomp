#include "common.h"
/** Hud_GetWeaponListColor @ 0x800F2078 (GAME.OVL) [confirmed]
 * Same triplets as Hud_GetWeaponIconColor without the state==2 case and without pulsing: (0x96,0x5F,0xB4) /
 * (0x50,0x50,0xA6) / (0x2E,0x8A,0x87); only caller Hud_DrawWeaponSelectList.
 */

void Hud_GetWeaponListColor(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3, s32 arg4) {
    if (arg3 == 0) {
        if (arg4 != 0) {
            *arg0 = 0x50;
            *arg1 = 0x50;
            *arg2 = 0xA6;
        } else {
            *arg0 = 0x96;
            *arg1 = 0x5F;
            *arg2 = 0xB4;
        }
    } else {
        *arg0 = 0x2E;
        *arg1 = 0x8A;
        *arg2 = 0x87;
    }
}
