#include "common.h"
/** StarMap_DrawRegionFill @ 0x8008B5CC (FRONTEND.OVL) [confirmed]
 * Adds flat quads (codes 0x28/0x2A) to the OT for each face of the region, with a semi-transparent DR_MODE if
 * param_4==2
 */

typedef struct {
    u16 x, y;
} Vert2;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    u16 x0, y0;
    u16 x1, y1;
    u16 x2, y2;
    u16 x3, y3;
} PolyF4;

typedef struct {
    u32 tag;
    u32 code[2];
} DrawMode;

typedef struct {
    s16 idx[4];
    u8 pad[0x14];
} RegionQuad;

typedef struct {
    u8 pad0[0x12];
    s16 quadCount;
    u8 pad14[0xC];
    RegionQuad *quads;
} Region;

s32 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
void SetDrawMode(void *p, s32 dfe, s32 dtd, s32 tpage, void *tw);
void AddPrim(void *ot, void *p);
extern s32 D_800569B0;
extern void *D_80056B18;
extern u8 *D_80056B1C;

void StarMap_DrawRegionFill(Vert2 *verts, Region *region, u32 color, s32 mode) {
    PolyF4 *prim;
    RegionQuad *quad;
    DrawMode *dm;
    s32 i;
    s32 i0, i1, i2, i3;

    if (mode == 2) {
        dm = D_80056B18;
        SetDrawMode(dm, 1, D_800569B0, GetTPage(0, 1, 0, 0) & 0xFFFF, 0);
        AddPrim(D_80056B1C + 0xC80, dm);
        dm++;
        D_80056B18 = dm;
    }
    for (i = 0; i < region->quadCount; i++) {
        quad = (RegionQuad *)(i * sizeof(RegionQuad) + (u32)region->quads);
        prim = D_80056B18;
        i0 = quad->idx[0];
        i1 = quad->idx[1];
        i2 = quad->idx[2];
        i3 = quad->idx[3];
        prim->x0 = verts[i0].x;
        prim->y0 = verts[i0].y;
        prim->x1 = verts[i1].x;
        prim->y1 = verts[i1].y;
        prim->x2 = verts[i2].x;
        prim->y2 = verts[i2].y;
        prim->x3 = verts[i3].x;
        prim->y3 = verts[i3].y;
        D_80056B18 = prim + 1;
        ((u8 *)prim)[3] = 5;
        *(u32 *)&prim->r0 = color;
        prim->code = 0x28;
        if (mode != 0) {
            prim->code = 0x2A;
        }
        AddPrim(D_80056B1C + 0xC80, prim);
    }
    if (mode == 2) {
        dm = D_80056B18;
        SetDrawMode(dm, 1, D_800569B0, GetTPage(0, 2, 0, 0) & 0xFFFF, 0);
        AddPrim(D_80056B1C + 0xC80, dm);
        dm++;
        D_80056B18 = dm;
    }
}
