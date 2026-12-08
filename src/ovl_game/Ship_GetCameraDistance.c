#include "common.h"
/** Ship_GetCameraDistance @ 0x800B4660 (GAME.OVL) [confirmed]
 * Read: if +0xfc&0x100 uses Ship_GetHullPointToward toward the camera (DAT_80058c98+8), distance
 * Math_ApproxDistance3; callers Player_StartEvasiveAction/UpdateEvasiveAction.
 */

s32 Math_ApproxDistance3(s32, s32, s32);
s32 Ship_GetHullPointToward(void *, u8 *, s32 *, s32, s32);
extern u8 *D_80058C98;

void Ship_GetCameraDistance(u8 *arg0) {
    s32 hull[3];
    s32 x;
    s32 y;
    s32 z;

    if (*(s32 *)(arg0 + 0xFC) & 0x100) {
        Ship_GetHullPointToward(arg0, D_80058C98 + 8, hull, 0, 0);
        x = hull[0] + *(s32 *)(arg0 + 0x14);
        hull[0] = x;
        y = hull[1] + *(s32 *)(arg0 + 0x18);
        hull[1] = y;
        z = hull[2] + *(s32 *)(arg0 + 0x1C);
        hull[2] = z;
        Math_ApproxDistance3(x - *(s32 *)(D_80058C98 + 8), y - *(s32 *)(D_80058C98 + 0xC), z - *(s32 *)(D_80058C98 + 0x10));
    } else {
        Math_ApproxDistance3(*(s32 *)(arg0 + 0x14) - *(s32 *)(D_80058C98 + 8), *(s32 *)(arg0 + 0x18) - *(s32 *)(D_80058C98 + 0xC), *(s32 *)(arg0 + 0x1C) - *(s32 *)(D_80058C98 + 0x10));
    }
}
