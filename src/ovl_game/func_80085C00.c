/** Vec3_NormalizeInPlace @ 0x80085C00 (GAME.OVL) [confirmed]
 * One-liner: Math_NormalizeVector(v,v), no direct caller in the decompile; sits among the Vec3_* helpers
 * 0x80085a74..0x80085b44.
 */
#include "common.h"

void Math_NormalizeVector(void *, void *);
void Vec3_NormalizeInPlace(void *v) {
    Math_NormalizeVector(v, v);
}
