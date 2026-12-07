/** StarMap_DrawSphere @ 0x8008AC74 (FRONTEND.OVL) [confirmed]
 * Transforms the grid (0x8001D1D0) and adds textured quads to OT +0x3068 for the visible cells (mask 0x800AF0F0)
 */
#include "common.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
    s32 xy0;
    u32 rgb1;
    s32 xy1;
    u32 rgb2;
    s32 xy2;
    u32 rgb3;
    s32 xy3;
} PolyG4;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} PTag;

void MulMatrix0(void *a, void *b, void *c);
void SetRotMatrix(void *m);
void SetTransMatrix(void *m);
void Gte_TransformVertices(void *a, void *b, void *c, s32 n);
extern PolyG4 *D_80056B18;
extern u8 *D_80056B1C;
extern s32 D_80056B3C;
extern u8 D_80059AD8[];
extern u8 D_8005AB70[];
extern u8 D_8005B400[];
extern s32 D_8005B414;
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern u8 D_800ABF58[];
void StarMap_DrawSphere(void *mtx) {
    s32 rot[8];
    s16 *depth;
    PolyG4 *prim;
    PTag *ot;
    s8 *flag;
    u8 *colors;
    u8 *a, *b;
    s32 i, j, row;
    s32 offA, offB;
    u8 *verts;
    u8 *proj;

    MulMatrix0(D_8005B400, mtx, rot);
    D_8005B414 = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(rot);
    SetTransMatrix(D_8005B400);
    Gte_TransformVertices(D_800ABF58, D_80059AD8, D_8005AB70, 0x161);
    verts = D_80059AD8;
    proj = D_8005AB70;
    colors = D_800ABF58 + 0x2118;
    flag = (s8 *)(D_800ABF58 + 0x3198);
    row = 0;
    prim = D_80056B18;
    for (i = 0; i < 0x20; i++) {
        depth = (s16 *)(proj + (i << 6));
        for (j = 0; j < 0x20; j++) {
            if (D_80056B3C < *depth++ && *flag != 0) {
                offA = (j + row) * 4;
                offB = (((j + 1) & 0x1F) + row) * 4;
                a = verts + offA;
                b = verts + offB;
                prim->xy0 = *(s32 *)a;
                prim->xy1 = *(s32 *)b;
                prim->xy2 = *(s32 *)(a + 0x80);
                prim->xy3 = *(s32 *)(b + 0x80);
                a = colors + offA;
                b = colors + offB;
                *(u32 *)&prim->r0 = *(s32 *)a;
                prim->rgb1 = *(s32 *)b;
                prim->rgb2 = *(s32 *)(a + 0x80);
                *(s32 *)((u8 *)prim + 0x1C) = *(s32 *)(b + 0x80);
                prim->len = 8;
                prim->code = 0x38;
                ot = (PTag *)(D_80056B1C + 0x3068);
                prim->addr = ot->addr;
                ot->addr = (u32)prim;
                prim++;
            }
            flag++;
        }
        row += 0x20;
    }
    D_80056B18 = prim;
}
