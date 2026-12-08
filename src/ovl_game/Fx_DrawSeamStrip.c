#include "common.h"
/** Fx_DrawSeamStrip @ 0x80086CF8 (GAME.OVL) [confirmed]
 * Verified: like Fx_DrawSeamDoubleStrip but a single strip per segment, along normals poly[2], POLY_GT4 0x3C|2
 * (0x3E) tag 0xC, GTE (rtps) for projections, same UVs 0x8011DF20..2C and colors +0x50[i]/black; param_2!=0 adds
 * a jitter Math_RandRange(-100,100) to the width; at the end draws the strips of the two cursors (offsets +4 and
 * +0x28, indices [0xb] and width [0xe]) if not all widths are yet non-zero. Called by Debris_DrawChunk (jitter
 * only in state 2)
 */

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
    SVECTOR *dir;
} DebrisMesh;
typedef struct {
    u8 pad00[0x4];
    SVECTOR posA;
    u8 pad0C[0x10 - 0xC];
    DebrisMesh *mesh;
    u8 pad14[0x1A - 0x14];
    s16 idxA;
    u8 pad1C[0x20 - 0x1C];
    s16 amountA;
    u8 pad22[0x28 - 0x22];
    SVECTOR posB;
    u8 pad30[0x3E - 0x30];
    s16 idxB;
    u8 pad40[0x44 - 0x40];
    s16 amountB;
    u8 pad46[0x4C - 0x46];
    s16 *amount;
    u32 *color;
} DebrisObj;
typedef union { s32 w; s32 pad[2]; } Sxy;

extern s32 Math_RandRange(s32 lo, s32 hi);
extern void Gfx_AddPrimByDepth(s32 depth, void *prim);
extern PolyGT4 *D_80056B18;
extern s32 D_80056AE0;
extern u32 D_8011DF20[4];

void Fx_DrawSeamStrip(DebrisObj *obj, s32 jitter) {
    SVECTOR v[2];
    Sxy sxy[4];
    s32 flag;
    s32 otz;
    DebrisMesh *m;
    SVECTOR *a;
    SVECTOR *n;
    s32 k;
    s32 i;
    s32 j;
    s32 r;
    s32 cnt;
    s16 amt;

    cnt = 0;
    r = 0;
    if (jitter) {
        r = Math_RandRange(-100, 100);
    }
    m = obj->mesh;
    for (i = 0; i < m->count; i++) {
        amt = obj->amount[i];
        if (amt != 0) {
            cnt++; k = 0;
        }
        j = i + 1;
        if (j >= m->count) {
            k = j = 0;
        }
        if (amt == 0 || obj->amount[j] == 0) {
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
        n = &m->dir[i];
        k = obj->amount[i] + r;
        v[0].vx = a->vx + ((n->vx * k) >> 12);
        v[0].vy = a->vy + ((n->vy * k) >> 12);
        v[0].vz = a->vz + ((n->vz * k) >> 12);
        a = &m->verts[j];
        gte_ldv0(a);
        gte_rtps();
        gte_stsxy(&sxy[1]);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        n = &m->dir[j];
        k = obj->amount[j] + r;
        v[1].vx = a->vx + ((n->vx * k) >> 12);
        v[1].vy = a->vy + ((n->vy * k) >> 12);
        v[1].vz = a->vz + ((n->vz * k) >> 12);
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
    if (cnt == m->count) {
        return;
    }

    i = obj->idxA;
    a = &obj->posA;
    k = obj->amountA;
    gte_ldv0(a);
    gte_rtps();
    gte_stsxy(&sxy[0]);
    gte_stdp(&flag);
    gte_stflg(&flag);
    gte_stszotz(&otz);
    if (otz > 0) {
        n = &m->dir[i];
        v[0].vx = obj->posA.vx + ((n->vx * k) >> 12);
        v[0].vy = obj->posA.vy + ((n->vy * k) >> 12);
        v[0].vz = obj->posA.vz + ((n->vz * k) >> 12);
        a = &m->verts[i];
        gte_ldv0(a);
        gte_rtps();
        gte_stsxy(&sxy[1]);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        n = &m->dir[i];
        v[1].vx = a->vx + ((n->vx * obj->amount[i]) >> 12);
        v[1].vy = a->vy + ((n->vy * obj->amount[i]) >> 12);
        v[1].vz = a->vz + ((n->vz * obj->amount[i]) >> 12);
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

    i = obj->idxB;
    a = &obj->posB;
    k = obj->amountB;
    gte_ldv0(a);
    gte_rtps();
    gte_stsxy(&sxy[0]);
    gte_stdp(&flag);
    gte_stflg(&flag);
    gte_stszotz(&otz);
    if (otz > 0) {
        n = &m->dir[i];
        v[0].vx = obj->posB.vx + ((n->vx * k) >> 12);
        v[0].vy = obj->posB.vy + ((n->vy * k) >> 12);
        v[0].vz = obj->posB.vz + ((n->vz * k) >> 12);
        a = &m->verts[i];
        gte_ldv0(a);
        gte_rtps();
        gte_stsxy(&sxy[1]);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        n = &m->dir[i];
        v[1].vx = a->vx + ((n->vx * obj->amount[i]) >> 12);
        v[1].vy = a->vy + ((n->vy * obj->amount[i]) >> 12);
        v[1].vz = a->vz + ((n->vz * obj->amount[i]) >> 12);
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
