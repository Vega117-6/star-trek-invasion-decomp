#include "common.h"
/** Trail_DrawAll @ 0x800D8590 (GAME.OVL) [confirmed]
 * For the 30 trails with flag 1 and length>0: if no owner or flag 2, only in the first viewport
 * (DAT_80058dcc==0) and with +0 free, length-1 and color -= step +0x24; if owner dead or no longer linked ->
 * Trail_Release; length 0 + flag 2 -> Trail_Detach. Matrix with Cam_ObjectViewMatrix(origin), projects the 15
 * points in groups of 3 with gte_ldv3/gte_rtpt/gte_stsxy3/gte_stszotz (GTE; with flag 0x40 it first adds
 * velocity to the points), then emits (length-1) POLY_GT4 per trail (13 words, stride 0x34,
 * Gfx_AddPrimByDepthLen(z,..,0xc000000), code 0x3e from color word +0x20) with edges computed by the CPU
 * (direction table DAT_80056bf4) and width = width/z clamped between 0x20 and 0x1e0, tapering from head (+0x2c)
 * to tail (+0x30); UV from sprite g8011def0+16*index(+0x2a). Extras: flag 0x10 head flare and flag 0x20 tail
 * flare with Fx_DrawFlareSprite (colors x|0x2e000000 and 0x2e808080, scale 0x1ae), flag 8 head quad with
 * Fx_DrawScreenLineQuad (scale 300, 2 segments). Maximum 30*14=420 GT4.
 */

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 x, y; } DVECTOR;
typedef struct { s16 x, y, z, vx, vy, vz; } TrailPoint;
typedef struct { u32 uv[4]; } TrailUV;
typedef struct {
    u32 tag;
    u32 rgb0;
    DVECTOR xy0;
    u32 uv0;
    u32 rgb1;
    DVECTOR xy1;
    u32 uv1;
    u32 rgb2;
    DVECTOR xy2;
    u32 uv2;
    u32 rgb3;
    s32 xy3;
    u32 uv3;
} PolyGT4;
typedef struct {
    u8 alive;
    u8 pad01[0x57];
    struct Trail *trail;
} TrailOwner;
typedef struct Trail {
    s16 state;
    s16 pad02;
    TrailOwner *owner;
    VECTOR pos;
    s16 count;
    s16 head;
    s32 color0;
    s32 color1;
    s32 fade;
    u16 flags;
    s16 uvIndex;
    s32 size0;
    s32 size1;
    TrailPoint points[15];
} Trail;
typedef struct { s16 a, b; } SlopeEntry;
typedef union { DVECTOR v; s32 w; s32 pad[2]; } XYSlot;

extern void Math_SetIdentityMatrix(MATRIX *m);
extern s32 Cam_ObjectViewMatrix(VECTOR *pos, MATRIX *mat, MATRIX *out);
extern void Trail_Detach(Trail *t);
extern void Trail_Release(Trail *t);
extern void Fx_DrawFlareSprite(void *sxy, s32 z, s32 color, s32 color2, s32 a4, s32 a5);
extern void Fx_DrawScreenLineQuad(void *a, void *b, s32 z0, s32 z1, s32 color, s32 a5);
extern void Gfx_AddPrimByDepthLen(s32 depth, void *prim, s32 len);
extern PolyGT4 *D_80056B18;
extern SlopeEntry *D_80056BF4;
extern s16 D_80058DCC;
extern TrailUV D_8011DEF0[];
extern Trail *D_8011E0F4;

void Trail_DrawAll(void) {
    DVECTOR sxy[15];
    XYSlot va;
    XYSlot vb;
    MATRIX m0;
    MATRIX m1;
    s32 flag;
    s32 otz;
    s32 z0;
    s32 z1;
    Trail *t;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 shift;
    TrailPoint *p;
    DVECTOR *s;
    DVECTOR *prev;
    TrailUV *uv;
    PolyGT4 *prim;
    TrailOwner *owner;
    s32 col;
    s32 a;
    s32 dz;
    s32 w0;
    s32 w1;
    s32 w;
    s32 dw;
    s32 dx;
    s32 dy;
    s32 ax;
    s32 ay;
    s32 o;
    SlopeEntry *e;
    s32 c;
    s32 d;
    s32 cnt;

    Math_SetIdentityMatrix(&m0);
    t = D_8011E0F4;
    for (i = 0; i < 30; i++, t++) {
        if (!(t->flags & 1) || t->count == 0) {
            continue;
        }
        if ((t->owner == NULL || (t->flags & 2)) && D_80058DCC == 0 && t->state == 0) {
            t->color1 -= t->fade;
            t->color0 -= t->fade;
            if (--t->count < 0) {
                t->count = 0;
            }
        }
        if (t->count == 0 && (t->flags & 2) && t->state == 0) {
            Trail_Detach(t);
            continue;
        }
        owner = t->owner;
        if (owner != NULL && t->state == 0 && (owner->alive == 0 || owner->trail != t)) {
            Trail_Release(t);
        }
        shift = Cam_ObjectViewMatrix(&t->pos, &m0, &m1);
        gte_SetRotMatrix(&m1);
        gte_SetTransMatrix(&m1);
        if (shift < 0) {
            continue;
        }
        p = t->points;
        s = sxy;
        uv = &D_8011DEF0[t->uvIndex];
        if (D_80058DCC == 0 && (t->flags & 0x40)) {
            for (j = 5; j > 0; j--) {
                p[0].x += p[0].vx;
                p[0].y += p[0].vy;
                p[0].z += p[0].vz;
                p[1].x += p[1].vx;
                p[1].y += p[1].vy;
                p[1].z += p[1].vz;
                p[2].x += p[2].vx;
                p[2].y += p[2].vy;
                p[2].z += p[2].vz;
                gte_ldv3(&p[0], &p[1], &p[2]);
                gte_rtpt();
                gte_stsxy3(&s[0], &s[1], &s[2]);
                gte_stdp(&flag);
                gte_stflg(&flag);
                gte_stszotz(&otz);
                p += 3;
                s += 3;
            }
        } else {
            for (j = 5; j > 0; j--) {
                gte_ldv3(&p[0], &p[1], &p[2]);
                gte_rtpt();
                gte_stsxy3(&s[0], &s[1], &s[2]);
                gte_stdp(&flag);
                gte_stflg(&flag);
                gte_stszotz(&otz);
                p += 3;
                s += 3;
            }
        }
        k = t->head - 1;
        if (k < 0) {
            k = t->head + 14;
        }
        p = &t->points[k];
        gte_ldv0(p);
        gte_rtps();
        gte_stsxy(&flag);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&z0);
        z0 <<= shift + 2;
        if (z0 > 0) {
            if (t->flags & 0x10) {
                Fx_DrawFlareSprite(&sxy[k], z0, (t->color1 & 0xFFFFFF) | 0x2E000000, 0x2E808080, 0, 0x1AE);
            }
            if (t->flags & 8) {
                j = 2;
                if (t->count < 3) {
                    j = t->count - 1;
                }
                Fx_DrawScreenLineQuad(&sxy[k], &sxy[(k + 15 - j) % 15], z0, z0, (t->color1 & 0xFFFFFF) | 0x2E000000, 0x12C);
            }
        }
        k = t->head - (t->count - 1);
        if (k < 0) {
            k += 15;
        }
        p = &t->points[k];
        gte_ldv0(p);
        gte_rtps();
        gte_stsxy(&flag);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&z1);
        z1 <<= shift + 2;
        if (z1 != 0 && (t->flags & 0x20)) {
            Fx_DrawFlareSprite(&sxy[(k + 14) % 15], z1, (t->color1 & 0xFFFFFF) | 0x2E000000, 0x2E808080, 0, 0x1AE);
        }
        if (z0 > 0 || z1 > 0) {
            a = z0;
            w0 = t->size0 / (a | 1);
            w1 = t->size1 / (z1 | 1);
            n = t->count;
            dz = (a - z1) / n;
            if ((u32)w0 > 480) {
                w0 = 480;
            }
            if ((u32)w1 > 480) {
                w1 = 480;
            }
            if (w0 < 32) {
                w0 = 32;
            }
            if (w1 < 32) {
                w1 = 32;
            }
            w = w0;
            dw = (w - w1) / n;
            k = t->head - 1;
            if (k < 0) {
                k = t->head + 14;
            }
            s = &sxy[k];
            prim = D_80056B18;
            col = t->color1;
            prim->xy3 = *(s32 *)s;
            *(s32 *)&prim->xy1 = *(s32 *)s;
            prim->rgb3 = col;
            prim->rgb1 = col;
            cnt = n;
            for (j = 0; j < cnt - 1; j++) {
                prev = s;
                if (--k < 0) {
                    k += 15;
                    s += 14;
                } else {
                    s--;
                }
                col -= t->fade;
                dx = s->x - prev->x;
                dy = s->y - prev->y;
                if (dx < 0) {
                    dx = -dx;
                    ax = -w;
                } else {
                    ax = w;
                }
                ay = w;
                if (dy < 0) {
                    dy = -dy;
                    ay = -w;
                }
                while ((dx | dy) >= 32) {
                    dx >>= 1;
                    dy >>= 1;
                }
                e = &D_80056BF4[dx * 32 + dy];
                o = (e->a * ax) >> 16;
                va.v.x = s->x + o;
                vb.v.x = s->x - o;
                o = (e->b * ay) >> 17;
                va.v.y = s->y + o;
                vb.v.y = s->y - o;
                if (ax == ay) {
                    c = va.w;
                    *(s32 *)&prim->xy2 = c;
                    prim[1].xy3 = c;
                    d = *(s32 *)&vb;
                } else {
                    c = vb.w;
                    *(s32 *)&prim->xy2 = c;
                    prim[1].xy3 = c;
                    d = *(s32 *)&va;
                }
                *(s32 *)&prim->xy0 = d;
                *(s32 *)&prim[1].xy1 = d;
                prim->rgb2 = col;
                prim->rgb0 = col;
                prim[1].rgb3 = col;
                prim[1].rgb1 = col;
                if (a > 0 && a + dz > 0) {
                    prim->uv0 = uv->uv[0];
                    prim->uv1 = uv->uv[1];
                    prim->uv2 = uv->uv[2];
                    prim->uv3 = uv->uv[3];
                    Gfx_AddPrimByDepthLen(a, prim, 0xC000000);
                }
                a -= dz;
                w -= dw;
                prim++;
            }
            if (t->count > 0) {
                D_80056B18 += t->count - 1;
            }
        }
    }
}
