#include "common.h"
/** Math_ReflectVector @ 0x8001C874 (SLUS_009.24) [confirmed]
 * computes v - 2*(v.n)*n in 4.12 (reflection about normal n) and passes the result to 0x80049330.
 */

void VectorNormal(s32 *, void *);

void Math_ReflectVector(s32 *v, s32 *n, void *dst) {
    s32 out[3];
    s32 dot;
    s32 t;

    dot = ((n[0] * v[0]) >> 12) + ((n[1] * v[1]) >> 12) + ((n[2] * v[2]) >> 12);
    dot = dot * 2;
    t = dot * n[0];
    out[0] = v[0] - (t >> 12);
    t = dot * n[1];
    out[1] = v[1] - (t >> 12);
    t = dot * n[2];
    out[2] = v[2] - (t >> 12);
    VectorNormal(out, dst);
}
