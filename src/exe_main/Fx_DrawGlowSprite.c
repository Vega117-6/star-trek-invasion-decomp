/** Fx_DrawGlowSprite @ 0x80026114 (SLUS_009.24) [confirmed]
 * a fixed semi-transparent POLY_FT4 (0x2E) with sprite 0x8005BBD0 (index 0xE3), centred on the screen point,
 * half width param_3, half height param_3/2, colour param_4, Gfx_AddPrimByDepth(param_2); position from the CPU;
 * callers Obj_DrawBlinkLights, Proj_UpdateHoming, Beam_UpdateBolts/HeldBeams/ShipBeams.
 */
#include "common.h"

typedef struct {
    u8 tag[3];
    u8 len;
    union { u32 rgb; u8 c[4]; } col;
    s16 x0, y0;
    s16 u0, v0;
    s16 x1, y1;
    s16 u1, v1;
    s16 x2, y2;
    s16 u2, pad1e;
    s16 x3, y3;
    s16 u3, pad26;
} GlowPrim;

s32 Gfx_AddPrimByDepth(s32 depth, void *prim);
extern struct { u8 *ptr; } D_80056B18;
extern s32 D_8005BBD0[6];

void Fx_DrawGlowSprite(s16 *pos, s32 depth, s32 size, u32 color) {
    GlowPrim *p;
    s32 half;

    p = (GlowPrim *)D_80056B18.ptr;
    D_80056B18.ptr += 0x28;
    p->u0 = D_8005BBD0[2];
    p->u1 = D_8005BBD0[3];
    p->u2 = D_8005BBD0[4];
    p->u3 = D_8005BBD0[5];
    p->v0 = D_8005BBD0[1];
    p->v1 = D_8005BBD0[0];
    p->x0 = pos[0] - size;
    half = size >> 1;
    p->y0 = pos[1] - half;
    p->x1 = pos[0] + size;
    p->y1 = pos[1] - half;
    p->x2 = pos[0] - size;
    p->y2 = pos[1] + half;
    p->x3 = pos[0] + size;
    p->y3 = pos[1] + half;
    p->len = 9;
    p->col.rgb = color;
    p->col.c[3] = 0x2E;
    Gfx_AddPrimByDepth(depth, p);
}
