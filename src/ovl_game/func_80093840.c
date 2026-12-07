/** Path_ComputeLength @ 0x80093840 (GAME.OVL) [confirmed]
 * Sums the distances (square root 8003322c) between the 32 consecutive points of the segment obtained with
 * Path_EvalPoint.
 */
#include "common.h"

extern void Path_EvalPoint(void *path, s32 *out, s32 t);
extern s32 Math_Sqrt(s32 v);

s32 Path_ComputeLength(void *path) {
    s32 prev[4];
    s32 cur[4];
    s32 total = 0;
    s32 i;
    Path_EvalPoint(path, prev, 0);
    for (i = 1; i < 32; i++) {
        s32 dx, dy, dz;
        Path_EvalPoint(path, cur, i);
        dx = cur[0] - prev[0];
        dy = cur[1] - prev[1];
        dz = cur[2] - prev[2];
        total += Math_Sqrt(dx * dx + dy * dy + dz * dz);
        prev[0] = cur[0];
        prev[1] = cur[1];
        prev[2] = cur[2];
    }
    return total;
}
