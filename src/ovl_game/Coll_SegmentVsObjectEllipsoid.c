#include "common.h"
/** Coll_SegmentVsObjectEllipsoid @ 0x800E6F10 (GAME.OVL) [confirmed]
 * Moves the segment into object space (object scale, transpose of the matrix), pre-test Math_ClipSegmentToBox
 * with half-axes 8005C9D4/D6/D8[model*0x64]*radius>>12, then quadratic equation with Math_Sqrt on the axes
 * scaled by 8005C9DC/DE/E0 (ellipsoid factors) and radius param_8; returns the impact point in world space.
 */

extern u8 D_8005C9B0[];

void ApplyTransposeMatrixLV(void *m, s32 *in, s32 *out);
void ApplyMatrixLV(void *m, s32 *in, s32 *out);
s32 Math_ClipSegmentToBox(s32 *a, s32 *b, s32 *box);
s32 Math_Sqrt(s32 v);

s32 Coll_SegmentVsObjectEllipsoid(s32 *segEnd, s32 *segStart, s32 *center, void *mat, s32 idx, s32 shift, s32 *out, s32 scale)
{
    u8 *model;
    s32 la[4];
    s32 lb[4];
    s32 pa[4];
    s32 pb[4];
    s32 ea[4];
    s32 eb[4];
    s32 box[4];
    s32 sa, sb, sc, sd, se, sf, sg;
    s32 qa, qb, qc;
    s32 acc;
    s32 n;
    s32 x, y, z;
    s32 t0, t1;
    s32 sq, nb, sh;
    s32 r;
    s32 t;

    model = D_8005C9B0 + idx * 100;
    if (shift > 0) {
        la[0] = (segStart[0] - center[0]) >> shift;
        la[1] = (segStart[1] - center[1]) >> shift;
        la[2] = (segStart[2] - center[2]) >> shift;
        lb[0] = (segEnd[0] - center[0]) >> shift;
        lb[1] = (segEnd[1] - center[1]) >> shift;
        lb[2] = (segEnd[2] - center[2]) >> shift;
    } else {
        la[0] = (segStart[0] - center[0]) << -shift;
        la[1] = (segStart[1] - center[1]) << -shift;
        la[2] = (segStart[2] - center[2]) << -shift;
        lb[0] = (segEnd[0] - center[0]) << -shift;
        lb[1] = (segEnd[1] - center[1]) << -shift;
        lb[2] = (segEnd[2] - center[2]) << -shift;
    }
    ApplyTransposeMatrixLV(mat, la, pa);
    ApplyTransposeMatrixLV(mat, lb, pb);
    box[0] = (*(s16 *)(model + 0x24) * scale) >> 12;
    box[1] = (*(s16 *)(model + 0x26) * scale) >> 12;
    box[2] = (*(s16 *)(model + 0x28) * scale) >> 12;
    if (Math_ClipSegmentToBox(pa, pb, box) == 0) {
        return 0;
    }

    ea[0] = (pb[0] * *(s16 *)(model + 0x2C)) >> 12;
    ea[1] = (pb[1] * *(s16 *)(model + 0x2E)) >> 12;
    ea[2] = (pb[2] * *(s16 *)(model + 0x30)) >> 12;
    eb[0] = ((pa[0] - pb[0]) * *(s16 *)(model + 0x2C)) >> 12;
    eb[1] = ((pa[1] - pb[1]) * *(s16 *)(model + 0x2E)) >> 12;
    eb[2] = ((pa[2] - pb[2]) * *(s16 *)(model + 0x30)) >> 12;

    n = 0;
    r = scale;
    acc = __builtin_abs(ea[0]) | __builtin_abs(ea[1]) | __builtin_abs(ea[2]) | __builtin_abs(eb[0]) | __builtin_abs(eb[1]) | __builtin_abs(eb[2]) | r;
    while (acc >= 0x80) {
        acc >>= 1;
        n++;
    }

    ea[0] >>= n;
    ea[1] >>= n;
    eb[0] >>= n;
    eb[1] >>= n;
    eb[2] >>= n;
    ea[2] >>= n;
    r >>= n;
    sa = ea[0] * ea[0];
    sb = ea[1] * ea[1];
    sd = eb[0] * eb[0];
    se = eb[1] * eb[1];
    sf = eb[2] * eb[2];
    sg = ea[2] * ea[2];
    sq = r * r;
    qa = se + sf + 0;
    qa = sd + se + sf;
    qb = sa + sb + sg;
    if (qa != 0) {
    nb = eb[0] * (ea[0] << 1) + eb[1] * (ea[1] << 1) + eb[2] * (ea[2] << 1);
    qc = nb * nb - qa * ((qb - sq) << 2);
    if (qc < 0) {
        return 0;
    }
    sh = Math_Sqrt(qc);
    qa <<= 1;
    t0 = ((-nb + sh) << 8) / qa;
    t1 = ((-nb - sh) << 8) / qa;
    if ((u32)t0 > 0x100) {
        if ((u32)t1 > 0x100) {
            return 0;
        }
    } else if ((u32)t1 > 0x100) {
        t1 = t0;
    } else if (t0 < t1) {
        t1 = t0;
    }
    t = t1;
    out[0] = pb[0] + (((pa[0] - pb[0]) * t) >> 8);
    out[1] = pb[1] + (((pa[1] - pb[1]) * t) >> 8);
    out[2] = pb[2] + (((pa[2] - pb[2]) * t) >> 8);
    ApplyMatrixLV(mat, out, out);
    if (shift > 0) {
        out[0] <<= shift;
        out[1] <<= shift;
        out[2] <<= shift;
    } else {
        out[0] >>= -shift;
        out[1] >>= -shift;
        out[2] >>= -shift;
    }
    out[0] += center[0];
    out[1] += center[1];
    out[2] += center[2];
    return 1;
    }
    return 0;
}
