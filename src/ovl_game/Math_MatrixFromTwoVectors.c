#include "common.h"
/** Math_MatrixFromTwoVectors @ 0x80081954 (GAME.OVL) [confirmed]
 * Normalizes the two vectors, Z=v1, Y=normal(v1 x v2), X=normal(v1 x Y) with OuterProduct12/VectorNormal and
 * writes the 3x3 short matrix (columns X,Y,Z); sole caller Path_InitSegment.
 */

extern void OuterProduct12(s32 *a, s32 *b, s32 *out);
extern void Math_NormalizeVector(s32 *src, s32 *dst);
extern void VectorNormal(s32 *src, s32 *dst);

void Math_MatrixFromTwoVectors(s32 *a, s32 *b, s16 *m) {
    s32 vb[3];
    s32 vd[3];
    s32 vc[3];
    s32 va[3];

    Math_NormalizeVector(a, va);
    Math_NormalizeVector(b, vb);
    OuterProduct12(va, vb, vc);
    VectorNormal(vc, vc);
    OuterProduct12(va, vc, vd);
    VectorNormal(vd, vd);
    m[0] = vd[0];
    m[3] = vd[1];
    m[6] = vd[2];
    m[1] = vc[0];
    m[4] = vc[1];
    m[7] = vc[2];
    m[2] = va[0];
    m[5] = va[1];
    m[8] = va[2];
}
