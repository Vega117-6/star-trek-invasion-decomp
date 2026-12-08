#include "common.h"
/** Fx_UpdatePulseRing @ 0x80027454 (SLUS_009.24) [confirmed]
 * callback +0x48: with life <0x40 scales colour +0x54 by life/64; calls Fx_DrawGlowRing(obj pos +0x14, colour,
 * 0x20 segments, radius +0x58>>8, radius +0x5C>>8) (semi-transparent POLY_G4, see that function); only with
 * 0x80058DCC==0 adds +0x60/+0x64 to the radii, decrements life and at <=0 calls destructor +0x4C; as an update
 * callback it draws once per frame; no direct caller.
 */

typedef struct PulseMotion {
    u32 color;   /* 0x54 */
    s32 x;       /* 0x58 */
    s32 y;       /* 0x5C */
    s32 dx;      /* 0x60 */
    s32 dy;      /* 0x64 */
    s32 life;    /* 0x68 */
} PulseMotion;

typedef struct PulseRing {
    u8 unk00[0x14];
    u8 glow[0x38];                 /* 0x14: passato a Fx_DrawGlowRing */
    void (*onFinish)(void *);      /* 0x4C */
    s32 unk50;                     /* 0x50 */
    PulseMotion motion;            /* 0x54 */
} PulseRing;

extern s16 D_80058DCC;
s32 Fx_DrawGlowRing(void *, u32, s32, s32, s32);

void Fx_UpdatePulseRing(PulseRing *self) {
    PulseMotion *motion = &self->motion;
    s32 life = motion->life;
    s32 color;

    if (life < 0x40) {
        s32 tint = motion->color;
        s32 r = (tint & 0xFF) * life;
        s32 g = ((tint & 0xFF00) >> 8) * life;
        s32 b = (((u32)tint >> 16) & 0xFF) * life;
        r >>= 6;
        g >>= 6;
        b >>= 6;
        g = r + (g << 8);
        color = g + (b << 16);
    } else {
        color = motion->color;
    }
    Fx_DrawGlowRing((u8 *)self + 0x14, color, 0x20, motion->x >> 8, motion->y >> 8);
    if (D_80058DCC == 0) {
        s32 x = motion->x;
        s32 dx = motion->dx;
        s32 y = motion->y;
        s32 dy = motion->dy;
        s32 l;
        motion->x = x + dx;
        motion->y = y + dy;
        l = motion->life - 1;
        motion->life = l;
        if (l <= 0) {
            self->onFinish(self);
        }
    }
}
