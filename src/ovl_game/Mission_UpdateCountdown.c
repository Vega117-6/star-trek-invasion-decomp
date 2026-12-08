#include "common.h"
/** Mission_UpdateCountdown @ 0x8008B9BC (GAME.OVL) [confirmed]
 * +0x48 callback: decrements +0x54 (frames); if <11 posts event 0x19 'Game Timer Expired' (Mission_PostShipEvent
 * on the camera target) and destroys itself; otherwise draws value/30+1 at (240,16) font 2 color 0x505050; also
 * destroys itself if 80058dce (mission over) or 80058e14 != 0.
 */

s32 Mission_PostShipEvent(s32, s32, s32, s32, s32);
void Text_SetFont(s32);
void Text_SetColor(s32);
void Text_DrawInteger(s32, s32, s32);

extern s16 D_80058DCE;
extern s32 D_80058E14;
extern void *g_CurrentCamera;

void Mission_UpdateCountdown(u8 *self) {
    s32 remaining;
    s32 seconds;

    remaining = *(s32 *)(self + 0x54) - 1;
    *(s32 *)(self + 0x54) = remaining;
    seconds = remaining / 30 + 1;
    if (remaining < 0xB) {
        goto post;
    }
    if (D_80058DCE != 0) {
        goto callback;
    }
    if (D_80058E14 == 0) {
        goto text;
    }
    goto callback;
post:
    Mission_PostShipEvent(*(s32 *)(*(u8 **)(*(u8 **)((u8 *)g_CurrentCamera + 4)) + 0x50), 0x19, 0, 0, 0);
callback:
    (*(void (**)(void *))(self + 0x4C))(self);
    return;
text:
    Text_SetFont(2);
    Text_SetColor(0x505050);
    Text_DrawInteger(seconds, 0xF0, 0x10);
}
