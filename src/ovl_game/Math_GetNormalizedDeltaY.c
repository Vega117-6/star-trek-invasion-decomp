#include "common.h"
/** Math_GetNormalizedDeltaY @ 0x800831CC (GAME.OVL) [confirmed]
 * Computes a-b with 0x80085AC4, normalizes with Math_NormalizeVector and returns only the Y component.
 */

void Vec3_Sub(s32 *out, s32 *a, s32 *b);
void Math_NormalizeVector(s32 *in, s32 *out);

s32 Math_GetNormalizedDeltaY(s32 *a, s32 *b) {
    s32 v[3];
    Vec3_Sub(v, a, b);
    Math_NormalizeVector(v, v);
    return v[1];
}
