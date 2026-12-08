#include "common.h"
/** Fx_DrawBeamFan @ 0x80103E70 (GAME.OVL) [confirmed]
 * Called from BorgTube_UpdateSweepBeams (800d03d4) with (ctx, emitter, end A, end B) of the two beams. Builds 7
 * points: emitter, A, B, point on segment AB at t=tri(frame&0x3f)/32 (pulses 0..1..0 over 64 frames), and three
 * points pushed 2 unit vectors (0x2000) beyond A, B and the midpoint along the emitter->point directions;
 * Gfx_ProjectPoints (RotTransPers GTE, 7 points, 500). 6 calls to Gfx_DrawPolyG3Subdivided on
 * (0,1,3),(0,3,2),(1,4,3),(3,4,6),(3,6,5),(3,5,2) with palettes 0x1100/0x2200/0x1A00/0 (format 0x00BBGGRR: only
 * the G byte, so green); last argument 1 for the first two (direct draw), 0 for the others (subdivided with
 * averaged colors); Gfx_AddPolyG3 emits POLY_G3 with code byte 0x30 (0x32 if semi-transparent). The effective
 * semi-transparency was not followed through to the end.
 */

typedef struct {
    s32 x, y, z, pad;
} Vec4;

extern s32 D_800569BC;

void Vec3_Sub(Vec4 *out, Vec4 *a, Vec4 *b);
void Vec3_AddInPlace(Vec4 *v, Vec4 *a);
void Math_NormalizeVector(Vec4 *in, Vec4 *out);
void Gfx_ProjectPoints(Vec4 *pts, s32 *scr, s32 *z, s32 n, s32 depth);
void Gfx_DrawPolyG3Subdivided(void *ot, s32 *scr, s32 *z, s32 i0, s32 i1, s32 i2, s32 *colors, s32 flag);

/* Beam fan: three points, an animated midpoint and three points pushed outwards */
void Fx_DrawBeamFan(void *ot, Vec4 *p0, Vec4 *p1, Vec4 *p2)
{
    Vec4 mid;
    Vec4 a;
    Vec4 b;
    Vec4 c;
    Vec4 pts[7];
    s32 z[8];
    s32 scr[8];
    s32 colors[3];
    s32 t;
    s32 hi = 0x2200;
    s32 mid_col = 0x1A00;
    s32 lo = 0x1100;

    t = D_800569BC & 0x3F;
    if (t > 32) {
        t = 64 - t;
    }
    pts[0] = *p0;
    pts[1] = *p1;
    pts[2] = *p2;

    Vec3_Sub(&mid, p2, p1);
    mid.x = (mid.x * t) >> 5;
    mid.y = (mid.y * t) >> 5;
    mid.z = (mid.z * t) >> 5;
    Vec3_AddInPlace(&mid, p1);

    Vec3_Sub(&a, p1, p0);
    Math_NormalizeVector(&a, &a);
    a.x <<= 1;
    a.y <<= 1;
    a.z <<= 1;
    Vec3_AddInPlace(&a, p1);

    Vec3_Sub(&b, p2, p0);
    Math_NormalizeVector(&b, &b);
    b.x <<= 1;
    b.y <<= 1;
    b.z <<= 1;
    Vec3_AddInPlace(&b, p2);

    Vec3_Sub(&c, &mid, p0);
    Math_NormalizeVector(&c, &c);
    c.x <<= 1;
    c.y <<= 1;
    c.z <<= 1;
    Vec3_AddInPlace(&c, &mid);

    pts[3] = mid;
    pts[6] = c;
    pts[4] = a;
    pts[5] = b;

    Gfx_ProjectPoints(pts, scr, z, 7, 500);

    colors[0] = lo;
    colors[1] = hi;
    colors[2] = mid_col;
    Gfx_DrawPolyG3Subdivided(ot, scr, z, 0, 1, 3, colors, 1);
    colors[1] = mid_col;
    colors[2] = hi;
    Gfx_DrawPolyG3Subdivided(ot, scr, z, 0, 3, 2, colors, 1);
    colors[0] = hi;
    colors[1] = 0;
    colors[2] = mid_col;
    Gfx_DrawPolyG3Subdivided(ot, scr, z, 1, 4, 3, colors, 0);
    colors[0] = mid_col;
    colors[1] = 0;
    colors[2] = lo;
    Gfx_DrawPolyG3Subdivided(ot, scr, z, 3, 4, 6, colors, 0);
    colors[0] = mid_col;
    colors[2] = 0;
    colors[1] = lo;
    Gfx_DrawPolyG3Subdivided(ot, scr, z, 3, 6, 5, colors, 0);
    colors[0] = mid_col;
    colors[1] = 0;
    colors[2] = hi;
    Gfx_DrawPolyG3Subdivided(ot, scr, z, 3, 5, 2, colors, 0);
}
