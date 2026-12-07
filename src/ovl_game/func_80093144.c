/** Path_EvalAtFraction @ 0x80093144 (GAME.OVL) [confirmed]
 * Evaluates the Hermite curve (points +0/+0x10, tangents +0x20/+0x30) at parameter param_2/param_3 in 13-bit
 * fixed point.
 */
#include "common.h"

typedef struct PathPoint {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} PathPoint;
void Path_EvalAtFraction(PathPoint *p, s32 num, s32 den, PathPoint *out) {
    s32 t;
    s32 t2;
    s32 t3;
    s32 w0;
    s32 w1;
    s32 w2;
    s32 w3;

    t = (num << 13) / den;
    t2 = (t * t) >> 13;
    t3 = (t2 * t) >> 13;
    w0 = t3 * 2 - t2 * 3;
    w1 = t2 * 3 - t3 * 2;
    w2 = (t3 - t2 * 2) + t;
    w3 = t3 - t2;
    out->x = (p[0].x * w0 + p[1].x * w1 + p[2].x * w2 + p[3].x * w3) >> 13;
    out->y = (p[0].y * w0 + p[1].y * w1 + p[2].y * w2 + p[3].y * w3) >> 13;
    out->z = (p[0].z * w0 + p[1].z * w1 + p[2].z * w2 + p[3].z * w3) >> 13;
    out->x = out->x + p[0].x;
    out->y = out->y + p[0].y;
    out->z = out->z + p[0].z;
}
