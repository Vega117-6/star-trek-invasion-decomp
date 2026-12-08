#include "common.h"
/** Fx_CreateWormhole @ 0x800F7224 (GAME.OVL) [confirmed]
 * Creates an effect object (callback 0x800F7CF8/0x800F7CC0), loads with Res_Load and Tim_Upload
 * GRAPHICS\WORMHOLE.TIM (resource 300) or RIFTHOLE.TIM (301, type 5) and builds a 16x16 tunnel mesh with
 * rsin/rcos in two buffers of 0x6800 and 0x800 bytes.
 */

typedef struct {
    s16 x, y, z, pad;
} RingPoint;

typedef struct {
    u8 *prims;              /* 0x00 */
    RingPoint (*ring)[16];  /* 0x04 */
    s32 dir[3];             /* 0x08 */
    s32 pad14;              /* 0x14 */
    s32 mat[8];             /* 0x18 */
    s16 u0;                 /* 0x38 */
    s16 v0;                 /* 0x3A */
    s16 w;                  /* 0x3C */
    s16 h;                  /* 0x3E */
    u16 tpage;              /* 0x40 */
    u16 clut;               /* 0x42 */
    s16 unk44;              /* 0x44 */
    s16 unk46;              /* 0x46 */
    s16 unk48;              /* 0x48 */
    s16 unk4A;              /* 0x4A */
    s16 unk4C;              /* 0x4C */
    s16 unk4E;              /* 0x4E */
    s16 unk50;              /* 0x50 */
    s16 type;               /* 0x52 */
    s16 scale;              /* 0x54 */
    s16 unk56;              /* 0x56 */
    u8 pad58[0xC];
    s32 unk64;              /* 0x64 */
    s16 unk68;              /* 0x68 */
    s16 unk6A;              /* 0x6A */
    s16 unk6C;              /* 0x6C */
    s16 unk6E;              /* 0x6E */
    s16 unk70;              /* 0x70 */
    s16 unk72;              /* 0x72 */
    s16 unk74;              /* 0x74 */
} Wormhole;

typedef struct {
    u8 pad0[6];
    u16 tpage;              /* 0x06 */
    u16 u;                  /* 0x08 */
    u8 v;                   /* 0x0A */
    u8 pad0B;
    s16 w;                  /* 0x0C */
    s16 h;                  /* 0x0E */
} TimInfo;

typedef struct {
    TimInfo *info;
    u16 cx;
    u16 cy;
} TimDesc;

typedef struct {
    u8 pad0[8];
    s32 x, y, z;            /* 0x08 */
    s32 x2, y2, z2;         /* 0x14 */
} Obj;

typedef struct SrcObj {
    u8 pad0[8];
    s32 x, y, z;            /* 0x08 */
    u8 pad14[8];
    Obj *parent;            /* 0x1C */
} SrcObj;

typedef struct {
    u8 pad0[0x48];
    void *draw;             /* 0x48 */
    void *update;           /* 0x4C */
} FxObj;

extern Wormhole D_8011E878;
extern TimDesc D_80056B28;
extern Obj *g_CurrentCamera;
extern s32 D_80119658[][16];

void func_800F7CF8();
void func_800F7CC0();
FxObj *Obj_Create(s32, s32, s32, s32, s32);
void *Mem_Alloc(s32);
void Mem_Free(void *);
void *Res_Load(s32, s32, s32);
void Tim_Upload(void *, TimDesc *, s32, s32, s32, s32);
void Math_NormalizeVector(s32 *in, s32 *out);
void Math_LookAtMatrix(s32 *a, s32 *b, void *out);
s32 rsin(s32);
s32 rcos(s32);

#define SWAP(a, b) { a ^= b; b ^= a; a ^= b; }

void Fx_CreateWormhole(SrcObj *src, s32 type, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 scale, s32 arg7)
{
    s32 pos[4];
    s32 fwd[4];
    s32 up[4];
    FxObj *obj;
    void *res;
    s32 i, j, k;
    s32 angle, radius, z, dz, ddz;
    s32 size, max;
    s32 a, b;
    s32 inc;
    s32 o2, i2;
    TimInfo *info;
    s32 clut;
    u16 cy;
    u8 *prims;
    s32 x0, y0, x1, y1, x2, y2, x3, y3;
    s32 buf;
    s32 id;
    s32 dead;
    s32 off;
    s32 rows, cols;

    obj = Obj_Create(0, 0, 0, 0, 1);
    obj->draw = func_800F7CF8;
    obj->update = func_800F7CC0;
    D_8011E878.unk4C = 1;
    D_8011E878.unk70 = 0x100;
    D_8011E878.unk6E = 0x100;
    D_8011E878.unk6C = 0x100;
    D_8011E878.unk72 = 1;
    D_8011E878.unk74 = 1;
    D_8011E878.unk6A = 0;
    D_8011E878.unk64 = 0;
    D_8011E878.unk4A = 0xC0F;
    D_8011E878.unk56 = arg7;
    if (src != NULL) {
        if (src->parent != NULL) {
            pos[0] = src->parent->x2;
            pos[1] = src->parent->y2;
            pos[2] = src->parent->z2;
        } else {
            pos[0] = src->x;
            pos[1] = src->y;
            pos[2] = src->z;
        }
        pos[0] -= g_CurrentCamera->x;
        pos[1] -= g_CurrentCamera->y;
        pos[2] -= g_CurrentCamera->z;
        D_8011E878.type = type;
        D_8011E878.unk4E = arg2;
        D_8011E878.unk44 = arg3;
        D_8011E878.unk46 = arg4;
        D_8011E878.unk48 = arg5;
        D_8011E878.scale = scale;
    } else {
        pos[0] = -300;
        pos[1] = 100;
        pos[2] = 0x400;
        D_8011E878.unk44 = -130;
        D_8011E878.unk46 = -173;
        D_8011E878.type = 1;
        D_8011E878.unk4E = 1;
        D_8011E878.scale = 750;
    }
    D_8011E878.prims = Mem_Alloc(0x6800);
    D_8011E878.ring = Mem_Alloc(0x800);
    D_8011E878.unk50 = 0x56;
    Math_NormalizeVector(pos, D_8011E878.dir);
    fwd[0] = -D_8011E878.dir[0];
    fwd[1] = -D_8011E878.dir[1];
    fwd[2] = -D_8011E878.dir[2];
    up[0] = fwd[2];
    up[1] = fwd[0];
    up[2] = fwd[1];
    Math_LookAtMatrix(fwd, up, D_8011E878.mat);
    D_8011E878.dir[0] = (D_8011E878.dir[0] * 0x6DB) >> 12;
    D_8011E878.dir[1] = (D_8011E878.dir[1] * 0x6DB) >> 12;
    D_8011E878.dir[2] = (D_8011E878.dir[2] * 0x6DB) >> 12;

    if (type == 5) {
        res = Res_Load(0x12D, 0, 0);
    } else {
        res = Res_Load(0x12C, 0, 0);
    }
    Tim_Upload(res, &D_80056B28, 1, 1, 1, 0);
    Mem_Free(res);
    D_8011E878.u0 = D_80056B28.info->u;
    D_8011E878.v0 = D_80056B28.info->v;
    D_8011E878.w = D_80056B28.info->w;
    D_8011E878.h = D_80056B28.info->h;
    D_8011E878.tpage = D_80056B28.info->tpage | 0x20;
    D_8011E878.clut = (D_80056B28.cy << 6) | ((D_80056B28.cx >> 4) & 0x3F);
    size = D_80056B28.info->w;
    z = 0;
    dz = 200;
    ddz = 12;
    radius = 10;
    for (i = 0; i < 16; i++) {
        angle = 0;
        for (j = 0, off = i << 7; j < 16; j++) {
            ((RingPoint *)((u8 *)D_8011E878.ring + off))->x = (radius * rsin(angle)) >> 12;
            ((RingPoint *)((u8 *)D_8011E878.ring + off))->y = (radius * rcos(angle)) >> 12;
            angle += 0x100;
            ((RingPoint *)((u8 *)D_8011E878.ring + off))->z = z;
            off += 8;
        }
        radius += D_8011E878.scale / 16;
        z += dz;
        dz -= ddz;
        if (dz < 0) {
            dz = 0;
        } else {
            ddz += 3;
        }
    }
    max = size - 1;
    rows = 15;
    cols = 16;
    inc = 1;
    for (buf = 0; buf < 2; buf++) {
        prims = D_8011E878.prims + buf * 0x3400;
        for (j = 0; j < rows; j++) {
            a = 0;
            b = 1;
            for (i = 0; i < cols; i++) {
                x0 = ((RingPoint *)((u8 *)D_8011E878.ring + (((i) << 3) + ((j) << 7))))->x;
                x0 = size * x0 / D_8011E878.scale;
                y0 = ((RingPoint *)((u8 *)D_8011E878.ring + (((i) << 3) + ((j) << 7))))->y;
                y0 = size * y0 / D_8011E878.scale;
                x1 = ((RingPoint *)((u8 *)D_8011E878.ring + ((((i + 1) & 15) << 3) + ((j) << 7))))->x;
                x1 = size * x1 / D_8011E878.scale;
                y1 = ((RingPoint *)((u8 *)D_8011E878.ring + ((((i + 1) & 15) << 3) + ((j) << 7))))->y;
                y1 = size * y1 / D_8011E878.scale;
                x2 = ((RingPoint *)((u8 *)D_8011E878.ring + (((i) << 3) + ((j + 1) << 7))))->x;
                x2 = size * x2 / D_8011E878.scale;
                y2 = ((RingPoint *)((u8 *)D_8011E878.ring + (((i) << 3) + ((j + 1) << 7))))->y;
                y2 = size * y2 / D_8011E878.scale;
                x3 = ((RingPoint *)((u8 *)D_8011E878.ring + ((((i + 1) & 15) << 3) + ((j + 1) << 7))))->x;
                x3 = size * x3 / D_8011E878.scale;
                y3 = ((RingPoint *)((u8 *)D_8011E878.ring + ((((i + 1) & 15) << 3) + ((j + 1) << 7))))->y;
                y3 = size * y3 / D_8011E878.scale;
                if (i < 4) {
                    x0 = size - x0;
                    y0 = size - y0;
                    x1 = size - x1;
                    y1 = size - y1;
                    x2 = size - x2;
                    y2 = size - y2;
                    x3 = size - x3;
                    y3 = size - y3;
                } else if (i < 8) {
                    y0 += size; SWAP(x0, y0); y0 = size - y0;
                    y1 += size; SWAP(x1, y1); y1 = size - y1;
                    y2 += size; SWAP(x2, y2); y2 = size - y2;
                    y3 += size; SWAP(x3, y3); y3 = size - y3;
                } else if (i < 12) {
                    x0 += size;
                    y0 += size;
                    x1 += size;
                    y1 += size;
                    x2 += size;
                    y2 += size;
                    x3 += size;
                    y3 += size;
                } else {
                    x0 += size; SWAP(x0, y0); x0 = size - x0;
                    x1 += size; SWAP(x1, y1); x1 = size - x1;
                    x2 += size; SWAP(x2, y2); x2 = size - x2;
                    x3 += size; SWAP(x3, y3); x3 = size - x3;
                }
                if (x0 > max) x0 = max;
                if (y0 > max) y0 = max;
                if (x1 > max) x1 = max;
                if (y1 > max) y1 = max;
                if (x2 > max) x2 = max;
                if (y2 > max) y2 = max;
                if (x3 > max) x3 = max;
                if (y3 > max) y3 = max;
                prims[0xC] = *(u8 *)&D_8011E878.u0 + x0;
                prims[0xD] = *(u8 *)&D_8011E878.v0 + y0;
                prims[0x18] = *(u8 *)&D_8011E878.u0 + x1;
                prims[0x19] = *(u8 *)&D_8011E878.v0 + y1;
                prims[0x24] = *(u8 *)&D_8011E878.u0 + x2;
                prims[0x25] = *(u8 *)&D_8011E878.v0 + y2;
                prims[0x30] = *(u8 *)&D_8011E878.u0 + x3;
                prims[0x31] = *(u8 *)&D_8011E878.v0 + y3;
                *(u16 *)(prims + 0xE) = D_8011E878.clut;
                *(u16 *)(prims + 0x1A) = D_8011E878.tpage;
                *(s32 *)(prims + 0x4) = D_80119658[D_8011E878.type][j];
                *(s32 *)(prims + 0x10) = D_80119658[D_8011E878.type][j];
                *(s32 *)(prims + 0x1C) = D_80119658[D_8011E878.type][j + 1];
                *(s32 *)(prims + 0x28) = D_80119658[D_8011E878.type][j + 1];
                if (a < 15) a += inc;
                if (b < 15) b += inc;
                prims[3] = 12;
                prims[7] = 0x3C;
                prims += 0x34;
            }
        }
    }
}
