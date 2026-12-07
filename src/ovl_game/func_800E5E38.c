/** Math_ClipSegmentToBox @ 0x800E5E38 (GAME.OVL) [confirmed]
 * Quick reject per axis, then normalizes the values below 0x3FFF and clips IN PLACE the endpoints
 * param_1/param_2 against the six planes of the box centered on the origin with half-axes param_3 (slab clipping
 * with interpolation of the other axes); 0 if rejected; callers Coll_SegmentVsObjectEllipsoid,
 * Collision_RaycastShip, Borg_RaycastNearestHit, Beam_CheckCollisions (half-axes 3000).
 */
#include "common.h"

#define ABS(x) __builtin_abs(x)

/* clips the segment against the plane p[ax] = l, moving q */
#define CLIP(p, q, ax, o1, o2, l)                                              \
    q[o1] = q[o1] - (q[o1] - p[o1]) * (q[ax] - (l)) / (q[ax] - p[ax]);         \
    q[o2] = q[o2] - (q[o2] - p[o2]) * (q[ax] - (l)) / (q[ax] - p[ax]);         \
    q[ax] = (l);

#define CLIPP(a, b, ax, o1, o2, l)                                             \
    a[o1] = b[o1] - (b[o1] - a[o1]) * (b[ax] - (l)) / (b[ax] - a[ax]);         \
    a[o2] = b[o2] - (b[o2] - a[o2]) * (b[ax] - (l)) / (b[ax] - a[ax]);         \
    a[ax] = (l);

#define AXIS(ax, o1, o2)                                                       \
    if (a[ax] < lim[ax] && lim[ax] < b[ax]) { CLIP(a, b, ax, o1, o2, lim[ax]) }   \
    if (b[ax] < lim[ax] && lim[ax] < a[ax]) { CLIPP(a, b, ax, o1, o2, lim[ax]) }  \
    if (-lim[ax] < a[ax] && b[ax] < -lim[ax]) { CLIP(a, b, ax, o1, o2, -lim[ax]) } \
    if (-lim[ax] < b[ax] && a[ax] < -lim[ax]) { CLIPP(a, b, ax, o1, o2, -lim[ax]) }

s32 Math_ClipSegmentToBox(s32 *a, s32 *b, s32 *box) {
    s32 lim[3];
    s32 shift;
    s32 bits;
    s32 inside;
    s32 ax, ay, az, cx, cy, cz;

    ax = a[0];
    cx = box[0];
    shift = 0;
    if (cx < ax && cx < b[0]) return 0;
    ay = a[1];
    cy = box[1];
    if (cy < ay && cy < b[1]) return 0;
    az = a[2];
    cz = box[2];
    if (cz < az && cz < b[2]) return 0;
    if (ax < -cx && b[0] < -cx) return 0;
    if (ay < -cy && b[1] < -cy) return 0;
    if (az < -cz && b[2] < -cz) return 0;

    bits = ABS(a[0]) | ABS(a[1]) | ABS(a[2]) | ABS(b[0]) | ABS(b[1]) | ABS(b[2]) |
           ABS(box[0]) | ABS(box[1]) | ABS(box[2]);
    while (bits >= 0x4000) {
        bits >>= 1;
        shift++;
    }

    a[0] >>= shift;
    a[1] >>= shift;
    a[2] >>= shift;
    b[0] >>= shift;
    b[1] >>= shift;
    b[2] >>= shift;
    lim[0] = box[0] >> shift;
    lim[1] = box[1] >> shift;
    lim[2] = box[2] >> shift;

    AXIS(0, 1, 2)
    AXIS(1, 0, 2)
    AXIS(2, 0, 1)

    inside = 0;
    if (a[0] <= lim[0] && a[0] >= -lim[0]) {
        if (a[1] <= lim[1] && a[1] >= -lim[1]) {
            if (a[2] <= lim[2] && a[2] >= -lim[2]) {
                inside = 1;
                bits = 0;
            }
        }
    }

    a[0] <<= shift;
    a[1] <<= shift;
    a[2] <<= shift;
    b[0] <<= shift;
    b[1] <<= shift;
    b[2] <<= shift;
    return inside;
}
