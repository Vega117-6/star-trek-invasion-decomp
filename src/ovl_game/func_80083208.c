/** Ai_ChooseNearestOrbitPoint @ 0x80083208 (GAME.OVL) [confirmed]
 * Generates with Ship_LocalToWorld the 4 corners (+-4*radius obj+0xF8 in local space) around the target, chooses
 * the one nearest the ship, passes the point to Ship_GetHullPointToward and returns index 0-3 (saved in obj+0xC8
 * by the caller).
 */
#include "common.h"

extern void Ship_LocalXZToWorldTrackNearest(void *, void *, s32, s32, s32, void *, void *, u16 *);
extern void Ship_GetHullPointToward(void *, void *, s32, s32, s32);

u16 Ai_ChooseNearestOrbitPoint(void *arg0, void *arg1, s32 arg2) {
    s32 hull[4][4];
    s32 sp60;
    u16 sp64;
    s32 step;
    s32 negStep;

    step = *(s32 *)((u8 *)arg1 + 0xF8) * 4;
    negStep = -step;
    sp64 = 0xFFFF;
    Ship_LocalXZToWorldTrackNearest(arg1, hull[0], negStep, negStep, 0, (u8 *)arg0 + 0x14, &sp60, &sp64);
    Ship_LocalXZToWorldTrackNearest(arg1, hull[1], step, negStep, 1, (u8 *)arg0 + 0x14, &sp60, &sp64);
    Ship_LocalXZToWorldTrackNearest(arg1, hull[2], step, step, 2, (u8 *)arg0 + 0x14, &sp60, &sp64);
    Ship_LocalXZToWorldTrackNearest(arg1, hull[3], negStep, step, 3, (u8 *)arg0 + 0x14, &sp60, &sp64);
    Ship_GetHullPointToward(arg1, (u8 *)hull + sp64 * 0x10, arg2, 0, 0);
    return sp64;
}
