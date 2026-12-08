#include "common.h"
/** Fx_DrawGlowRing @ 0x800327B4 (SLUS_009.24) [confirmed]
 * Verified: param_1=world position (int*), param_2=colour, param_3=number of segments, param_4/param_5=radii.
 * Zeroes translation (0x8005B414..1C), SetRotMatrix/SetTransMatrix(0x8005B400), relative vector to cam+8/C/10
 * rescaled with shift, RotTransPers for the centre; pixel radius = r*0x8005C370*0x37A>>2 / depth. Emits param_3
 * semi-transparent POLY_G4 (0x3A, tag len 8, 0x24 bytes each) with angle step 0x1000/param_3: vertices at radius
 * param_5 have colour param_2, those at radius param_4 are black (REVERSED from the previous note, which gave
 * the colour to the inner radius); Y of the radii halved (>>13 instead of >>12). Each segment goes to
 * Gfx_AddPrimByDepth with the centre's depth. Position from the GTE (one RotTransPers), outline from the CPU.
 * Callers: Fx_UpdatePulseRing, Borg_UpdateWavePhase (GAME 0x801074E8), Weapon_DrawProjectileEntity (GAME
 * 0x800B0288).
 */

typedef struct { s16 vx, vy, vz, pad; } SVec;
typedef struct { s32 vx, vy, vz, pad; } Vec;
typedef struct { s16 x, y; } SXY;
typedef struct { u8 pad[8]; s32 vx, vy, vz; } Camera;
typedef struct {
    u32 tag;
    u32 rgb0;
    SXY xy0;
    u32 rgb1;
    SXY xy1;
    u32 rgb2;
    SXY xy2;
    u32 rgb3;
    SXY xy3;
} PolyG4;

void SetRotMatrix(void *);
void SetTransMatrix(void *);
s32 RotTransPers(SVec *, SXY *, s32 *, s32 *);
int abs(int);
s32 rsin(s32);
s32 rcos(s32);
void Gfx_AddPrimByDepth(s32, void *);
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern Camera *D_80058C98;
extern s16 D_8005C370;
extern u8 *D_80056B18;

void Fx_DrawGlowRing(Vec *pos, u32 color, s32 count, s32 innerRadius, s32 outerRadius) {
    Vec delta;
    Vec prevInner;
    Vec prevOuter;
    Vec inner;
    Vec outer;
    SVec sv;
    SXY sxy;
    s32 p;
    s32 flag;
    s32 *mat;
    s32 shift;
    s32 bits;
    s32 z;
    s32 scale;
    s32 r0;
    s32 r1;
    s32 step;
    s32 angle;
    s32 i;
    PolyG4 *prim;

    mat = D_8005B414;
    *mat = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(mat - 5);
    SetTransMatrix(mat - 5);
    shift = 0;
    delta.vx = pos->vx - D_80058C98->vx;
    delta.vy = pos->vy - D_80058C98->vy;
    delta.vz = pos->vz - D_80058C98->vz;
    bits = abs(delta.vx) | abs(delta.vy) | abs(delta.vz);
    bits >>= 14;
    while (bits != 0) {
        bits >>= 1;
        shift++;
    }
    sv.vx = delta.vx >> shift;
    sv.vy = delta.vy >> shift;
    sv.vz = delta.vz >> shift;
    z = RotTransPers(&sv, &sxy, &p, &flag) << (shift + 2);
    if (!(flag & 0xFFFF0000)) if (z > 0) {
        scale = D_8005C370 * 890;
        r0 = innerRadius * scale >> 2;
        r0 /= z;
        step = (0x1000 / count) & 0xFFF;
        r1 = outerRadius * scale >> 2;
        r1 /= z;
        outer.vx = r1 * rsin(0) >> 12;
        outer.vy = r1 * rcos(0) >> 13;
        inner.vx = r0 * rsin(0) >> 12;
        inner.vy = r0 * rcos(0) >> 13;
        angle = 0;
        for (i = 0; i < count; i++) {
            prevInner.vx = inner.vx;
            prevInner.vy = inner.vy;
            prevOuter.vx = outer.vx;
            prevOuter.vy = outer.vy;
            angle += step;
            outer.vx = r1 * rsin(angle) >> 12;
            outer.vy = r1 * rcos(angle) >> 13;
            inner.vx = r0 * rsin(angle) >> 12;
            inner.vy = r0 * rcos(angle) >> 13;
            prim = (PolyG4 *)D_80056B18;
            prim->xy0.x = sxy.x + prevOuter.vx;
            prim->xy0.y = sxy.y + prevOuter.vy;
            prim->xy1.x = sxy.x + outer.vx;
            prim->xy1.y = sxy.y + outer.vy;
            prim->xy2.x = sxy.x + prevInner.vx;
            prim->xy2.y = sxy.y + prevInner.vy;
            prim->xy3.x = sxy.x + inner.vx;
            prim->xy3.y = sxy.y + inner.vy;
            D_80056B18 = (u8 *)(prim + 1);
            ((u8 *)prim)[3] = 8;
            prim->rgb0 = color;
            prim->rgb1 = color;
            prim->rgb2 = 0;
            prim->rgb3 = 0;
            ((u8 *)prim)[7] = 0x3A;
            Gfx_AddPrimByDepth(z, prim);
        }
    }
}
