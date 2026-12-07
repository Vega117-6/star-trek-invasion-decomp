/** Obj_FindNearestPartFace @ 0x801047D4 (GAME.OVL) [confirmed]
 * Walks the 4 face lists of the mesh (tri +0x1C n +0x10 stride 0x18, quad +0x20 n +0x12 stride 0x1C, tri tex
 * +0x24 n +0x14, quad tex +0x28 n +0x16) of the node part via 0x8005C9C8 and with Obj_TestPartFaceDistance keeps
 * the one nearest to point param_4; caller BorgTube_InitBeamElementTransform.
 */
#include "common.h"

typedef struct Tri { s16 idx[3]; s16 vert2; s16 pad[8]; } Tri;
typedef struct Quad { s16 idx[4]; s16 vert2; s16 pad[9]; } Quad;
typedef struct Tri2 { s16 idx[6]; s16 pad[12]; } Tri2;
typedef struct Quad2 { s16 idx[8]; s16 pad[14]; } Quad2;
typedef struct Mesh {
    s16 (*verts)[4];
    s16 (*verts2)[4];
    s32 pad8[2];
    s16 nTri;
    s16 nQuad;
    s16 nTri2;
    s16 nQuad2;
    s32 pad18;
    Tri *tri;
    Quad *quad;
    Tri2 *tri2;
    Quad2 *quad2;
} Mesh;
typedef struct Part { u8 pad[0x28]; void **model; } Part;
typedef struct Obj { u8 pad[0x160]; s16 type; } Obj;

extern u8 D_8005C9C8[];
void Math_EulerToMatrix(void *m, s16 x, s16 y, s16 z);
void ApplyMatrixSV(void *m, s32 a, s32 b);
void Obj_TestPartFaceDistance(void *a, void *b, void *c, void *d, void *o, s32 part, s32 *best, s32 x, s32 y, void *p, s32 out, s32 idx, s32 *res);

s32 Obj_FindNearestPartFace(Obj **objp, s32 part, s32 x, s32 y, s32 out) {

    s16 c[3];
    s32 m[8];
    s32 best;
    s32 res;
    s16 *p;
    Mesh *mesh;
    s32 i;
    Tri *ttri; Quad *tquad; Tri2 *ttri2; Quad2 *tquad2;
    u8 *partp;
    s16 *a, *b, *d, *e;

    partp = *(u8 **)(D_8005C9C8 + (*objp)->type * 0x64) + part * 0x30;
    {
        s32 rx = *(s16 *)(partp + 0x18);
        s32 ry = *(s16 *)(partp + 0x1A);
        s32 rz = *(s16 *)(partp + 0x1C);
        best = -1;
        Math_EulerToMatrix(m, rx, ry, rz);
    }
    mesh = *(Mesh **)(((void **)(*(void ***)(partp + 0x28))[1])[2]);
    for (ttri = mesh->tri, i = 0; i < mesh->nTri; i++, ttri++) {
        Tri *t = ttri;
        Obj_TestPartFaceDistance((u8 *)mesh->verts + t->idx[0] * 8, (u8 *)mesh->verts + t->idx[1] * 8, (u8 *)mesh->verts + t->idx[2] * 8, 0, objp, part, &best, x, y, (u8 *)mesh->verts2 + mesh->tri->vert2 * 8, out, i, &res);
    }
    for (tquad = mesh->quad, i = 0; i < mesh->nQuad; i++, tquad++) {
        Quad *t = tquad;
        Obj_TestPartFaceDistance((u8 *)mesh->verts + t->idx[0] * 8, (u8 *)mesh->verts + t->idx[1] * 8, (u8 *)mesh->verts + t->idx[2] * 8, (u8 *)mesh->verts + t->idx[3] * 8, objp, part, &best, x, y, (u8 *)mesh->verts2 + mesh->quad->vert2 * 8, out, i, &res);
    }
    for (ttri2 = mesh->tri2, i = 0; i < mesh->nTri2; i++, ttri2++) {
        Tri2 *t = ttri2;
        u8 *p0 = (u8 *)mesh->verts + t->idx[0] * 8;
        u8 *p2 = (u8 *)mesh->verts + t->idx[2] * 8;
        u8 *p1 = (u8 *)mesh->verts + t->idx[1] * 8;
        a = mesh->verts2[t->idx[3]];
        b = mesh->verts2[t->idx[4]];
        d = mesh->verts2[t->idx[5]];
        c[0] = (a[0] + b[0] + d[0]) / 3;
        c[1] = (a[1] + b[1] + d[1]) / 3;
        c[2] = (a[2] + b[2] + d[2]) / 3;
        Obj_TestPartFaceDistance(p0, p1, p2, 0, objp, part, &best, x, y, c, out, i, &res);
    }
    for (tquad2 = mesh->quad2, i = 0; i < mesh->nQuad2; i++, tquad2++) {
        Quad2 *t = tquad2;
        u8 *p0 = (u8 *)mesh->verts + t->idx[0] * 8;
        u8 *p1 = (u8 *)mesh->verts + t->idx[1] * 8;
        u8 *p2 = (u8 *)mesh->verts + t->idx[2] * 8;
        u8 *p3 = (u8 *)mesh->verts + t->idx[3] * 8;
        a = mesh->verts2[t->idx[4]];
        b = mesh->verts2[t->idx[5]];
        d = mesh->verts2[t->idx[6]];
        e = mesh->verts2[t->idx[7]];
        c[0] = (a[0] + b[0] + d[0] + e[0]) >> 2;
        c[1] = (a[1] + b[1] + d[1] + e[1]) >> 2;
        c[2] = (a[2] + b[2] + d[2] + e[2]) >> 2;
        Obj_TestPartFaceDistance(p0, p1, p2, p3, objp, part, &best, x, y, c, out, i, &res);
    }
    ApplyMatrixSV(m, out, out);
    ApplyMatrixSV((u8 *)*objp + 0x10C, out, out);
    return res;
}
