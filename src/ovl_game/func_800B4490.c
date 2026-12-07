/** Ship_GetDistance @ 0x800B4490 (GAME.OVL) [confirmed]
 * Read: Math_ApproxDistance3 distance between two ships, replacing the position with the hull point from
 * Ship_GetHullPointToward for those with (+0xfc&0x100100)==0x100100.
 */
#include "common.h"

typedef struct Ship {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xFC - 0x20];
    u32 flags;
} Ship;

extern void Ship_GetHullPointToward(Ship *ship, s32 *target, s32 *out, s32 a3, s32 a4);
extern s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);

s32 Ship_GetDistance(Ship *a, Ship *b) {
    s32 pa[3];
    s32 pb[3];
    s32 mask;
    s32 dx, dy, dz;
    s32 result;

    mask = 0x100100;
    if ((a->flags & mask) == mask) {
        Ship_GetHullPointToward(a, &b->x, pa, 0, 0);
        pa[0] += a->x;
        pa[1] += a->y;
        pa[2] += a->z;
        if ((b->flags & mask) == mask) {
            Ship_GetHullPointToward(b, &a->x, pb, 0, 0);
            pb[0] += b->x;
            pb[1] += b->y;
            pb[2] += b->z;
            dx = pa[0] - pb[0];
            dy = pa[1] - pb[1];
            dz = pa[2] - pb[2];
        result = Math_ApproxDistance3(dx, dy, dz);
        } else {
            dx = pa[0] - b->x;
            dy = pa[1] - b->y;
            dz = pa[2] - b->z;
        result = Math_ApproxDistance3(dx, dy, dz);
        }
    } else if ((b->flags & mask) == mask) {
        Ship_GetHullPointToward(b, &a->x, pb, 0, 0);
        pb[0] += b->x;
        pb[1] += b->y;
        pb[2] += b->z;
        dx = pb[0] - a->x;
        dy = pb[1] - a->y;
        dz = pb[2] - a->z;
        result = Math_ApproxDistance3(dx, dy, dz);
    } else {
        dx = a->x - b->x;
        dy = a->y - b->y;
        dz = a->z - b->z;
        result = Math_ApproxDistance3(dx, dy, dz);
    }
    return result;
}
