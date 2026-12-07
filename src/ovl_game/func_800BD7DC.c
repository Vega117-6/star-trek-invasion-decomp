/** Collision_SegmentNearSphere @ 0x800BD7DC (GAME.OVL) [confirmed]
 * Radius = max(param_4,0x708)+200; param_5==0 tests only the start for |dx|,|dy|; otherwise box on start and end
 * and Math_ApproxDistance3 with d-d/8 <= radius; callers Collision_SegmentVsShip and
 * Collision_ProjectilesVsShipPart.
 */
#include "common.h"

typedef struct Vec { s32 x, y, z, pad; } Vec;
extern s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);

s32 Collision_SegmentNearSphere(s32 *p1, s32 *p2, s32 *c, s32 r, s32 both)
{
    Vec d;
    Vec e;
    s32 dx, dy, dz;
    s32 t, v;

    if (r < 0x708) r = 0x708;
    r += 0xC8;
    dx = p1[0] - c[0];
    if (dx < 0) dx = c[0] - p1[0];
    d.x = dx;
    dy = p1[1] - c[1];
    if (dy < 0) dy = c[1] - p1[1];
    d.y = dy;
    dz = p1[2] - c[2];
    if (dz < 0) dz = c[2] - p1[2];
    d.z = dz;
    if (both == 0) {
        if (r < dx) return 0;
        if (r < dy) return 0;
        v = r < dz; goto test;
    }
    v = p2[0] - c[0];
    if (v < 0) v = c[0] - p2[0];
    e.x = v;
    v = p2[1] - c[1];
    if (v < 0) v = c[1] - p2[1];
    e.y = v;
    v = p2[2] - c[2];
    if (v < 0) v = c[2] - p2[2];
    e.z = v;
    if (r < dx) goto chk;
    if (r < dy) goto chk;
    if (r < dz) {
chk:
        if (r < e.x) return 0;
        if (r < e.y) return 0;
        if (r < e.z) return 0;
    }
    t = Math_ApproxDistance3(d.x, d.y, d.z);
    if (!(r < t - (t >> 3))) return 1;
    t = Math_ApproxDistance3(e.x, e.y, e.z);
    v = r < t - (t >> 3);
test:
    if (v) { both = 0; return 0; }
    return 1;
}
