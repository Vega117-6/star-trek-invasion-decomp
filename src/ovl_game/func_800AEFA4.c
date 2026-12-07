/** Weapon_GetBlastDistanceToShip @ 0x800AEFA4 (GAME.OVL) [confirmed]
 * Read: param_1 projectile (pos +0x2C..0x34), param_2 ship: Math_ApproxDistance3 distance from the centre
 * (+0x14..) or, if +0xFC&0x100, from the hull point from Ship_GetHullPointToward; sole caller 800af078.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

s32 Ship_GetHullPointToward(void *, void *, s32 *, s32, s32);
s32 Math_ApproxDistance3(s32, s32, s32, s32);

void Weapon_GetBlastDistanceToShip(void *arg0, void *arg1) {
    s32 vec[3];

    if (FIELD(arg1, s32, 0xFC) & 0x100) {
        Ship_GetHullPointToward(arg1, (u8 *)arg0 + 0x2C, vec, 0, 0);
        vec[0] += FIELD(arg1, s32, 0x14);
        vec[1] += FIELD(arg1, s32, 0x18);
        vec[2] += FIELD(arg1, s32, 0x1C);
        Math_ApproxDistance3(vec[0] - FIELD(arg0, s32, 0x2C), vec[1] - FIELD(arg0, s32, 0x30),
                             vec[2] - FIELD(arg0, s32, 0x34), FIELD(arg0, s32, 0x34));
    } else {
        Math_ApproxDistance3(FIELD(arg0, s32, 0x2C) - FIELD(arg1, s32, 0x14),
                             FIELD(arg0, s32, 0x30) - FIELD(arg1, s32, 0x18),
                             FIELD(arg0, s32, 0x34) - FIELD(arg1, s32, 0x1C), FIELD(arg0, s32, 0x2C));
    }
}
