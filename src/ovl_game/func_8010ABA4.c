/** Fx_UpdateDrawExplosion @ 0x8010ABA4 (GAME.OVL) [confirmed]
 * Explosion = 5 sprites. If DAT_80058DCC == 0 (first viewport of the frame): life--, pos += vel>>8, rotates
 * matrix +0x28 with Math_RotateMatrixYXZ(+0x4C..0x50), velocity friction vel -= vel>>6; each sprite (0x10 bytes:
 * xyz short, vel short, angle +0xC, rotation +0xE) moves by vel>>4 with friction >>6; if there is object +0x58
 * with obj+0xC == 0 it inherits motion (then detaches), otherwise follows the object's displacement. Drawing
 * (each viewport): GTE with camera matrix 0x8005B400, per sprite gte_ldv0 + gte_rtps + gte_stsxy/stszotz (screen
 * position and z from GTE); size is CPU: min(0x1000, 700*(30-life)/30+500) * 0x800000 / z (0x1000000 for the
 * first +0x54 sprites), then scaled; the 4 corners with rsin/rcos (x >>17, y >>18: 2:1 aspect), manual clipping
 * (& 0xFE00 / 0xFF00). POLY_FT4 primitive of 0x28 bytes, tag 0x09000000 via Gfx_AddPrimLen on the group (+4 -
 * ((30-life)>>1)*4), color Gfx_ScaleColor(+0x24, life*0x1000/30) whose word carries code 0x2E (semi-transparent
 * FT4, from data 0x8011A064..A06C), UVs from frame (30-life)>>1 (0..14) of 0x8011DF70 stride 0x10 (16 sprites
 * filled by Trail_Init 0x800D77F0 from atlas DAT_80056B68+0x1020..+0x1110). TPage/CLUT not verified (they are in
 * the atlas data).
 */
#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct {
    s16 x, y, z;
    s16 vx, vy, vz;
    s16 ang, angvel;
} Particle;
typedef struct {
    u8 pad00[0xC];
    s8 relative;
    u8 pad0D[7];
    s32 x, y, z;
    s32 px, py, pz;
} Attach;
typedef struct {
    u8 pad00[4];
    u32 *ot;
} OtInfo;
typedef struct {
    s16 timer;
    s16 count;
    s32 x, y, z;
    u8 pad10[4];
    s32 vx, vy, vz;
    u8 pad20[4];
    s32 color;
    MATRIX mat;
    Particle *parts;
    s16 rx, ry, rz;
    s16 shift;
    s16 bright;
    u8 pad56[2];
    Attach *attach;
    OtInfo *ot;
} Explosion;
typedef struct {
    u32 tag;
    u32 rgbc;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u32 uv2;
    s16 x3, y3;
    u32 uv3;
} PolyFT4;
typedef struct { s16 x, y; s32 pad; } Pt;

#define XY(p) (*(s32 *)&(p))

extern void Math_RotateMatrixYXZ(MATRIX *m, s32 a, s32 b, s32 c);
extern void Math_ShiftMatrixRot(MATRIX *m, MATRIX *out, s32 shift);
extern void ApplyMatrixLV(MATRIX *m, s32 *in, s32 *out);
extern s32 Gfx_ScaleColor(s32 color, s32 scale);
extern void Gfx_AddPrimLen(u32 *ot, void *prim, s32 len);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);
extern PolyFT4 *D_80056B18;
extern u8 *g_CurrentCamera;
extern s16 D_80058DCC;
extern MATRIX D_8005B400;
extern u32 D_8011DF70[][4];

void Fx_UpdateDrawExplosion(Explosion *obj) {
    MATRIX m;
    MATRIX rot;
    s32 d[3];
    Pt sxy;
    Pt q[4];
    s32 flag;
    s32 otz;
    s32 color;
    s16 i;
    s16 rshift;
    s16 zshift;
    s16 age;
    s32 half;
    s16 size;
    s32 num;
    s16 r;
    s16 t2;
    s32 sh;
    Particle *p;
    s16 *ang;
    PolyFT4 *prim;
    Attach *a;
    u32 *uv;

    if (D_80058DCC == 0) {
        if (--obj->timer == 0) {
            return;
        }
        obj->x += obj->vx >> 8;
        obj->y += obj->vy >> 8;
        obj->z += obj->vz >> 8;
        Math_RotateMatrixYXZ(&obj->mat, obj->rx, obj->ry, obj->rz);
        p = obj->parts;
        obj->vx -= obj->vx >> 6;
        obj->vy -= obj->vy >> 6;
        obj->vz -= obj->vz >> 6;
        for (i = 0; i < obj->count; i++) {
            p->x += p->vx >> 4;
            p->y += p->vy >> 4;
            p->z += p->vz >> 4;
            p->ang = (p->ang + p->angvel) & 0xFFF;
            p->vx -= p->vx >> 6;
            p->vy -= p->vy >> 6;
            p->vz -= p->vz >> 6;
            p++;
        }
        a = obj->attach;
        if (a != NULL) {
            if (a->relative) {
                obj->x += obj->attach->x - obj->attach->px;
                obj->y += obj->attach->y - obj->attach->py;
                obj->z += obj->attach->z - obj->attach->pz;
            } else {
                obj->vx += (obj->attach->x - obj->attach->px) << 8;
                obj->vy += (obj->attach->y - obj->attach->py) << 8;
                obj->vz += (obj->attach->z - obj->attach->pz) << 8;
                obj->attach = NULL;
            }
        }
    }
    age = 30 - obj->timer;
    d[0] = obj->x - *(s32 *)(g_CurrentCamera + 8);
    d[1] = obj->y - *(s32 *)(g_CurrentCamera + 0xC);
    d[2] = obj->z - *(s32 *)(g_CurrentCamera + 0x10);
    sh = obj->shift;
    rshift = 0;
    if (sh >= 0) {
        d[0] >>= obj->shift;
        d[1] >>= obj->shift;
        d[2] >>= obj->shift;
        zshift = obj->shift;
    } else {
        zshift = 0;
        rshift = -obj->shift;
    }
    while (__builtin_abs(d[0]) >= 0x4000 || __builtin_abs(d[1]) >= 0x4000 || __builtin_abs(d[2]) >= 0x4000) {
        zshift++;
        rshift++;
        d[0] >>= 1;
        d[1] >>= 1;
        d[2] >>= 1;
    }
    ApplyMatrixLV(&D_8005B400, d, m.t);
    Math_ShiftMatrixRot(&obj->mat, &rot, (s16)rshift);
    gte_MulMatrix0(&D_8005B400, &rot, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    if (obj->ot == NULL) {
        return;
    }
    color = Gfx_ScaleColor(obj->color, (s16)((obj->timer << 12) / 30));
    p = obj->parts;
    for (i = 0; i < obj->count; i++, p++) {
        gte_ldv0(p);
        gte_rtps();
        gte_stsxy(&sxy);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        if (otz > 0) {
            otz <<= zshift + 2;
            size = age * 700 / 30 + 500;
            if (size > 0x1000) {
                size = 0x1000;
            }
            if (i < obj->bright) {
                size = (u32)(0x1000000 / otz * size) >> 8;
            } else {
                size = (u32)(0x800000 / otz * size) >> 8;
            }
            t2 = size << 1;
            size = t2;
            if (obj->shift > 0) {
                size = t2 << obj->shift;
            } else {
                size = t2 >> -obj->shift;
            }
            r = size;
            q[0].x = sxy.x + ((rsin(p->ang) * r) >> 17);
            q[0].y = sxy.y - ((rcos(p->ang) * r) >> 18);
            q[1].x = sxy.x + ((rcos(p->ang) * r) >> 17);
            q[1].y = sxy.y + ((rsin(p->ang) * r) >> 18);
            q[2].x = sxy.x - ((rcos(p->ang) * r) >> 17);
            q[2].y = sxy.y - ((rsin(p->ang) * r) >> 18);
            q[3].x = sxy.x - ((rsin(p->ang) * r) >> 17);
            q[3].y = sxy.y + ((rcos(p->ang) * r) >> 18);
            if (!(XY(q[0]) & XY(q[1]) & XY(q[2]) & XY(q[3]) & 0x80008000)
                && (!(q[0].x & 0xFE00) || !(q[1].x & 0xFE00) || !(q[2].x & 0xFE00) || !(q[3].x & 0xFE00))
                && (!(q[0].y & 0xFF00) || !(q[1].y & 0xFF00) || !(q[2].y & 0xFF00) || !(q[3].y & 0xFF00))) {
                prim = D_80056B18;
                XY(prim->x0) = XY(q[0]);
                XY(prim->x1) = XY(q[1]);
                XY(prim->x2) = XY(q[2]);
                half = (age >> 1) << 2;
                uv = D_8011DF70[age >> 1];
                prim->rgbc = color;
                XY(prim->x3) = XY(q[3]);
                prim->uv0 = uv[0];
                prim->uv1 = uv[1];
                prim->uv2 = uv[2];
                prim->uv3 = uv[3];
                Gfx_AddPrimLen((u32 *)((u8 *)obj->ot->ot - half), D_80056B18, 0x09000000);
                D_80056B18 = (PolyFT4 *)((u8 *)D_80056B18 + 0x28);
            }
        }
    }
}
