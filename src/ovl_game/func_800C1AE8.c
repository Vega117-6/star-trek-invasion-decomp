/** Ai_SetPointBehindShip @ 0x800C1AE8 (GAME.OVL) [confirmed]
 * Writes into obj+0xA0..0xA8 (the object's work area, not ext) the position of ship param_2 (the target) shifted
 * by -radius*0x80 along its forward axis (Ship_AddForwardOffset). Called only by Ai_StartGetBehind;
 * Ai_UpdateCombat in state 0x10 points to it (obj+0xA0).
 */
#include "common.h"

extern s32 Ship_AddForwardOffset(void *ship, void *offset, s32 dist);

void Ai_SetPointBehindShip(void *arg0, void *arg1) {
    s32 x;
    s32 y;
    s32 z;
    s32 len;

    x = *(s32 *)((u8 *)arg1 + 0x14);
    y = *(s32 *)((u8 *)arg1 + 0x18);
    z = *(s32 *)((u8 *)arg1 + 0x1C);
    *(s32 *)((u8 *)arg0 + 0xA0) = x;
    *(s32 *)((u8 *)arg0 + 0xA4) = y;
    *(s32 *)((u8 *)arg0 + 0xA8) = z;
    len = *(s32 *)((u8 *)arg1 + 0xF8);
    Ship_AddForwardOffset(arg1, (u8 *)arg0 + 0xA0, -(len << 7));
}
