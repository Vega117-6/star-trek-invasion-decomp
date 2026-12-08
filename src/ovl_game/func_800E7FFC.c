#include "common.h"
/** Beam_SpawnSparks @ 0x800E7FFC (GAME.OVL) [confirmed]
 * Two Fx_AllocSpark at random points of segment param_1..param_2 (t=r^2, r in 0..0x800), velocity +-100 per
 * axis, RGB color from param_3 in the same bytes +0x1C..0x1E of the spark; only caller Beam_UpdateHeldBeams.
 */

typedef struct {
    s32 x, y, z;
    s16 vx, vy, vz;
    u8 pad12[0xA];
    u8 r, g, b;
    u8 pad1F;
    u8 life;
    u8 f21;
    u8 sr, sg, sb;
} Spark;

extern Spark *Fx_AllocSpark();
extern s32 Math_RandRange(s32 lo, s32 hi);

void Beam_SpawnSparks(s32 *from, s32 *to, s32 color) {
    s32 n = 2;
    s32 dx = to[0] - from[0];
    s32 dy = to[1] - from[1];
    s32 dz = to[2] - from[2];
    s32 i = 0;
    Spark *s;
    s32 t;

    for (; i < n; ) {
        i++;
        s = Fx_AllocSpark();
        t = Math_RandRange(0, 0x800);
        t = (t * t) >> 12;
        s->x = from[0] + ((dx * t) >> 12);
        s->y = from[1] + ((dy * t) >> 12);
        s->z = from[2] + ((dz * t) >> 12);
        s->vx = Math_RandRange(-100, 100);
        s->vy = Math_RandRange(-100, 100);
        t = Math_RandRange(-100, 100);
        s->r = color >> 16;
        s->g = color >> 8;
        s->b = color;
        s->vz = t;
        s->life = 0;
        s->f21 = s->r >> 3;
        s->sr = s->g >> 3;
        s->sg = s->b >> 3;
        s->f21 = 8;
    }
}
