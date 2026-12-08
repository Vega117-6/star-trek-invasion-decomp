#include "common.h"
/** Path_GetChordLength @ 0x80093A38 (GAME.OVL) [confirmed]
 * Two Path_EvalPoint(seg,&p,t) calls at parameters param_2 and param_3, and the square root of the sum of
 * squared differences (Math_Sqrt 8003322c); no direct caller, it is the chord length between two points of the
 * curve.
 */

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

extern void Path_EvalPoint(void *path, Vec3 *out, s32 t);
extern s32 Math_Sqrt(s32 value);

s32 Path_GetChordLength(void *path, s32 startT, s32 endT) {
    Vec3 start;
    Vec3 end;
    s32 dx;
    s32 dy;
    s32 dz;

    Path_EvalPoint(path, &start, startT);
    Path_EvalPoint(path, &end, endT);
    dx = end.x - start.x;
    dy = end.y - start.y;
    dz = end.z - start.z;
    return Math_Sqrt(dx * dx + dy * dy + dz * dz);
}
