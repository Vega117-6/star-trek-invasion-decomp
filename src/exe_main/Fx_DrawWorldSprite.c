/** Fx_DrawWorldSprite @ 0x80025E60 (SLUS_009.24) [confirmed]
 * world halo sprite: point relative to the camera (DAT_80058c98+8/0xC/0x10) reduced with shift to fit 16 bits,
 * GTE RotTransPers; discarded if depth<=0x19 or flag; size = param_2*H/depth (H=0x8005C370), height half of
 * that; one POLY_FT4 (0x2C, 0x2E if param_4) with sprite 0x8005BBD0 (index 0xE3), colour param_3,
 * Gfx_AddPrimByDepth; only caller Proj_UpdateClass11.
 */
#include "common.h"

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s32 vx, vy, vz;
} VECTOR;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s16 vx, vy;
} DVECTOR;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u16 uv1;
    u16 tpage;
    s16 x2, y2;
    u16 uv2;
    u16 pad1;
    s16 x3, y3;
    u16 uv3;
    u16 pad2;
} PolyFT4;

typedef struct {
    u8 pad[8];
    s32 x, y, z;
} Camera;

extern MATRIX D_8005B400;
extern Camera *g_CurrentCamera;
extern s16 D_8005C370;
typedef struct {
    PolyFT4 *prim;
} PrimBuffer;

extern PrimBuffer D_80056B18;
typedef struct {
    s32 tpage;
    s32 clut;
    s32 uv[4];
} SpriteTex;

extern SpriteTex D_8005BBD0;

void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
s32 RotTransPers(SVECTOR *v, DVECTOR *sxy, s32 *p, s32 *flag);
void Gfx_AddPrimByDepth(s32 z, void *prim);

void Fx_DrawWorldSprite(s32 *pos, s32 size, s32 color, s32 semiTrans)
{
    SVECTOR sv;
    DVECTOR sxy;
    VECTOR d;
    s32 p;
    s32 flag;
    s32 shift;
    s32 bits;
    s32 dx, dy, dz, t;
    s32 pz, cz;
    s32 z;
    s32 scale;
    Camera *cam;
    PolyFT4 *prim;

    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    SetRotMatrix(&D_8005B400);
    SetTransMatrix(&D_8005B400);
    cam = g_CurrentCamera;
    d.vx = pos[0] - cam->x;
    d.vy = pos[1] - cam->y;
    d.vz = pos[2] - cam->z;
    bits = __builtin_abs(d.vx) | __builtin_abs(d.vy) | __builtin_abs(d.vz);
    shift = 0;
    for (bits >>= 14; bits != 0; bits >>= 1) {
        shift++;
    }    sv.vx = d.vx >> shift;
    sv.vy = d.vy >> shift;
    sv.vz = d.vz >> shift;
    z = RotTransPers(&sv, &sxy, &p, &flag) << (shift + 2);
    if (z < 0x1A) {
        return;
    }
    if (flag & 0xFFFF0000) {
        return;
    }
    scale = size * ((D_8005C370 << 16) / z);
    prim = D_80056B18.prim;
    D_80056B18.prim = prim + 1;
    prim->uv0 = D_8005BBD0.uv[0];
    prim->uv1 = D_8005BBD0.uv[1];
    prim->uv2 = D_8005BBD0.uv[2];
    prim->uv3 = D_8005BBD0.uv[3];
    prim->clut = D_8005BBD0.clut;
    prim->tpage = D_8005BBD0.tpage;
    size = scale >> 16;
    scale >>= 17;    prim->x0 = sxy.vx - size;
    prim->y0 = sxy.vy - scale;
    prim->x1 = sxy.vx + size;
    prim->y1 = sxy.vy - scale;
    prim->x2 = sxy.vx - size;
    prim->y2 = sxy.vy + scale;
    prim->x3 = sxy.vx + size;
    prim->y3 = sxy.vy + scale;
    prim->len = 9;
    *(s32 *)&prim->r0 = color;
    prim->code = 0x2C;
    if (semiTrans) {
        prim->code = 0x2E;
    }
    Gfx_AddPrimByDepth(z, prim);
}
