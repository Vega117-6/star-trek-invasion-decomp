#include "common.h"
/** Weapon_FireSubdividedTriangle @ 0x800FB680 (GAME.OVL) [confirmed]
 * Read: barycenter of the three normalized directions (VectorNormalSS), Proj_SpawnClass5(pos+0x14,dir,0x1C) and
 * recursion on the three subtriangles until param_4>0; caller Weapon_FireOmniBurst (level 2) and itself.
 */

typedef s32 M2C_UNK;

M2C_UNK Proj_SpawnClass5(void *, s16 *, s32);
s32 VectorNormalSS(s16 *, s16 *);

void Weapon_FireSubdividedTriangle(s16 *v0, s16 *v1, s16 *v2, s32 depth, u8 *owner) {
    s16 mid[3];
    s32 next;

    mid[0] = (v0[0] + v1[0] + v2[0]) / 3;
    mid[1] = (v0[1] + v1[1] + v2[1]) / 3;
    mid[2] = (v0[2] + v1[2] + v2[2]) / 3;
    VectorNormalSS(mid, mid);
    Proj_SpawnClass5(owner + 0x14, mid, 0x1C);
    if (depth != 0) {
        next = depth - 1;
        Weapon_FireSubdividedTriangle(v0, v1, mid, next, owner);
        Weapon_FireSubdividedTriangle(v0, v2, mid, next, owner);
        Weapon_FireSubdividedTriangle(v1, v2, mid, next, owner);
    }
}
