/** Ai_ChooseNextOrbitPoint @ 0x80083428 (GAME.OVL) [confirmed]
 * Of the two adjacent angles (indices +-1 mod 4, signs from table 80115F18) at 4*radius, returns the one that is
 * NOT nearest the ship (continues the circuit). Called by Ai_UpdateAttack state 4.
 */
#include "common.h"

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct Ship { u8 pad[0xF8]; s32 radius; } Ship;
typedef struct { s8 x, z; } XZ;
extern XZ D_80115F18[];
void Ship_LocalXZToWorldTrackNearest(void *ship, VECTOR *vec, s32 x, s32 z, u16 index, VECTOR *origin, s32 *bestDist, u16 *bestIndex);
u16 Ai_ChooseNextOrbitPoint(void *unused, Ship *ship, VECTOR *out, s32 index) {
    VECTOR first;
    VECTOR second;
    s32 nearest;
    u16 best;
    s32 radius;
    short i0;
    u16 i0b;
    s32 next;

    best = 0xFFFF;
    radius = ship->radius << 2;
    i0 = (index + 3) & 3;
    i0b = i0;
    next = (index + 1) & 3;
    Ship_LocalXZToWorldTrackNearest(ship, &first, radius * D_80115F18[i0].x, radius * D_80115F18[i0].z, i0b, out, &nearest, &best);
    Ship_LocalXZToWorldTrackNearest(ship, &second, radius * D_80115F18[next].x, radius * D_80115F18[next].z, next, out, &nearest, &best);
    if (best == i0) {
        *out = second;
        return next;
    }
    *out = first;
    return i0b;
}
