#include "common.h"
/** Gfx_DrawPolyG3Subdivided @ 0x801042A8 (GAME.OVL) [confirmed]
 * With param_8==0 a single Gfx_AddPolyG3 on 3 indices of projected points; otherwise 3 triangles from the
 * midpoints of sides 4-5 and 4-6 with averaged colors (&0xFEFEFE>>1); caller Fx_DrawBeamFan.
 */

typedef struct {
    s16 vx, vy;
} DVECTOR;

void Gfx_AddPolyG3(s32 *colors, DVECTOR *p0, DVECTOR *p1, DVECTOR *p2, s32 shade, s32 depth);

void Gfx_DrawPolyG3Subdivided(void *unused, DVECTOR *xy, s32 *z, s32 i0, s32 i1, s32 i2, s32 *colors, s32 subdivide)
{
    DVECTOR m01;
    DVECTOR m02;
    s32 c[3];
    DVECTOR *p0;
    DVECTOR *p1;
    DVECTOR *p2;
    s32 z01;
    s32 z02;
    s32 c01;
    s32 c02;
    s32 c0, half;
    s32 depth;
    s32 color1, color2, color3;

    if (subdivide) {
        m01.vx = ((xy[i1].vx - xy[i0].vx) >> 1) + xy[i0].vx;
        m01.vy = ((xy[i1].vy - xy[i0].vy) >> 1) + xy[i0].vy;
        m02.vx = ((xy[i2].vx - xy[i0].vx) >> 1) + xy[i0].vx;
        m02.vy = ((xy[i2].vy - xy[i0].vy) >> 1) + xy[i0].vy;
        {
        DVECTOR *pm;
        z01 = (z[i0] + z[i1]) >> 1;
        z02 = (z[i0] + z[i2]) >> 1;
        c0 = colors[0];
        pm = &m02;
        c[0] = c0;
        half = (c0 & 0xFEFEFE) >> 1;
        c01 = half + ((colors[1] & 0xFEFEFE) >> 1);
        c02 = half + ((colors[2] & 0xFEFEFE) >> 1);
        depth = (z[i0] + z01 + z02) / 3;
        c[1] = c01;
        c[2] = c02;
        Gfx_AddPolyG3(c, &xy[i0], &m01, pm, 1, depth);
        depth = (z[i1] + z[i2] + z01) / 3;
        color1 = colors[1];
        color2 = colors[2];
        c[0] = c01;
        c[1] = color1;
        c[2] = color2;
        Gfx_AddPolyG3(c, &m01, &xy[i1], &xy[i2], 1, depth);
        z01 += z[i2];
        z01 += z02;
        depth = z01 / 3;
        color3 = colors[2];
        c[0] = c01;
        c[2] = c02;
        c[1] = color3;
        Gfx_AddPolyG3(c, &m01, &xy[i2], pm, 1, depth);
        }
    } else {
        depth = (z[i0] + z[i1] + z[i2]) / 3;
        Gfx_AddPolyG3(colors, &xy[i0], &xy[i1], &xy[i2], 1, depth);
    }
}
