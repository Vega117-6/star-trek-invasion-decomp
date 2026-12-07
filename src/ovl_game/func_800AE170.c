/** Fx_SpawnSparkBurst @ 0x800AE170 (GAME.OVL) [confirmed]
 * Verified: param_2 particles from Fx_AllocSpark at point param_1 (+0..+8), random short velocities
 * +0xC/+0xE/+0x10 +-param_3 (default 0x40), colour +0x1C..+0x1E from param_4 (special values: -1 = R Rand 80..FF
 * G 80 orange, -2 = G 80 B 80..FF, -3 = R 80 G 80..FF, -4 = grey 80..FF), per-frame decrement +0x21..+0x23 =
 * channel/param_5 (minimum 1; in 25% of cases halved, 25% divided by 4, longer life). 24 callers in the
 * decompiled code (previous note: Proj_DefaultImpact + 21 others, actually 23).
 */
#include "common.h"

typedef struct {
    s32 x, y, z;
    s16 vx, vy, vz;
    u8 pad12[0x0A];
    u8 r, g, b;
    u8 pad1F[2];
    u8 sr, sg, sb;
} Spark;
extern s32 g_RandomSeed;
extern Spark *Fx_AllocSpark(void);
#define RAND() (g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5))
void Fx_SpawnSparkBurst(s32 *pos, s32 count, s32 range, s32 mode, s32 div)
{
    u8 cp[4];
    s32 word;
    Spark *s;
    s32 i;
    s32 mask;
    s32 r, g, b;
    s32 kind;
    s32 one;
    s32 qr, qg, qb;
    s32 a0, a1, a2;

    if (range == 0) {
        range = 0x40;
    }
    mask = range * 2 - 1;
    for (i = 0; i < count; i++) {
        if (mode >= 0) {
            word = mode;
        } else {
            switch (mode) {
            case -1:
                *(u32 *)cp = 0x8080;
                cp[0] += RAND() & 0x7F;
                break;
            case -2:
                *(u32 *)cp = 0x808000;
                cp[2] += RAND() & 0x7F;
                break;
            case -3:
                *(u32 *)cp = 0x8080;
                cp[1] += RAND() & 0x7F;
                break;
            case -4:
                *(u32 *)cp = 0x808080;
                {
                    s32 n = RAND() & 0x7F;
                    cp[0] += n;
                    cp[1] += n;
                    cp[2] += n;
                }
                break;
            }
            word = *(u32 *)cp;
        }
        r = word & 0xFF;
        g = (word >> 8) & 0xFF;
        b = (word >> 16) & 0xFF;
        qr = r / div;
        qg = g / div;
        qb = b / div;
        s = Fx_AllocSpark();
        { s32 px = pos[0];
        a0 = RAND();
        s->x = px; }
        a1 = RAND();
        s->y = pos[1];
        a2 = RAND();
        s->z = pos[2];
        kind = RAND() & 3;
        s->vx = (a0 & mask) - range;
        s->r = r; s->g = g; s->b = b;
        s->vy = (a1 & mask) - range;
        s->vz = (a2 & mask) - range;
        s->sr = qr; s->sg = qg; s->sb = qb;
        if (kind == 3) {
            s->sr >>= 1;
            s->sg >>= 1;
            s->sb >>= 1;
        } else if (kind == 2) {
            s->sr >>= 2;
            s->sg >>= 2;
            s->sb >>= 2;
        }
        if (r != 0 && s->sr == 0) {
            s->sr = 1;
        }
        if (g != 0 && s->sg == 0) {
            s->sg = 1;
        }
        if (b != 0 && s->sb == 0) {
            s->sb = 1;
        }
    }
}
