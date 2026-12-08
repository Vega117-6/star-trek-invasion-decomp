#include "common.h"
/** Vortex_SwirlParticle @ 0x800FC67C (GAME.OVL) [confirmed]
 * Adds to the velocity (2 shorts) the tangential component (-y,x)>>(s-1) and a term from the 32x32 table of
 * short pairs at DAT_80056BF4 indexed by |x|,|y| reduced below 32 with signs; only caller Vortex_UpdateParticles
 * (s=4).
 */

extern s16 *D_80056BF4;

void Vortex_SwirlParticle(s16 *vec, u16 *pos, s32 shift) {
    volatile s32 v[3];
    s32 y, t, u, x1, y1, x2, y2, z;
    s32 signX;
    s32 signY;
    s16 *entry;

    v[0] = -vec[0];
    y = -vec[1];
    v[1] = y;
    v[2] = -vec[2];

    pos[0] = pos[0] - (y >> (shift - 1));
    pos[1] = pos[1] + (v[0] >> (shift - 1));

    t = v[0];
    signX = 1;
    if (t < 0) {
        signX = -1;
        v[0] = -t;
    }
    u = v[1];
    signY = -1;
    if (u < 0) {
        signY = 1;
        v[1] = -u;
    }
    x1 = v[0];
    y1 = v[1];
    while ((x1 | y1) >= 0x20) {
        x2 = x1 >> 1;
        x1 = x2;
        y2 = y1 >> 1;
        y1 = y2;
        ((s32 *)v)[0] = x1;
        ((s32 *)v)[1] = y1;
    }
    x2 = v[1];
    z = v[0];

    entry = D_80056BF4 + ((x2 << 5) + z) * 2;
    y2 = entry[0];
    pos[0] = pos[0] - ((y2 * signX * 4) >> shift);
    pos[1] = pos[1] - ((entry[1] * signY * 4) >> shift);
}
