/** Fx_DrawSeamDoubleStrip @ 0x80086630 (GAME.OVL) [confirmed]
 * Verified: for each segment (i,i+1 with wrap) of the polyline with non-zero widths +0x4C, projects with GTE
 * (ldv0/rtps/stsxy/stszotz) the vertex and draws TWO POLY_GT4 strips (code 0x3C|2 = 0x3E semi-transparent, tag
 * 0xC words, prim 0x34 bytes from DAT_80056b18) shifted along normals poly[3] and poly[4] by the width (shift
 * 12): vertices 0,1 = points on the line with color +0x50[i] (initial 0x88DD = RGB DD,88,00 orange), vertices
 * 2,3 = shifted points with color 0 (fade to black); UV/CLUT/TPage from the 4 words 0x8011DF20..2C; ordering
 * Gfx_AddPrimByDepth with z << (DAT_80056ae0+2). Skips if z<=0. Called by Debris_DrawChunk for states 0/1/2
 * unless DAT_80058dca==2
 */
#include "common.h"

typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct {
    u32 tag;
    u32 rgb0;
    s32 xy0;
    u32 uv0;
    u32 rgb1;
    s32 xy1;
    u32 uv1;
    u32 rgb2;
    s32 xy2;
    u32 uv2;
    u32 rgb3;
    s32 xy3;
    u32 uv3;
} PolyGT4;
typedef struct {
    s32 count;
    SVECTOR *verts;
    s32 pad8;
    SVECTOR *dirA;
    SVECTOR *dirB;
} SeamMesh;
typedef struct {
    u8 pad00[0x10];
    SeamMesh *mesh;
    u8 pad14[0x4C - 0x14];
    s16 *amount;
    u32 *color;
} SeamObj;
typedef union { s32 w; s32 pad[2]; } Sxy;

extern void Gfx_AddPrimByDepth(s32 depth, void *prim);
extern PolyGT4 *D_80056B18;
extern s32 D_80056AE0;
extern u32 D_8011DF20[4];

void Fx_DrawSeamDoubleStrip(SeamObj *obj) {
    SVECTOR v[2];
    Sxy sxy[4];
    s32 flag;
    s32 otz;
    SeamMesh *m = obj->mesh;
    SVECTOR *a;
    SVECTOR *b;
    SVECTOR *n;
    s32 k;
    s32 i;
    s32 j;

    for (i = 0; i < m->count; i++) {
        j = i + 1;
        if (j >= m->count) {
            k = j = 0;
        }
        if (obj->amount[i] == 0 || obj->amount[j] == 0) {
            continue;
        }
        a = &m->verts[i];
        gte_ldv0(a);
        gte_rtps();
        gte_stsxy(&sxy[0]);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        if (otz <= 0) {
            continue;
        }
        b = &m->verts[j];
        gte_ldv0(b);
        gte_rtps();
        gte_stsxy(&sxy[1]);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&otz);

        n = &m->dirA[i];
        k = obj->amount[i];
        v[0].vx = a->vx + ((n->vx * k) >> 12);
        v[0].vy = a->vy + ((n->vy * k) >> 12);
        v[0].vz = a->vz + ((n->vz * k) >> 12);
        n = &m->dirA[j];
        k = obj->amount[j];
        v[1].vx = b->vx + ((n->vx * k) >> 12);
        v[1].vy = b->vy + ((n->vy * k) >> 12);
        v[1].vz = b->vz + ((n->vz * k) >> 12);
        gte_ldv0(&v[0]);
        gte_rtps();
        gte_stsxy(&sxy[2]);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        gte_ldv0(&v[1]);
        gte_rtps();
        gte_stsxy(&sxy[3]);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        D_80056B18->xy0 = sxy[0].w;
        D_80056B18->xy1 = sxy[1].w;
        D_80056B18->xy2 = sxy[2].w;
        D_80056B18->xy3 = sxy[3].w;
        D_80056B18->rgb0 = obj->color[i];
        D_80056B18->rgb1 = obj->color[i];
        D_80056B18->rgb2 = 0;
        D_80056B18->rgb3 = 0;
        D_80056B18->uv0 = D_8011DF20[0];
        D_80056B18->uv1 = D_8011DF20[1];
        D_80056B18->uv2 = D_8011DF20[2];
        *(u32 *)((u8 *)D_80056B18 + 0x30) = D_8011DF20[3];
        ((u8 *)D_80056B18)[3] = 0xC;
        ((u8 *)D_80056B18)[7] = 0x3C;
        ((u8 *)D_80056B18)[7] |= 2;
        otz <<= D_80056AE0 + 2;
        Gfx_AddPrimByDepth(otz, D_80056B18);
        D_80056B18++;

        n = &m->dirB[i];
        k = obj->amount[i];
        v[0].vx = a->vx + ((n->vx * k) >> 12);
        v[0].vy = a->vy + ((n->vy * k) >> 12);
        v[0].vz = a->vz + ((n->vz * k) >> 12);
        n = &m->dirB[j];
        k = obj->amount[j];
        v[1].vx = b->vx + ((n->vx * k) >> 12);
        v[1].vy = b->vy + ((n->vy * k) >> 12);
        v[1].vz = b->vz + ((n->vz * k) >> 12);
        gte_ldv0(&v[0]);
        gte_rtps();
        gte_stsxy(&sxy[2]);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        gte_ldv0(&v[1]);
        gte_rtps();
        gte_stsxy(&sxy[3]);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        D_80056B18->xy0 = sxy[0].w;
        D_80056B18->xy1 = sxy[1].w;
        D_80056B18->xy2 = sxy[2].w;
        D_80056B18->xy3 = sxy[3].w;
        D_80056B18->rgb0 = obj->color[i];
        D_80056B18->rgb1 = obj->color[i];
        D_80056B18->rgb2 = 0;
        D_80056B18->rgb3 = 0;
        D_80056B18->uv0 = D_8011DF20[0];
        D_80056B18->uv1 = D_8011DF20[1];
        D_80056B18->uv2 = D_8011DF20[2];
        *(u32 *)((u8 *)D_80056B18 + 0x30) = D_8011DF20[3];
        ((u8 *)D_80056B18)[3] = 0xC;
        ((u8 *)D_80056B18)[7] = 0x3C;
        ((u8 *)D_80056B18)[7] |= 2;
        otz <<= D_80056AE0 + 2;
        Gfx_AddPrimByDepth(otz, D_80056B18);
        D_80056B18++;
    }
}
