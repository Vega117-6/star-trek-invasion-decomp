/** Fx_UpdateImpactFlashes @ 0x8010E1A0 (GAME.OVL) [confirmed]
 * Called by Fx_DrawAll. Only if flag 0x801206EC is set (clears it and sets it again if it finds an active
 * flash). For the 25 flashes with life != 0: (DAT_80058DCC == 0) life--, pos += vel, angle A += rotation, angle
 * B -= rotation (counter-rotating); center with GTE (SetRotMatrix/TransMatrix camera, rtps, stsxy/stszotz). Two
 * POLY_FT4 (0x28 bytes, tag 0x09000000, Gfx_AddPrimByDepthLen with z-16000 if z>0x3E81 otherwise 1): quads
 * rotated with rsin/rcos (y >>13, x >>12), half-side = clamp((0x1000-alpha)*size>>12 <<8 / z, 0x12, 0x96) where
 * alpha = life*0x1000/15 (the flash grows while fading), color Gfx_ScaleColor(color, alpha) (code 0x2E), UV
 * 0x8011E070 (sprite from atlas+0x1200 loaded in Trail_Init).
 */
#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y; } DVECTOR;
typedef struct {
    u32 tag;
    u32 rgb0;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u32 uv2;
    s16 x3, y3;
    u32 uv3;
} PolyFT4;
typedef struct {
    s32 x, y, z;
    s32 pad0C;
    s32 vx, vy, vz;
    s32 pad1C;
    s16 timer;
    s16 size1;
    s16 size2;
    s16 ang1;
    s16 ang2;
    s16 dang;
    s32 color1;
    s32 color2;
} Flash;

extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 Gfx_ScaleColor(s32 color, s32 scale);
extern void Gfx_AddPrimByDepthLen(s32 depth, void *prim, s32 len);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);
extern PolyFT4 *D_80056B18;
extern u8 *g_CurrentCamera;
extern s16 D_80058DCC;
extern MATRIX D_8005B400;
extern u32 D_8011E070[4];
extern s32 D_801206EC;
extern Flash *D_80120978;

void Fx_UpdateImpactFlashes(void) {
    VECTOR v;
    SVECTOR sv;
    union { DVECTOR v; s32 pad[2]; } sxy;
    s32 flag;
    s32 otz;
    s32 step;
    s32 i;
    s32 shift;
    s32 m;
    s32 d;
    s32 scale;
    s32 inv;
    s32 size;
    s32 s, c;
    Flash *e;
    u8 *cam;

    step = 1 - D_80058DCC;
    if (D_801206EC == 0) return;
    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    SetRotMatrix(&D_8005B400);
    SetTransMatrix(&D_8005B400);
    for (i = 0, e = D_80120978, D_801206EC = 0; i < 25; i++, e++) {
        if (e->timer == 0) continue;
        D_801206EC = 1;
        if (step != 0) {
            e->timer--;
            e->x += e->vx;
            e->y += e->vy;
            e->z += e->vz;
            e->ang1 = (e->ang1 + e->dang) & 0xFFF;
            e->ang2 = (e->ang2 - e->dang) & 0xFFF;
        }
        cam = g_CurrentCamera;
        v.vx = e->x - *(s32 *)(cam + 8);
        v.vy = e->y - *(s32 *)(cam + 0xC);
        v.vz = e->z - *(s32 *)(cam + 0x10);
        shift = 0;
        m = __builtin_abs(v.vx) | __builtin_abs(v.vy) | __builtin_abs(v.vz);
        while (m >= 0x4000) {
            m >>= 1;
            shift++;
        }
        sv.vx = v.vx >> shift;
        sv.vy = v.vy >> shift;
        sv.vz = v.vz >> shift;
        gte_ldv0(&sv);
        gte_rtps();
        gte_stsxy(&sxy);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        if (otz <= 0) continue;
        otz <<= shift + 2;
        d = 1;
        if (otz > 16001) d = otz - 16000;
        scale = (e->timer << 12) / 15;
        inv = 0x1000 - scale;

        size = (inv * e->size1) >> 12;
        size = (size << 8) / otz;
        if (size > 150) size = 150;
        if (size < 18) size = 18;
        s = rsin(e->ang1) * size;
        c = rcos(e->ang1) * size;
        D_80056B18->x0 = sxy.v.x + (s >> 12);
        D_80056B18->y0 = sxy.v.y - (c >> 13);
        D_80056B18->x1 = sxy.v.x + (c >> 12);
        D_80056B18->y1 = sxy.v.y + (s >> 13);
        D_80056B18->x2 = sxy.v.x - (c >> 12);
        D_80056B18->y2 = sxy.v.y - (s >> 13);
        D_80056B18->x3 = sxy.v.x - (s >> 12);
        D_80056B18->y3 = sxy.v.y + (c >> 13);
        D_80056B18->uv0 = D_8011E070[0];
        D_80056B18->uv1 = D_8011E070[1];
        D_80056B18->uv2 = D_8011E070[2];
        D_80056B18->uv3 = D_8011E070[3];
        D_80056B18->rgb0 = Gfx_ScaleColor(e->color1, scale);
        Gfx_AddPrimByDepthLen(d, D_80056B18, 0x09000000);
        D_80056B18++;

        size = (inv * e->size2) >> 12;
        size = (size << 8) / otz;
        if (size > 150) size = 150;
        if (size < 18) size = 18;
        s = rsin(e->ang2) * size;
        c = rcos(e->ang2) * size;
        D_80056B18->x0 = sxy.v.x + (s >> 12);
        D_80056B18->y0 = sxy.v.y - (c >> 13);
        D_80056B18->x1 = sxy.v.x + (c >> 12);
        D_80056B18->y1 = sxy.v.y + (s >> 13);
        D_80056B18->x2 = sxy.v.x - (c >> 12);
        D_80056B18->y2 = sxy.v.y - (s >> 13);
        D_80056B18->x3 = sxy.v.x - (s >> 12);
        D_80056B18->y3 = sxy.v.y + (c >> 13);
        D_80056B18->uv0 = D_8011E070[0];
        D_80056B18->uv1 = D_8011E070[1];
        D_80056B18->uv2 = D_8011E070[2];
        D_80056B18->uv3 = D_8011E070[3];
        D_80056B18->rgb0 = Gfx_ScaleColor(e->color2, scale);
        Gfx_AddPrimByDepthLen(d, D_80056B18, 0x09000000);
        D_80056B18++;
    }
}
