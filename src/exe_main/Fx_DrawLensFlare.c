/** Fx_DrawLensFlare @ 0x80029030 (SLUS_009.24) [confirmed]
 * lens flare: only with fewer than 2 players (0x80058DCA<2) and sun SZ >100; distance d from the screen centre
 * (0x8005C36A/0x8005C36E) with Math_Sqrt; intensity = 0xFFF-(d*7) if 0<d*7<0xFFE; 7 calls to Gfx_DrawFanCircle
 * (15 POLY_G3) at sun position + (centre-sun)*k>>3, k=3,5,8,9,10,12,15 (table 0x80017E34), radii
 * 18,40,28,12,32,50,28 (0x80017E44); centre/edge colours from Gfx_ScaleColor of 0x06060B/0x03030B (sun type 0,
 * BGR reddish) or 0x0A0808/0x0A0606 (type !=0, bluish); position from GTE (RotTransPers) and CPU; caller
 * Fx_DrawSuns.
 */
#include "common.h"

typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 vx, vy; } DVECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 c[4]; } ColorSet;
typedef struct { s16 v[7]; } ShortSet;

extern ColorSet D_80017E24;
extern ShortSet D_80017E34;
extern ShortSet D_80017E44;
extern s16 D_80058DCA;
extern MATRIX D_8005B400;
extern s16 D_8005C36A;
extern s16 D_8005C36E;

s32 RotTransPers(SVECTOR *v, DVECTOR *sxy, s32 *p, s32 *flag);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
s32 Math_Sqrt(s32 x);
s32 Gfx_ScaleColor(s32 color, s32 scale);
void Gfx_DrawFanCircle(s16 x, s16 y, s16 radius, s32 c0, s32 c1);

static inline void Fx_DrawFlareChain(DVECTOR *screen, s16 dx, s16 dy, s16 *offsetPtr, s16 *radiusPtr,
                                     s32 c0, s32 c1)
{
    s16 i;
    s32 shift;
    s32 sdx;

    i = 0;
    sdx = dx;
    shift = 3;

    for (; i < 7; i++) {
        Gfx_DrawFanCircle(screen->vx + ((sdx * *offsetPtr) >> shift),
                          screen->vy + ((dy * *offsetPtr) >> shift),
                          *radiusPtr, c0, c1);
        offsetPtr++;
        radiusPtr++;
    }
}

void Fx_DrawLensFlare(SVECTOR *pos, s32 alt)
{
    ColorSet colors = D_80017E24;
    DVECTOR screen;
    ShortSet offsets = D_80017E34;
    ShortSet radii = D_80017E44;
    s32 p;
    s32 flag;
    s16 sel;
    s16 dx;
    s16 dy;
    s32 dist;
    s32 root;
    s32 c0;
    s32 c1;
    s32 *colorPtr = colors.c;
    s16 *offsetPtr = offsets.v;
    s16 *radiusPtr = radii.v;

    if (D_80058DCA < 2) {
        sel = (alt != 0) << 1;
        if (RotTransPers(pos, &screen, &p, &flag) > 100) {
            D_8005B400.t[0] = 0;
            D_8005B400.t[1] = 0;
            D_8005B400.t[2] = 0;
            SetRotMatrix(&D_8005B400);
            SetTransMatrix(&D_8005B400);
            dx = D_8005C36A - screen.vx;
            dy = D_8005C36E - screen.vy;
            dist = Math_Sqrt(dx * dx + dy * dy) << 2;
            dist = ((dist << 3) - dist) >> 2;
            if ((u32)(dist - 1) < 0xFFE) {
                dist ^= 0xFFF;
                c0 = Gfx_ScaleColor(colorPtr[sel], dist);
                c1 = Gfx_ScaleColor(colorPtr[sel + 1], dist);
                Fx_DrawFlareChain(&screen, dx, dy, offsetPtr, radiusPtr, c0, c1);
            }
        }
    }
}
