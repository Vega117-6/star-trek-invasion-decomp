/** Hud_GetWeaponIconColor @ 0x800F1F20 (GAME.OVL) [confirmed]
 * If state 80058DC4[weapon]==2 returns the pulsing green 0x20C020 (Hud_GetPulseColor), otherwise the triplet for
 * primary (0x96,0x5F,0xB4), secondary (0x50,0x50,0xA6) or for flag param_4!=0 (0x2E,0x8A,0x87); only caller
 * Hud_DrawWeapons.
 */
#include "common.h"

extern s16 *D_80058DC4;
extern s32 Hud_GetPulseColor(s32 color);

void Hud_GetWeaponIconColor(s32 *r, s32 *g, s32 *b, s32 flag, s32 selected, s32 index) {
    s32 color;

    if (D_80058DC4[(s16)__builtin_abs(index)] == 2) {
        color = Hud_GetPulseColor(0x20C020);
        *r = color & 0xFF;
        *g = (color & 0xFF00) >> 8;
        *b = ((u32)color >> 16) & 0xFF;
    } else if (flag == 0) {
        if (selected != 0) {
            *r = 0x50;
            *g = 0x50;
            *b = 0xA6;
        } else {
            *r = 0x96;
            *g = 0x5F;
            *b = 0xB4;
        }
    } else {
        *r = 0x2E;
        *g = 0x8A;
        *b = 0x87;
    }
}
