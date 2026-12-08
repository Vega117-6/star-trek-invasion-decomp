#include "common.h"
/** Path_BuildSplineControls @ 0x8007FD7C (GAME.OVL) [confirmed]
 * From the node (record 0x44: pos +8, tangents +0x28/+0x34) and the chain from Path_FindLinkedNode derives the
 * tangents, brings them into path space (ApplyTransposeMatrixLV with matrix +0x70, ApplyMatrixLV with +0xd0),
 * scales them with Math_ScaleVectorMulDiv, writes points/tangents into the path buffer (+0..+0x3c) and
 * Path_ComputeLength in +0xF0.
 */

typedef struct Vec4 {
    s32 x, y, z, w;
} Vec4;

typedef struct Mat32 {
    Vec4 a, b;
} Mat32;

typedef struct PathNode {
    u8 pad0[4];
    u16 link;
    u8 pad6[2];
    s32 pos[3];
    s32 last[3];
    u8 pad20[8];
    s32 c[7];
} PathNode;

typedef struct Spline {
    Vec4 v0;
    Vec4 v10;
    Vec4 v20;
    Vec4 v30;
    s32 p40[4];
    s32 p50[4];
    u8 pad60[0x10];
    s32 m70[24];
    Mat32 mD0;
    s32 length;
} Spline;

extern PathNode *Path_GetLastNode(PathNode *);
extern PathNode *Path_FindLinkedNode(PathNode *, s32, s32);
extern s32 Math_ApproxDistance3(s32, s32, s32);
extern void Math_NormalizeVector(void *, void *);
extern void ApplyTransposeMatrixLV(void *, void *, void *);
extern void ApplyMatrixLV(void *, void *, void *);
extern void Math_ScaleVectorMulDiv(void *, s32, s32, s32, s32);
extern void Vec3_Sub(void *, void *, void *);
extern void Vec3_Add(void *, void *, void *);
extern s32 Path_ComputeLength(Spline *);

void Path_BuildSplineControls(s32 unused, PathNode *node, Spline *out, u8 limit, Mat32 *basis) {
    Vec4 a;
    Vec4 b;
    s32 *p40;
    s32 *p50;
    s32 dist0;
    s32 distA;
    s32 distB;
    u8 count;
    s32 flag;
    s32 hit;
    s32 hit1;
    s32 *startPos;
    s32 distC;
    Vec4 *pb;
    PathNode *last;
    PathNode *next;
    Vec4 *pa;

    startPos = node->pos;
    last = Path_GetLastNode(node);
    dist0 = Math_ApproxDistance3(node->pos[0] - last->last[0], node->pos[1] - last->last[1], node->pos[2] - last->last[2]);
    a = *(Vec4 *)&node->c[0];
    b = *(Vec4 *)&node->c[3];
    distA = Math_ApproxDistance3(a.x, a.y, a.z);
    distB = Math_ApproxDistance3(b.x, b.y, b.z);
    count = 0;
    distC = Math_ApproxDistance3(out->p40[0] - out->p50[0], out->p40[1] - out->p50[1], out->p40[2] - out->p50[2]);
    p40 = out->p40;
    p50 = out->p50;
    flag = limit;
    if (flag == 0) {
        out->mD0 = *basis;
    }
    pa = &a;
    Math_NormalizeVector(pa, pa);
    Math_NormalizeVector(&b, &b);
    ApplyTransposeMatrixLV(out->m70, pa, pa);
    ApplyTransposeMatrixLV(out->m70, &b, &b);
    ApplyMatrixLV(&out->mD0, pa, pa);
    ApplyMatrixLV(&out->mD0, &b, &b);
    Math_ScaleVectorMulDiv(pa, distA, distC, dist0, 10);
    Math_ScaleVectorMulDiv(&b, distB, distC, dist0, -10);
    pb = &b;
    if (flag == 0) {
        out->v0 = *(Vec4 *)out->p40;
        out->v20 = a;
        out->v30 = b;
    }
    hit = flag;
    hit1 = flag + 1;
    while (1) {
        next = Path_FindLinkedNode(node, node->link, 1);
        if (next == 0) {
            break;
        }
        node = next;
        count++;
        a = *(Vec4 *)&node->c[0];
        b = *(Vec4 *)&node->c[3];
        Math_NormalizeVector(pa, pa);
        Math_NormalizeVector(pb, pb);
        ApplyTransposeMatrixLV(out->m70, pa, pa);
        ApplyTransposeMatrixLV(out->m70, pb, pb);
        ApplyMatrixLV(&out->mD0, pa, pa);
        ApplyMatrixLV(&out->mD0, pb, pb);
        Math_ScaleVectorMulDiv(pa, distA, distC, dist0, 10);
        Math_ScaleVectorMulDiv(pb, distB, distC, dist0, -10);
        if (hit == count) {
            out->v20 = a;
            out->v30 = b;
        }
        Vec3_Sub(pa, node->pos, startPos);
        Math_NormalizeVector(pa, pa);
        ApplyTransposeMatrixLV(out->m70, pa, pa);
        ApplyMatrixLV(&out->mD0, pa, pa);
        Math_ScaleVectorMulDiv(pa, Math_ApproxDistance3(startPos[0] - node->pos[0], startPos[1] - node->pos[1], startPos[2] - node->pos[2]), distC, dist0, 1);
        if (hit == count) {
            Vec3_Add(out, pa, p40);
        }
        if (count == hit1) {
            Vec3_Add(&out->v10, pa, p40);
        }
    }
    if (limit == count) {
        out->v10 = *(Vec4 *)p50;
    }
    out->length = Path_ComputeLength(out);
}
