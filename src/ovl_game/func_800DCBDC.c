/** Fx_DrawAttachedGlow @ 0x800DCBDC (GAME.OVL) [confirmed]
 * Fan-shaped glow attached to an object: param_1 is a beam (Beam_UpdatePlayerType1 800ec2a4, only caller);
 * position = matrix param_1+0x18 applied to offset +0x1c plus owner position (+0x14, or +0x20 if flag
 * 0x20000/0x40000 with DAT_8005b5d0/b680). Cam_ObjectViewMatrixNear, 5 points projected with 2 RotTransPers3
 * (GTE, SVECTOR table g80118838..58). Emits 4 semi-transparent POLY_GT3 (color word 0x36808080, 0x36a0a0a0 on
 * odd frames of DAT_800569bc; len 0x9000000=9 words) fanning around point A with black outer vertices (color 0);
 * UV from sprite g8011df00 (atlas+0x1140) +/-10 with bytes +0xb4..0xb9 of the beam. Average depth of the points.
 * Correction to the previous note: these are GT3 triangles, not quads.
 */
#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef union { u16 w; struct { u8 u, v; } b; s32 pad[2]; } UV;
typedef struct {
    u32 tag; u32 rgb0; s32 xy0; u16 uv0, clut; u32 rgb1; s32 xy1; u16 uv1, tpage; u32 rgb2; s32 xy2; u16 uv2, pad;
} PolyGT3;
typedef struct {
    u8 pad00[0x14]; u8 *parent; MATRIX *mat; VECTOR offset; u8 pad2C[0x6C]; s32 depthBias; u8 pad9C[0x18]; u8 uv[6];
} Glow;
#define W(p, T, o) (*(T *)((u8 *)(p) + (o)))
extern void ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *out);
extern s32 Cam_ObjectViewMatrixNear(VECTOR *pos, MATRIX *mat, MATRIX *out);
extern void Gfx_AddPrimByDepthLen(s32 depth, void *prim, s32 len);
extern s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);
extern s32 g_FrameCounter;
extern PolyGT3 *D_80056B18;
extern s16 D_8005B5D0;
extern s16 D_8005B680;
extern s16 D_8011883C[];
extern u8 D_8011DF00; extern u8 D_8011DF01; extern u16 D_8011DF02; extern u8 D_8011DF04;
extern u8 D_8011DF05; extern u16 D_8011DF06; extern u8 D_8011DF08; extern u8 D_8011DF09;

void Fx_DrawAttachedGlow(Glow *obj) {
    VECTOR pos;
    MATRIX m;
    s32 sxy[5];
    UV uv0;
    UV uv1;
    UV uv2;
    s32 dummy;
    u8 *parent;
    MATRIX *mat;
    s32 color;
    s32 shift;
    s32 z;
    s32 z2;
    u32 flags;
    PolyGT3 *p;
    VECTOR *off;

    color = 0x36808080;
    parent = obj->parent;
    mat = obj->mat;
    off = &obj->offset;
    if (g_FrameCounter & 1) {
        color = 0x36A0A0A0;
        z = 0;
    }
    ApplyMatrixLV(mat, off, &pos);
    flags = *(u32 *)(obj->parent + 0xFC);
    if (((flags & 0x20000) && D_8005B5D0 == 0) || ((flags & 0x40000) && D_8005B680 == 0)) {
        pos.vx += *(s32 *)(parent + 0x20);
        pos.vy += *(s32 *)(parent + 0x24);
        pos.vz += *(s32 *)(parent + 0x28);
    } else {
        pos.vx += *(s32 *)(parent + 0x14);
        pos.vy += *(s32 *)(parent + 0x18);
        pos.vz += *(s32 *)(parent + 0x1C);
    }
    D_8011883C[0] = obj->depthBias;
    shift = Cam_ObjectViewMatrixNear(&pos, mat, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    z = RotTransPers3((SVECTOR *)&D_8011883C[2], (SVECTOR *)&D_8011883C[6], (SVECTOR *)&D_8011883C[-2],
                      &sxy[1], &sxy[2], &sxy[0], &dummy, &dummy) << (shift + 1);
    z2 = RotTransPers3((SVECTOR *)&D_8011883C[10], (SVECTOR *)&D_8011883C[14], (SVECTOR *)&D_8011883C[14],
                       &sxy[3], &sxy[4], &sxy[4], &dummy, &dummy) << (shift + 1);
    if (z > 0) {
        if (z2 > 0) {
        z += z2;
        uv0.b.u = (u8)(D_8011DF00 + 10) + obj->uv[0];
        uv0.b.v = (u8)(D_8011DF01 + 10) + obj->uv[1];
        uv1.b.u = (u8)(D_8011DF04 - 10) + obj->uv[2];
        uv1.b.v = (u8)(D_8011DF05 + 10) + obj->uv[3];
        uv2.b.u = (u8)(D_8011DF08 + 10) + obj->uv[4];
        uv2.b.v = (u8)(D_8011DF09 - 10) + obj->uv[5];

        p = D_80056B18;
        W(p, s32, 0x8) = sxy[0];
        W(p, s32, 0x14) = sxy[1];
        W(p, s32, 0x20) = sxy[2];
        W(p, u32, 0x4) = color;
        W(p, u32, 0x10) = 0;
        W(p, u32, 0x1C) = 0;
        W(p, u16, 0xE) = D_8011DF02;
        p->tpage = D_8011DF06;
        W(p, u16, 0xC) = *(u16 *)&uv0;
        W(p, u16, 0x18) = *(u16 *)&uv1;
        W(p, u16, 0x24) = *(u16 *)&uv2;
        Gfx_AddPrimByDepthLen(z, p, 0x09000000);

        p = ++D_80056B18;
        W(p, s32, 0x8) = sxy[0];
        W(p, s32, 0x14) = sxy[2];
        W(p, s32, 0x20) = sxy[4];
        W(p, u32, 0x4) = color;
        W(p, u32, 0x10) = 0;
        W(p, u32, 0x1C) = 0;
        W(p, u16, 0xE) = D_8011DF02;
        p->tpage = D_8011DF06;
        W(p, u16, 0xC) = *(u16 *)&uv0;
        W(p, u16, 0x18) = *(u16 *)&uv2;
        W(p, u16, 0x24) = *(u16 *)&uv1;
        Gfx_AddPrimByDepthLen(z, p, 0x09000000);

        p = ++D_80056B18;
        W(p, s32, 0x8) = sxy[0];
        W(p, s32, 0x14) = sxy[4];
        W(p, s32, 0x20) = sxy[3];
        W(p, u32, 0x4) = color;
        W(p, u32, 0x10) = 0;
        W(p, u32, 0x1C) = 0;
        W(p, u16, 0xE) = D_8011DF02;
        p->tpage = D_8011DF06;
        W(p, u16, 0xC) = *(u16 *)&uv0;
        W(p, u16, 0x18) = *(u16 *)&uv1;
        W(p, u16, 0x24) = *(u16 *)&uv2;
        Gfx_AddPrimByDepthLen(z, p, 0x09000000);

        p = ++D_80056B18;
        W(p, s32, 0x8) = sxy[0];
        W(p, s32, 0x14) = sxy[3];
        W(p, s32, 0x20) = sxy[1];
        W(p, u32, 0x4) = color;
        W(p, u32, 0x10) = 0;
        W(p, u32, 0x1C) = 0;
        W(p, u16, 0xE) = D_8011DF02;
        p->tpage = D_8011DF06;
        W(p, u16, 0xC) = *(u16 *)&uv0;
        W(p, u16, 0x18) = *(u16 *)&uv2;
        W(p, u16, 0x24) = *(u16 *)&uv1;
        Gfx_AddPrimByDepthLen(z, p, 0x09000000);

        D_80056B18++;
        }
    }
}
