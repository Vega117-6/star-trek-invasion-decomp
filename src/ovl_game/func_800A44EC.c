#include "common.h"
/** Script_SetShipLabelVisible @ 0x800A44EC (GAME.OVL) [confirmed]
 * Callback for live ship: arg!=0 sets bit 0x40000000 of +0x104, arg==0 clears it; Player_Update 0x8006ef74 line
 * 127 tests the bit and calls Hud_DrawShipNameLabel 0x800853d4 (Cam_ProjectObjectToScreen + Text_Draw).
 */

extern s32 Ai_IsPlacedObjectAlive(void *);

s32 Script_SetShipLabelVisible(void *arg0, s32 *arg1) {
    s32 flag = *arg1;

    if (Ai_IsPlacedObjectAlive(arg0) != 0) {
        if (flag != 0) {
            *(s32 *)(*(u8 **)((u8 *)arg0 + 0x1C) + 0x104) |= 0x40000000;
        } else {
            *(s32 *)(*(u8 **)((u8 *)arg0 + 0x1C) + 0x104) &= 0xBFFFFFFF;
        }
    }
    return 1;
}
