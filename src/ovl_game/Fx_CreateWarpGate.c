#include "common.h"
/** Fx_CreateWarpGate @ 0x800F85C8 (GAME.OVL) [confirmed]
 * Creates an effect object (callbacks 0x800F8E14/0x800F9640/0x800F9794) and loads with Res_Load and Tim_Upload
 * GRAPHICS\WARPGATE.TIM (resource 302), with a vortex mesh built with rsin/rcos.
 */

typedef struct {
    s32 v[16];
} WarpTable;

typedef struct {
    s32 a[16];                  /* 0x00 */
    s32 b[16];                  /* 0x40 */
    s32 c[16];                  /* 0x80 */
    s32 f0;                     /* 0xC0 */
    s32 f1;                     /* 0xC4 */
    s32 f2;                     /* 0xC8 */
    s16 g0;                     /* 0xCC */
    s16 g1;                     /* 0xCE */
} WarpState;

typedef struct {
    s16 a;
    s16 b;
    u8 pad[16];
} WarpEntry;

typedef struct {
    u8 pad0[6];
    u16 w6;
    u16 w8;
    u8 b0A;
    u8 padB;
    s16 wC;
    s16 wE;
} TimHeader;

typedef struct {
    s16 x, y, z, pad;
} WarpPoint;

typedef struct {
    u8 pad0[0x160];
    u16 f160;
    u8 pad162[2];
    s16 f164;
} WarpOwner;

typedef struct {
    u8 pad0[0x40];
    void *f40;
    u8 pad44[4];
    void *f48;
    void *f4C;
    u8 pad50[0xD0 - 0x50];
    void *fD0;
    s32 fD4;
} WarpObj;

extern WarpTable D_8006CE50;
typedef struct {
    u8 *polys;                  /* 0x000 */
    WarpPoint *grid;            /* 0x004 */
    WarpState *state;           /* 0x008 */
    u8 pad0C[0x10];
    WarpEntry ent[2];           /* 0x01C */
    u8 pad44[4];
    s32 f840, f844, f848;       /* 0x048 */
    u8 pad54[4];
    s16 f850, f852;             /* 0x058 */
    s16 f854, f856, f858, f85A, f85C, f85E;
    s32 f860, f864;             /* 0x068 */
    s16 f868, f86A, f86C, f86E, f870, f872;
} WarpGlobals;

extern WarpGlobals D_8011E7F8;
extern TimHeader *D_80056B28;
extern u16 D_80056B2C, D_80056B2E;
extern u32 D_80119658[];

extern WarpObj *Obj_Create(s32 a, s32 x, s32 y, s32 z, s32 b);
extern void *Mem_Alloc(s32 size);
extern void Mem_Free(void *p);
extern void *Res_Load(s32 id, s32 a, s32 b);
extern void Tim_Upload(void *data, TimHeader **out, s32 a, s32 b, s32 c, s32 d);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);
extern void Fx_UpdateWarpGate();
extern void Fx_DrawWarpGateOrbiters();
extern void Fx_FreeWarpGateBuffers();

void Fx_CreateWarpGate(s32 *pos, s32 unused, WarpOwner *owner)
{
    WarpTable tab = D_8006CE50;
    WarpObj *obj;
    void *res;
    s32 i, j, k;
    s32 angle, radius;
    s32 height;
    s32 limit;
    s32 *pa, *pb;
    s32 ia, ib;
    u8 *poly;
    s32 off;

    obj = Obj_Create(0, pos[0], pos[1], pos[2], 1);
    obj->f48 = Fx_UpdateWarpGate;
    obj->f40 = Fx_DrawWarpGateOrbiters;
    obj->f4C = Fx_FreeWarpGateBuffers;
    obj->fD0 = owner;
    obj->fD4 = owner->f164;
    D_8011E7F8.f872 = 0;
    D_8011E7F8.f870 = 0x100;
    D_8011E7F8.f86E = -0x800;
    D_8011E7F8.f86C = -0x800;
    D_8011E7F8.f864 = 0x10000;
    D_8011E7F8.f860 = 0x10000;
    D_8011E7F8.f868 = 0x100;
    D_8011E7F8.polys = Mem_Alloc(0x6800);
    D_8011E7F8.grid = Mem_Alloc(0x800);
    D_8011E7F8.state = Mem_Alloc(0xD0);
    D_8011E7F8.f86A = 0x56;
    D_8011E7F8.state->g0 = 0;
    D_8011E7F8.state->g1 = 1;
    D_8011E7F8.state->f0 = 0x1E00;
    D_8011E7F8.state->f1 = 0x1E00;
    D_8011E7F8.state->f2 = 0x40;
    D_8011E7F8.f852 = 3;
    D_8011E7F8.f850 = owner->f160;
    angle = 0;
    for (k = 0; k < D_8011E7F8.f852; k++) {
        D_8011E7F8.ent[k].b = 0;
        D_8011E7F8.ent[k].a = angle;
        angle += 0x1000 / D_8011E7F8.f852;
    }
    D_8011E7F8.f840 = 0;
    D_8011E7F8.f844 = -0xC80;
    D_8011E7F8.f848 = 0;
    for (k = 0; k < 16; k++) {
        D_8011E7F8.state->a[k] = 0;
        D_8011E7F8.state->b[k] = tab.v[k];
        D_8011E7F8.state->c[k] = tab.v[k] * (D_8011E7F8.state->f1 >> 8);
    }
    res = Res_Load(0x12E, 0, 0);
    Tim_Upload(res, &D_80056B28, 1, 1, 0, 0);
    Mem_Free(res);
    D_8011E7F8.f854 = D_80056B28->w8;
    D_8011E7F8.f856 = D_80056B28->b0A;
    D_8011E7F8.f858 = D_80056B28->wC;
    D_8011E7F8.f85A = D_80056B28->wE;
    D_8011E7F8.f85C = D_80056B28->w6 | 0x20;
    D_8011E7F8.f85E = (D_80056B2E << 6) | ((D_80056B2C >> 4) & 0x3F);
    limit = (s16)D_80056B28->wC;
    angle = 0;
    for (i = 0; i < 16; i++) {
        radius = 0;
        for (j = 0, off = i << 7; j < 16; j++, off += 8) {
            ((WarpPoint *)((u8 *)D_8011E7F8.grid + off))->x = (radius * rsin(angle)) >> 12;
            ((WarpPoint *)((u8 *)D_8011E7F8.grid + off))->y = (radius * rcos(angle)) >> 12;
            ((WarpPoint *)((u8 *)D_8011E7F8.grid + off))->z = 0;
            radius += 200;
        }
        angle += 0x100;
    }
    for (k = 0; k < 2; k++) {
        for (i = 0; i < 16; i++) {
            ia = 0;
            ib = 1;
            for (j = 0; j < 15; j++) {
                s32 x0, y0, x1, y1, x2, y2, x3, y3;
                s32 i1 = (i + 1) & 15;
                poly = D_8011E7F8.polys + k * 0x3400 + i * 0x340 + j * 0x34;
                x0 = ((WarpPoint *)((u8 *)D_8011E7F8.grid + ((j << 3) + (i << 7))))->x;
                x0 = (x0 + 0xC80) >> 1;
                x0 = (x0 * limit) / 3200;
                y0 = ((WarpPoint *)((u8 *)D_8011E7F8.grid + ((j << 3) + (i << 7))))->y;
                y0 = (y0 + 0xC80) >> 1;
                y0 = (y0 * limit) / 3200;
                x1 = ((WarpPoint *)((u8 *)D_8011E7F8.grid + ((j << 3) + (i1 << 7))))->x;
                x1 = (x1 + 0xC80) >> 1;
                x1 = (x1 * limit) / 3200;
                y1 = ((WarpPoint *)((u8 *)D_8011E7F8.grid + ((j << 3) + (i1 << 7))))->y;
                y1 = (y1 + 0xC80) >> 1;
                y1 = (y1 * limit) / 3200;
                x2 = ((WarpPoint *)((u8 *)D_8011E7F8.grid + (((j + 1) << 3) + (i << 7))))->x;
                x2 = (x2 + 0xC80) >> 1;
                x2 = (x2 * limit) / 3200;
                y2 = ((WarpPoint *)((u8 *)D_8011E7F8.grid + (((j + 1) << 3) + (i << 7))))->y;
                y2 = (y2 + 0xC80) >> 1;
                y2 = (y2 * limit) / 3200;
                x3 = ((WarpPoint *)((u8 *)D_8011E7F8.grid + (((j + 1) << 3) + (i1 << 7))))->x;
                x3 = (x3 + 0xC80) >> 1;
                x3 = (x3 * limit) / 3200;
                y3 = ((WarpPoint *)((u8 *)D_8011E7F8.grid + (((j + 1) << 3) + (i1 << 7))))->y;
                y3 = (y3 + 0xC80) >> 1;
                y3 = (y3 * limit) / 3200;
                if (x0 > limit - 1) x0 = limit - 1;
                if (y0 > limit - 1) y0 = limit - 1;
                if (x1 > limit - 1) x1 = limit - 1;
                if (y1 > limit - 1) y1 = limit - 1;
                if (x2 > limit - 1) x2 = limit - 1;
                if (y2 > limit - 1) y2 = limit - 1;
                if (x3 > limit - 1) x3 = limit - 1;
                if (y3 > limit - 1) y3 = limit - 1;
                poly[0xC] = D_8011E7F8.f854 + x0;
                poly[0xD] = D_8011E7F8.f856 + y0;
                poly[0x18] = D_8011E7F8.f854 + x1;
                poly[0x19] = D_8011E7F8.f856 + y1;
                poly[0x24] = D_8011E7F8.f854 + x2;
                poly[0x25] = D_8011E7F8.f856 + y2;
                poly[0x30] = D_8011E7F8.f854 + x3;
                poly[0x31] = D_8011E7F8.f856 + y3;
                *(u16 *)(poly + 0xE) = D_8011E7F8.f85E;
                *(u16 *)(poly + 0x1A) = D_8011E7F8.f85C;
                *(u32 *)(poly + 4) = D_80119658[ia];
                *(u32 *)(poly + 0x10) = D_80119658[ia];
                *(u32 *)(poly + 0x1C) = D_80119658[ib];
                *(u32 *)(poly + 0x28) = D_80119658[ib];
                if (ia < 15) {
                    ia++;
                    i1 = 0;
                }
                if (ib < 15) {
                    ib++;
                    i1 = 0;
                }
                poly[3] = 0xC;
                poly[7] = 0x3E;
            }
        }
    }
}
