#include "common.h"
/** Model_DrawMeshDepthCued @ 0x800D6100 (GAME.OVL) [confirmed]
 * SetFarColor(0,0,0), SetRotMatrix(8005B430), Gte_TransformVertices; then for triangles (0x28 bytes, tag 0x34
 * GT3) and quads (0x34 bytes, tag 0x3C GT4) computes the average depth, discards if outside 1..599999 and colors
 * with NormalColorDpq3/NormalColorDpq (depth cue from 150000 on, (z-150000)>>6); sole caller Model_DrawNode.
 */

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 r, g, b, cd;
} CVECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct FaceGT3 {
    s16 v[3];
    s16 n[3];
    s32 uv0;
    s32 uv1;
    u16 uv2;
    u8 pad16[2];
    CVECTOR c[3];
} FaceGT3;

typedef struct FaceGT4 {
    s16 v[4];
    s16 n[4];
    s32 uv0;
    s32 uv1;
    u16 uv2;
    u16 uv3;
    CVECTOR c[4];
} FaceGT4;

typedef struct MeshData {
    s32 vertices;
    SVECTOR *normals;
    s16 vertexCount;
    u8 padA[6];
    s16 countFT3;
    s16 countFT4;
    s16 countGT3;
    s16 countGT4;
    u8 pad18[0xC];
    FaceGT3 *gt3;
    FaceGT4 *gt4;
} MeshData;

typedef struct MeshRef {
    MeshData *mesh;
    u8 pad4[2];
    s16 param;
} MeshRef;

typedef struct Prim {
    u8 pad0[3];
    u8 len;
    u8 pad4[3];
    u8 code;
    s32 xy0;
    s32 uv0;
    u8 pad10[4];
    s32 xy1;
    s32 uv1;
    u8 pad1C[4];
    s32 xy2;
    u16 uv2;
    u8 pad26[2];
    s32 rgb3;
    s32 xy3;
    u16 uv3;
} Prim;

extern s32 D_80056AE0;
extern s16 *D_80056AE8;
extern s32 *D_80056AEC;
extern Prim *D_80056B18;
extern MATRIX D_8005B430[];

void SetFarColor(s32, s32, s32);
void SetRotMatrix(MATRIX *);
void SetTransMatrix(MATRIX *);
void Gte_TransformVertices(s32, void *, void *, s16);
void NormalColorDpq3(SVECTOR *, SVECTOR *, SVECTOR *, CVECTOR *, s32, void *, void *, void *);
void NormalColorDpq(SVECTOR *, CVECTOR *, s32, void *);
void Gfx_AddPrimByDepth(s32, Prim *);

void Model_DrawMeshDepthCued(void *matrix, MeshRef *ref) {
    Prim *prim;
    s32 z;
    FaceGT3 *f3;
    FaceGT4 *f4;
    s32 dq;
    s32 i;
    MeshData *m;
    s32 *xy;
    s32 a, b, c;
    s32 p, q, r;
    s32 t0, t1, t2;

    SetFarColor(0, 0, 0);
    SetRotMatrix(D_8005B430);
    SetTransMatrix(D_8005B430);
    m = ref->mesh;
    D_80056AE8 = (s16 *)0x1F8002A8;
    D_80056AEC = (s32 *)0x1F800000;
    Gte_TransformVertices(m->vertices, (void *)0x1F800000, (void *)0x1F8002A8, ref->param);
    f3 = m->gt3;
    for (i = 0; i < m->countGT3; f3++, i++) {
        p = D_80056AE8[f3->v[0]] << D_80056AE0;
        q = D_80056AE8[f3->v[1]] << D_80056AE0;
        r = D_80056AE8[f3->v[2]] << D_80056AE0;
        z = p * 2;
        z += q;
        z += r;
        z >>= 1;
        z >>= 1;
        if (z > 0 && z < 0x927C0) {
            xy = D_80056AEC;
            prim = D_80056B18;
            D_80056B18 = (Prim *)((u8 *)prim + 0x28);
            *(u32 *)&prim->xy0 = xy[f3->v[0]];
            prim->xy1 = xy[f3->v[1]];
            prim->xy2 = xy[f3->v[2]];
            prim->uv0 = f3->uv0;
            prim->uv1 = f3->uv1;
            prim->uv2 = f3->uv2;
            if (z < 0x249F0) {
                dq = 0;
            } else {
                dq = (z - 0x249F0) >> 6;
            }
            NormalColorDpq3(&m->normals[f3->n[0]], &m->normals[f3->n[1]], &m->normals[f3->n[2]], f3->c, dq,
                            &prim->pad4, &prim->pad10, &prim->pad1C);
            prim->len = 9;
            prim->code = 0x34;
            Gfx_AddPrimByDepth(z, prim);
        }
    }
    f4 = m->gt4;
    for (i = 0; i < m->countGT4; f4++, i++) {
        a = D_80056AE8[f4->v[0]];
        b = D_80056AE8[f4->v[1]];
        c = D_80056AE8[f4->v[2]];
        /* the shift count is read three times and masked: combine drops the masks
           (SHIFT_COUNT_TRUNCATED) but the references remain, and the shift register wins v0 */
        t0 = D_80056AE0;
        t1 = D_80056AE0;
        t2 = D_80056AE0;
        z = (D_80056AE8[f4->v[3]] + (c + (b + a))) << ((t0 & 31) | (t1 & 32) | (t2 & 64));
        z >>= 1;
        z >>= 1;
        if (z > 0 && z < 0x927C0) {
            xy = D_80056AEC;
            prim = D_80056B18;
            D_80056B18 = (Prim *)((u8 *)prim + 0x34);
            *(u32 *)&prim->xy0 = xy[f4->v[0]];
            prim->xy1 = xy[f4->v[1]];
            prim->xy2 = xy[f4->v[2]];
            prim->xy3 = xy[f4->v[3]];
            prim->uv0 = f4->uv0;
            prim->uv1 = f4->uv1;
            prim->uv2 = f4->uv2;
            prim->uv3 = f4->uv3;
            if (z < 0x249F0) {
                dq = 0;
            } else {
                dq = (z - 0x249F0) >> 6;
            }
            NormalColorDpq3(&m->normals[f4->n[0]], &m->normals[f4->n[1]], &m->normals[f4->n[2]], f4->c, dq,
                            &prim->pad4, &prim->pad10, &prim->pad1C);
            NormalColorDpq(&m->normals[f4->n[3]], &f4->c[3], dq, &prim->rgb3);
            prim->len = 0xC;
            prim->code = 0x3C;
            Gfx_AddPrimByDepth(z, prim);
        }
    }
}
