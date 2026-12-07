/** Hud_GetPulseColor @ 0x800F200C (GAME.OVL) [confirmed]
 * Gfx_ScaleColor(color, ((rsin(DAT_800569BC<<7)>>8)+0x40)*0xFFF/0x50): pulsing intensity driven by the frame
 * counter; only caller Hud_GetWeaponIconColor.
 */
#include "common.h"

s32 Gfx_ScaleColor(s32, s32);
s32 rsin(s32);
extern s32 g_FrameCounter;

void Hud_GetPulseColor(volatile s32 arg0) {
    s16 temp;

    temp = (rsin(g_FrameCounter << 7) >> 8) + 0x40;
    arg0 = Gfx_ScaleColor(arg0, (temp * 0xFFF) / 80);
}
