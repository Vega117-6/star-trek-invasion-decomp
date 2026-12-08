#include "common.h"
/** Fx_UpdateHitBursts @ 0x8010FE18 (GAME.OVL) [confirmed]
 * Called by Fx_DrawAll. For the 16 elements with life != 0 (life -= 1 if not paused): ApplyMatrixLV(obj+0x10C,
 * offset +4) + obj pos - camera, shifted down, GTE rtps (stsxy/stszotz); radius = min(0x200000/z,200)*2 (half if
 * obj+0xD < 0), alpha = life*0x1000/15. 3 groups x 3 triangles = 9 POLY_G3 (0x1C bytes, tag 0x06000000, code
 * 0x32 semi-transparent) per element, via Gfx_AddPrimByDepthLen(z-2000 if z>2000, otherwise 0): vertex 0 =
 * center with color Gfx_ScaleColor(group, alpha), vertices 1 and 2 black (color 0) at angle a and a+300 (0x12C)
 * with rsin/rcos (y >>13): shards fading to transparent; the angle advances by the group's speed per frame.
 */

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y; } DVECTOR;
typedef struct {
    u32 tag;
    u32 rgb0;
    s16 x0, y0;
    u32 rgb1;
    s16 x1, y1;
    u32 rgb2;
    s16 x2, y2;
} PolyG3;
typedef struct {
    u8 pad00[0xD];
    s8 flagD;
    u8 pad0E[6];
    s32 x, y, z;
    u8 pad20[0x10C - 0x20];
    MATRIX mat;
} BurstObj;
typedef struct {
    s16 ang[3];
    s16 speed;
    s32 color;
} BurstRing;
typedef struct {
    BurstObj *obj;
    VECTOR ofs;
    s32 timer;
    BurstRing ring[3];
} Burst;

#define XY(p) (*(s32 *)&(p))

extern void ApplyMatrixLV(MATRIX *m, VECTOR *in, VECTOR *out);
extern s32 Gfx_ScaleColor(s32 color, s32 scale);
extern void Gfx_AddPrimByDepthLen(s32 depth, void *prim, s32 len);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);
extern PolyG3 *D_80056B18;
extern u8 *g_CurrentCamera;
extern s16 D_80058DCC;
extern MATRIX D_8005B400;
extern Burst *D_8012116C;

void Fx_UpdateHitBursts(void) {
    Burst *b = D_8012116C;
    VECTOR v;
    SVECTOR sv;
    union { DVECTOR v; s32 pad[2]; } sxy;
    s32 flag;
    s32 otz;
    s32 i, j, k;
    s32 step;
    s32 shift;
    s32 m;
    s32 size;
    s32 scale;
    s32 color;
    s32 dang;
    s32 d;
    s32 z;
    BurstObj *obj;
    s16 *a;
    BurstRing *ring;
    u8 *cam;

    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    step = 1 - D_80058DCC;
    for (i = 0; i < 16; i++, b++) {
        if (b->timer == 0) continue;
        if ((b->timer -= step) == 0) continue;
        ApplyMatrixLV(&b->obj->mat, &b->ofs, &v);
        cam = g_CurrentCamera;
        v.vx += b->obj->x - *(s32 *)(cam + 8);
        v.vy += b->obj->y - *(s32 *)(cam + 0xC);
        v.vz += b->obj->z - *(s32 *)(cam + 0x10);
        shift = 0;
        m = __builtin_abs(v.vx) | __builtin_abs(v.vy) | __builtin_abs(v.vz);
        while (m >= 0x4000) {
            m >>= 1;
            shift++;
        }
        sv.vx = v.vx >> shift;
        sv.vy = v.vy >> shift;
        sv.vz = v.vz >> shift;
        gte_SetRotMatrix(&D_8005B400);
        gte_SetTransMatrix(&D_8005B400);
        gte_ldv0(&sv);
        gte_rtps();
        gte_stsxy(&sxy);
        gte_stdp(&flag);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        if (otz <= 0) continue;
        z = otz << (shift + 2);
        size = 0x200000 / z;
        otz = z;
        if (size > 200) size = 200;
        d = 0;
        if (z > 2000) d = z - 2000;
        scale = (b->timer << 12) / 15;
        size *= 2;
        obj = b->obj;
        otz = d;
        if (obj->flagD < 0) size >>= 1;
        j = 0;
        ring = b->ring;
        for (; j < 3; j++, ring++) {
            k = 0;
            a = ring->ang;
            dang = step * ring->speed;
            color = Gfx_ScaleColor(ring->color, scale);
            for (; k < 3; k++, a++) {
                *a += dang;
                XY(D_80056B18->x0) = XY(sxy.v);
                D_80056B18->x1 = sxy.v.x + ((rsin(*a & 0xFFF) * size) >> 12);
                D_80056B18->y1 = sxy.v.y - ((rcos(*a & 0xFFF) * size) >> 13);
                D_80056B18->x2 = sxy.v.x + ((rsin((*a + 300) & 0xFFF) * size) >> 12);
                D_80056B18->y2 = sxy.v.y - ((rcos((*a + 300) & 0xFFF) * size) >> 13);
                *(s32 *)&D_80056B18->rgb0 = color;
                *(s32 *)&D_80056B18->rgb1 = 0;
                *(s32 *)&D_80056B18->rgb2 = 0;
                Gfx_AddPrimByDepthLen(otz, D_80056B18, 0x06000000);
                D_80056B18++;
            }
        }
    }
}
