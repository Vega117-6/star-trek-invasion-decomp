/** ShieldBubble_Draw @ 0x800DA6A4 (GAME.OVL) [confirmed]
 * 15x15 vertex grid (0xe1 = 225, GTE rtpt at 3) of an ellipsoid with semi-axes 0x8005c9d4+idx*100 for radius
 * Shield_GetParams+0x18 with rsin pulsation, semi-transparent quads with UVs animated by sin/cos of the counter
 * 800569bc (base 8011df00/df04/df08/df0c); in inside view (ship+0xfc & 0x60000) adds a ring on screen; only
 * caller ShieldBubble_UpdateDrawAll.
 */
#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;

typedef struct {
    u32 tag;
    u32 rgbc;
    s16 x0, y0;
    u8 u0, v0; u16 clut;
    s16 x1, y1;
    u8 u1, v1; u16 tpage;
    s16 x2, y2;
    u8 u2, v2; u16 pad2;
    s16 x3, y3;
    u8 u3, v3; u16 pad3;
} PolyFT4;

typedef struct {
    u32 tag;
    u32 c0;
    u32 xy0;
    u16 uv0, clut;
    u32 c1;
    u32 xy1;
    u16 uv1, tpage;
    u32 c2;
    u32 xy2;
    u16 uv2, pad2;
    u32 c3;
    u32 xy3;
    u16 uv3, pad3;
} PolyGT4W;

typedef struct {
    u32 tag;
    u32 c0;
    s16 x0, y0;
    u16 uv0, clut;
    u32 c1;
    s16 x1, y1;
    u16 uv1, tpage;
    u32 c2;
    s16 x2, y2;
    u16 uv2, pad2;
    u32 c3;
    s16 x3, y3;
    u16 uv3, pad3;
} PolyGT4H;

typedef struct {
    u32 tag;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
} LineG2;

typedef struct {
    u8 pad00[0x10];
    s16 type;
    u8 pad12[2];
    s32 *ofs;
    u8 pad18[0xC];
    s16 sx, sy, sz;
    u8 pad2A[0x64 - 0x2A];
} ModelInfo;

typedef struct {
    u8 pad00[0xD];
    s8 shift;
    u8 pad0E[6];
    s32 pos[3];
    s32 alt[3];
    u8 pad2C[0xFC - 0x2C];
    u32 flags;
    u8 pad100[0xC];
    MATRIX mat;
    u8 pad12C[0x160 - 0x12C];
    s16 model;
} Obj;

typedef struct {
    u8 pad00[0x18];
    s16 scale;
} ShieldParams;

typedef struct {
    u8 pad00[0x58];
    MATRIX mat;
    u8 pad78[0x98 - 0x78];
    s16 f98;
    u8 pad9A[0xA8 - 0x9A];
    u16 h;
} Camera;

typedef union { u32 w; u8 b[4]; } Col;
typedef union { u32 w; u8 b[4]; s32 pad[2]; } Col8;
typedef struct { Col line; Col poly; } ShieldColor;

extern void Math_SetIdentityMatrix(MATRIX *m);
extern void Gfx_AddPrimByDepthLen(s32 depth, void *prim, s32 len);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);
extern void ApplyMatrixLV(MATRIX *m, VECTOR *v0, VECTOR *v1);
extern s32 Cam_ObjectViewMatrix(VECTOR *pos, MATRIX *m, MATRIX *out);
extern ShieldParams *Shield_GetParams(Obj *obj);

extern s32 g_FrameCounter;
extern void *D_80056B18;
extern s32 *D_80056BF8;
extern s32 *D_80056BFC;
extern Camera *g_CurrentCamera;
extern s16 D_80058DCC;
extern s16 D_80058DCE;
extern u16 D_8005B5E0;
extern u16 D_8005B690;
extern u16 D_8005C368;
extern u16 D_8005C36C;
extern u16 D_8005C370;
extern ModelInfo D_8005C9B0[];
extern ShieldColor D_80066F18[];
extern SVECTOR D_80069040[];
extern Obj *g_PlayerShips;
extern Obj *D_80115ED8;
extern s16 D_8011C36C;
typedef struct { u8 u, v; u16 clut; } TexUV;
extern TexUV D_8011DF00[4];

#define LG ((LineG2 *)D_80056B18)
#define GW ((PolyGT4W *)D_80056B18)
#define GH ((PolyGT4H *)D_80056B18)

void ShieldBubble_Draw(Obj *obj, MATRIX *rot, s32 fade) {
    MATRIX view;
    MATRIX m;
    PolyFT4 tmpl[4];
    Col8 c0;
    Col8 c1;
    VECTOR pos;
    s32 flag;
    s32 opz;
    ModelInfo *mdl;
    ShieldParams *prm;
    PolyFT4 *t;
    s32 *sxy;
    s32 *z;
    ShieldColor *ca;
    ShieldColor *cb;
    s32 dot;
    s32 fc;
    s32 ds;
    s32 shift;
    s32 i;
    s32 row;
    s32 col;
    s32 depth;
    s32 cx;
    s32 cy;
    s32 r;
    s32 b;
    u32 *pc;
    SVECTOR *v;

    dot = rot->m[0][2] * g_CurrentCamera->mat.m[0][2] + rot->m[1][2] * g_CurrentCamera->mat.m[1][2]
        + rot->m[2][2] * g_CurrentCamera->mat.m[2][2];
    fc = g_FrameCounter;
    tmpl[0].u0 = D_8011DF00[0].u + ((rsin(fc << 7) >> 9) + 8);
    tmpl[0].v0 = D_8011DF00[0].v - ((rcos(fc << 7) >> 9) - 8);
    tmpl[0].u1 = D_8011DF00[1].u + (u8)((rsin(fc << 8) >> 9) - 8);
    tmpl[0].v1 = D_8011DF00[1].v - ((rcos(fc << 8) >> 9) - 8);
    tmpl[0].u2 = D_8011DF00[2].u + ((rsin(fc << 9) >> 9) + 8);
    tmpl[0].v2 = D_8011DF00[2].v - ((rcos(fc << 9) >> 9) + 8);
    tmpl[0].u3 = D_8011DF00[3].u + (u8)((rsin(fc << 6) >> 9) - 8);
    tmpl[0].v3 = D_8011DF00[3].v - ((rcos(fc << 6) >> 9) + 8);
    tmpl[1].u1 = D_8011DF00[0].u + ((rsin(fc << 7) >> 9) + 8);
    tmpl[1].v1 = D_8011DF00[0].v - ((rcos(fc << 7) >> 9) - 8);
    tmpl[1].u0 = D_8011DF00[1].u + (u8)((rsin(fc << 8) >> 9) - 8);
    tmpl[1].v0 = D_8011DF00[1].v - ((rcos(fc << 8) >> 9) - 8);
    tmpl[1].u3 = D_8011DF00[2].u + ((rsin(fc << 9) >> 9) + 8);
    tmpl[1].v3 = D_8011DF00[2].v - ((rcos(fc << 9) >> 9) + 8);
    tmpl[1].u2 = D_8011DF00[3].u + (u8)((rsin(fc << 6) >> 9) - 8);
    tmpl[1].v2 = D_8011DF00[3].v - ((rcos(fc << 6) >> 9) + 8);
    tmpl[2].u2 = D_8011DF00[0].u + ((rsin(fc << 7) >> 9) + 8);
    tmpl[2].v2 = D_8011DF00[0].v - ((rcos(fc << 7) >> 9) - 8);
    tmpl[2].u3 = D_8011DF00[1].u + (u8)((rsin(fc << 8) >> 9) - 8);
    tmpl[2].v3 = D_8011DF00[1].v - ((rcos(fc << 8) >> 9) - 8);
    tmpl[2].u0 = D_8011DF00[2].u + ((rsin(fc << 9) >> 9) + 8);
    tmpl[2].v0 = D_8011DF00[2].v - ((rcos(fc << 9) >> 9) + 8);
    tmpl[2].u1 = D_8011DF00[3].u + (u8)((rsin(fc << 6) >> 9) - 8);
    tmpl[2].v1 = D_8011DF00[3].v - ((rcos(fc << 6) >> 9) + 8);
    tmpl[3].u3 = D_8011DF00[0].u + ((rsin(fc << 7) >> 9) + 8);
    tmpl[3].v3 = D_8011DF00[0].v - ((rcos(fc << 7) >> 9) - 8);
    tmpl[3].u2 = D_8011DF00[1].u + (u8)((rsin(fc << 8) >> 9) - 8);
    tmpl[3].v2 = D_8011DF00[1].v - ((rcos(fc << 8) >> 9) - 8);
    tmpl[3].u1 = D_8011DF00[2].u + ((rsin(fc << 9) >> 9) + 8);
    tmpl[3].v1 = D_8011DF00[2].v - ((rcos(fc << 9) >> 9) + 8);
    tmpl[3].u0 = D_8011DF00[3].u + (u8)((rsin(fc << 6) >> 9) - 8);
    tmpl[3].v0 = D_8011DF00[3].v - ((rcos(fc << 6) >> 9) + 8);

    mdl = &D_8005C9B0[obj->model];
    ds = 0;
    if (mdl->type == 1) {
        pos.vx = mdl->ofs[2];
        pos.vy = mdl->ofs[3];
        pos.vz = mdl->ofs[4];
    } else {
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = 0;
    }
    prm = Shield_GetParams(obj);
    Math_SetIdentityMatrix(&m);
    if (obj->shift > 0) {
        m.m[0][0] = ((mdl->sx << obj->shift) * prm->scale) >> 12;
        m.m[1][1] = ((mdl->sy << obj->shift) * prm->scale) >> 12;
        m.m[2][2] = ((mdl->sz << obj->shift) * prm->scale) >> 12;
        pos.vx <<= obj->shift;
        pos.vy <<= obj->shift;
        pos.vz <<= obj->shift;
    } else {
        m.m[0][0] = ((mdl->sx >> -obj->shift) * prm->scale) >> 12;
        m.m[1][1] = ((mdl->sy >> -obj->shift) * prm->scale) >> 12;
        m.m[2][2] = ((mdl->sz >> -obj->shift) * prm->scale) >> 12;
        pos.vx >>= -obj->shift;
        pos.vy >>= -obj->shift;
        pos.vz >>= -obj->shift;
    }
    m.m[0][0] += (m.m[0][0] * rsin(fc << 9)) >> 18;
    m.m[1][1] += (m.m[1][1] * rsin(fc << 9)) >> 18;
    m.m[2][2] += (m.m[2][2] * rsin(fc << 9)) >> 18;
    gte_MulMatrix0(rot, &m, &m);
    ApplyMatrixLV(&obj->mat, &pos, &pos);
    if (obj->flags & 0x60000) {
        if (((D_80058DCC == 0 && (obj->flags & 0x20000)) || (D_80058DCC == 1 && (obj->flags & 0x40000)))
            && g_CurrentCamera->f98 == 0) {
            ds = 1;
        }
        if (ds) {
            pos.vx += obj->alt[0];
            pos.vy += obj->alt[1];
            pos.vz += obj->alt[2];
        } else {
            pos.vx += obj->pos[0];
            pos.vy += obj->pos[1];
            pos.vz += obj->pos[2];
        }
    } else {
        pos.vx += obj->pos[0];
        pos.vy += obj->pos[1];
        pos.vz += obj->pos[2];
    }
    shift = Cam_ObjectViewMatrix(&pos, &m, &view);
    if (shift == -1) {
        return;
    }
    gte_SetRotMatrix(&view);
    gte_SetTransMatrix(&view);
    if (D_8011C36C == 0 && D_80058DCE == 0) {
        if (D_80058DCC == 0) {
            if (obj == g_PlayerShips) {
                gte_SetGeomScreen(D_8005C370);
            } else {
                gte_SetGeomScreen(D_8005B5E0);
            }
        } else {
            if (obj == D_80115ED8) {
                gte_SetGeomScreen(D_8005C370);
            } else {
                gte_SetGeomScreen(D_8005B690);
            }
        }
    } else {
        gte_SetGeomScreen(D_8005C370);
    }

    for (i = 0, v = D_80069040, z = D_80056BF8, sxy = D_80056BFC; i < 225; i += 3, v += 3, sxy += 3, z += 3) {
        gte_ldv3(v, v + 1, v + 2);
        gte_rtpt();
        gte_stsxy3(&sxy[0], &sxy[1], &sxy[2]);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&z[2]);
        z[0] = z[1] = z[2] = z[2] << (shift + 2);
    }

    sxy = D_80056BFC;
    z = D_80056BF8;
    ca = &D_80066F18[20 - fade];
    cb = &D_80066F18[21 - fade];
    for (row = 0; row < 14; ca++, cb++, row++) {
        c0.w = ca->line.w;
        c1.w = cb->line.w;
        for (col = 0; col < 14; sxy++, z++, col++) {
            depth = *z;
            if (depth > 0) {
                gte_ldsxy3(sxy[0], sxy[1], sxy[15]);
                gte_nclip();
                gte_stopz(&opz);
                if (!ds && opz <= 0) {
                    if (dot >= 0) {
                        continue;
                    }
                    if (row != 0) {
                        continue;
                    }
                }
                if (c0.b[0] | c1.b[0]) {
                    LG->xy0 = sxy[0];
                    LG->xy1 = sxy[1];
                    LG->c1 = LG->c0 = c0.w;
                    Gfx_AddPrimByDepthLen(depth, D_80056B18, 0x04000000);
                    D_80056B18 = LG + 1;
                    LG->xy0 = sxy[0];
                    LG->xy1 = sxy[15];
                    LG->c0 = c0.w;
                    LG->c1 = c1.w;
                    Gfx_AddPrimByDepthLen(depth, D_80056B18, 0x04000000);
                    D_80056B18 = LG + 1;
                }
                if (ca[0].poly.b[0] | cb[0].poly.b[0]) {
                    if (!ds) {
                        GW->xy0 = sxy[0];
                        GW->xy1 = sxy[1];
                        GW->xy2 = sxy[15];
                        GW->xy3 = sxy[16];
                        GW->c0 = ca[0].poly.w;
                        GW->c1 = ca[0].poly.w;
                        GW->c2 = cb[0].poly.w;
                        GW->c3 = cb[0].poly.w;
                        GW->clut = D_8011DF00[0].clut;
                        t = &tmpl[((row & 1) << 1) | (col & 1)];
                        GW->tpage = D_8011DF00[1].clut;
                        GW->uv0 = *(u16 *)&t->u0;
                        GW->uv1 = *(u16 *)&t->u1;
                        GW->uv2 = *(u16 *)&t->u2;
                        GW->uv3 = *(u16 *)&t->u3;
                        Gfx_AddPrimByDepthLen(depth, D_80056B18, 0x0C000000);
                        D_80056B18 = GW + 1;
                    }
                }
            }
        }
        sxy++;
        z++;
    }

    if (ds) {
        r = 0x168 - fade * 10;
        cx = (s16)D_8005C368 >> 1;
        cy = (s16)D_8005C36C >> 1;
        flag = 0;
        for (i = -0x400; i < 0x400; i = b) {
            t = &tmpl[(flag & 1) << 1];
            flag++;
            GH->x0 = cx - ((rcos(i) * r) >> 12);
            GH->y0 = cy - ((rsin(i) * r) >> 13);
            GH->x1 = cx - ((rcos(i) * 0x168) >> 12);
            GH->y1 = cy - ((rsin(i) * 0x168) >> 13);
            b = i + 0x155;
            GH->x2 = cx - ((rcos(b) * r) >> 12);
            GH->y2 = cy - ((rsin(b) * r) >> 13);
            GH->x3 = cx - ((rcos(b) * 0x168) >> 12);
            GH->y3 = cy - ((rsin(b) * 0x168) >> 13);
            GH->c0 = 0x3E000000;
            pc = &D_80066F18[21 - fade].poly.w;
            GH->c1 = *pc;
            GH->c2 = 0;
            GH->c3 = *pc;
            GH->clut = D_8011DF00[0].clut;
            GH->tpage = D_8011DF00[1].clut;
            GH->uv0 = *(u16 *)&t->u0;
            GH->uv1 = *(u16 *)&t->u1;
            GH->uv2 = *(u16 *)&t->u2;
            GH->uv3 = *(u16 *)&t->u3;
            Gfx_AddPrimByDepthLen(1, D_80056B18, 0x0C000000);
            D_80056B18 = GH + 1;
            GH->x0 = cx + ((rcos(i) * r) >> 12);
            GH->y0 = cy - ((rsin(i) * r) >> 13);
            GH->x1 = cx + ((rcos(i) * 0x168) >> 12);
            GH->y1 = cy - ((rsin(i) * 0x168) >> 13);
            GH->x2 = cx + ((rcos(b) * r) >> 12);
            GH->y2 = cy - ((rsin(b) * r) >> 13);
            GH->x3 = cx + ((rcos(b) * 0x168) >> 12);
            GH->y3 = cy - ((rsin(b) * 0x168) >> 13);
            GH->c0 = 0x3E000000;
            GH->c1 = *pc;
            GH->c2 = 0;
            GH->c3 = *pc;
            GH->clut = D_8011DF00[0].clut;
            GH->tpage = D_8011DF00[1].clut;
            GH->uv0 = *(u16 *)&t->u0;
            GH->uv1 = *(u16 *)&t->u1;
            GH->uv2 = *(u16 *)&t->u2;
            GH->uv3 = *(u16 *)&t->u3;
            Gfx_AddPrimByDepthLen(1, D_80056B18, 0x0C000000);
            D_80056B18 = GH + 1;
        }
    }
    gte_SetGeomScreen(g_CurrentCamera->h);
}
