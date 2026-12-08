#include "common.h"
/** Path_InitSegment @ 0x80093304 (GAME.OVL) [confirmed]
 * From node 0x44 copies endpoints (+8, +0x14) into seg+0/+0x10 and tangents (+0x28 *10, +0x34 *-10) into
 * seg+0x20/+0x30, then orientation matrices (LookAt/MatrixFromTwoVectors) at seg+0x70, +0x90, +0xb0; also called
 * by Ai_InitPathFollow and Ai_StartRangePathLeg.
 */

extern s32 Math_GetNormalizedDeltaY(s32 *a, s32 *b);
extern void Ai_GetPathPoint(void *seg, s32 *out, s32 index, s32 flag);
extern void Vec3_SubInPlace(s32 *a, s32 *b);
extern void Vec3_Sub(s32 *out, s32 *a, s32 *b);
extern void Math_LookAtMatrix(s32 *a, s32 *b, void *out);
extern void Math_MatrixFromTwoVectors(s32 *a, s32 *b, void *out);
extern void ApplyTransposeMatrixLV(void *m, s32 *v, void *out);
extern void Math_MulMatrixTransposeLeft(void *a, void *b, void *out);

void Path_InitSegment(s32 *seg, s32 *src) {
    s32 p0[3];
    s32 p1[3];
    u8 m[32];
    s32 *dir;
    s32 d;
    u8 steep;
    s32 *mat;

    seg[0] = src[2];
    seg[1] = src[3];
    seg[2] = src[4];
    seg[4] = src[5];
    seg[5] = src[6];
    seg[6] = src[7];
    seg[8] = src[10] * 10;
    seg[9] = src[11] * 10;
    seg[10] = src[12] * 10;
    seg[12] = -(src[13] * 10);
    dir = src + 5;
    seg[13] = -(src[14] * 10);
    seg[14] = -(src[15] * 10);
    src += 2;
    d = Math_GetNormalizedDeltaY(dir, src);
    steep = (d < 0 ? -d : d) >= 0x800;
    Ai_GetPathPoint(seg, p0, 0, 0);
    Ai_GetPathPoint(seg, p1, 1, 0);
    Vec3_SubInPlace(p1, p0);
    Vec3_Sub(p0, dir, src);
    p0[0] = -p0[0];
    p0[1] = -p0[1];
    p0[2] = -p0[2];
    if (steep) {
        Math_LookAtMatrix(p1, p0, seg + 28);
    } else {
        Math_MatrixFromTwoVectors(p1, p0, seg + 28);
    }
    p0[0] = -p0[0];
    p0[1] = -p0[1];
    p0[2] = -p0[2];
    ApplyTransposeMatrixLV(seg + 28, p0, seg + 24);
    p1[0] = -p1[0];
    p1[1] = -p1[1];
    p1[2] = -p1[2];
    if (steep) {
        Math_LookAtMatrix(p0, p1, m);
    } else {
        Math_MatrixFromTwoVectors(p0, p1, m);
    }
    mat = seg + 28;
    Math_MulMatrixTransposeLeft(mat, m, seg + 36);
    Math_MulMatrixTransposeLeft(m, mat, seg + 44);
}
