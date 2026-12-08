#include "common.h"
/** Fx_DrawLightningLine @ 0x80100CD4 (GAME.OVL) [confirmed]
 * Args: (world point A, world point B, displacement amplitude, color). Points relative to the camera
 * (DAT_80058c98+8..), rescaled to 16 bits, projected with 2 RotTransPers (GTE), average depth; emits 4
 * consecutive LINE_F2 (3 words, stride 0x10, Gfx_AddPrimByDepthLen(z,..,0x3000000)), code 0x42 (0x40|2 semi-
 * transparent) with color word param_4|0x42000000 (R=0x10, G=average brightness, B=0: greenish), A->B polyline
 * split into 4 segments with random displacement (xorshift 0x8005695C, masked with an amplitude that halves
 * until <= segment length) on the 3 intermediate points. Only caller Fx_DrawEnergyNet.
 */

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;

typedef struct Camera {
    u8 pad[8];
    s32 x, y, z;
} Camera;

typedef struct LineF2 {
    u32 tag;
    u32 color;
    s32 xy0;
    s32 xy1;
} LineF2;

s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
void Gfx_AddPrimByDepthLen(s32 depth, LineF2 *prim, s32 len);
int abs(int);

extern s32 g_RandomSeed;
extern LineF2 *D_80056B18;
extern Camera *g_CurrentCamera;

/* lightning noise: one step of the random generator */
static __inline__ s32 step(void) { s32 r = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5); g_RandomSeed = r; return r; }
#define RAND_STEP(out, in) out = step()

void Fx_DrawLightningLine(VECTOR *a, VECTOR *b, s32 spread, s32 rgb) {
    s32 sxy0[2];
    s32 sxy1[2];
    s32 p0[2];
    s32 p1[2];
    VECTOR d;
    VECTOR v;
    SVECTOR s0;
    SVECTOR s1;
    u32 color[2];
    s32 p, flag;
    s32 x, y, z, m;
    s32 shift;
    s32 depth;
    s32 depthA;
    s32 r;
    s32 half;
    LineF2 *prim;
    s32 rnd, rx, ry;

    shift = 0;
    x = v.vx = a->vx - g_CurrentCamera->x;
    y = v.vy = a->vy - g_CurrentCamera->y;
    z = a->vz - g_CurrentCamera->z;
    m = (abs(x) | abs(y) | abs(z)) >> 14;
    v.vz = z;
    while (m != 0) {
        m >>= 1;
        shift++;
    }
    s0.vx = v.vx >> shift;
    s0.vy = v.vy >> shift;
    s0.vz = v.vz >> shift;
    s1.vx = (b->vx - g_CurrentCamera->x) >> shift;
    s1.vy = (b->vy - g_CurrentCamera->y) >> shift;
    s1.vz = (b->vz - g_CurrentCamera->z) >> shift;
    depthA = RotTransPers(&s0, sxy0, &p, &flag) << (shift + 2);
    depth = (depthA + (RotTransPers(&s1, sxy1, &p, &flag) << (2 + shift))) >> 1;
    if (depth > 0) {
        r = spread >> 2;
        m = (((s16 *)sxy1)[0] - ((s16 *)sxy0)[0]) >> 2;
        y = (((s16 *)sxy1)[1] - ((s16 *)sxy0)[1]) >> 2;
        color[0] = rgb | 0x42000000;
        d.vx = m;
        m = abs(m);
        d.vy = y;
        y = abs(y);
        m += y;
        m >>= 1;
        while (m < r) {
            r >>= 1;
        }
        half = r >> 1;
        rnd = g_RandomSeed;

        RAND_STEP(rx, rnd);
        ((s16 *)p0)[0] = ((s16 *)sxy0)[0] + d.vx + ((rx & r) - half);
        RAND_STEP(ry, rx);
        ((s16 *)p0)[1] = ((s16 *)sxy0)[1] + d.vy + ((ry & r) - half);
        prim = D_80056B18;
        *(s32 *)((u8 *)prim + 8) = sxy0[0];
        *(s32 *)((u8 *)prim + 12) = p0[0];
        *(u32 *)((u8 *)prim + 4) = color[0];
        Gfx_AddPrimByDepthLen(depth, prim, 0x03000000);

        rnd = g_RandomSeed;
        prim = ++D_80056B18;
        RAND_STEP(rx, rnd);
        ((s16 *)p1)[0] = ((s16 *)p0)[0] + d.vx + ((rx & r) - half);
        RAND_STEP(ry, rx);
        ((s16 *)p1)[1] = ((s16 *)p0)[1] + d.vy + ((ry & r) - half);

        *(s32 *)((u8 *)prim + 8) = p0[0];
        *(s32 *)((u8 *)prim + 12) = p1[0];
        *(u32 *)((u8 *)prim + 4) = color[0];
        Gfx_AddPrimByDepthLen(depth, prim, 0x03000000);

        rnd = g_RandomSeed;
        prim = ++D_80056B18;
        RAND_STEP(rx, rnd);
        ((s16 *)p0)[0] = ((s16 *)p1)[0] + d.vx + ((rx & r) - half);
        RAND_STEP(ry, rx);
        ((s16 *)p0)[1] = ((s16 *)p1)[1] + d.vy + ((ry & r) - half);

        *(s32 *)((u8 *)prim + 8) = p1[0];
        *(s32 *)((u8 *)prim + 12) = p0[0];
        *(u32 *)((u8 *)prim + 4) = color[0];
        Gfx_AddPrimByDepthLen(depth, prim, 0x03000000);


        prim = ++D_80056B18;
        *(s32 *)((u8 *)prim + 8) = p0[0];
        *(s32 *)((u8 *)prim + 12) = sxy1[0];
        *(u32 *)((u8 *)prim + 4) = color[0];
        Gfx_AddPrimByDepthLen(depth, prim, 0x03000000);
        D_80056B18++;
    }
}
