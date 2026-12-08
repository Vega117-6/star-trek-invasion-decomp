#include "common.h"
/** Fx_AnimateEnergyNet @ 0x80101364 (GAME.OVL) [confirmed]
 * Called from Boss_Update (800fe778). For 64 vertices: if counter +0x740 reaches period +0x700, new random
 * period (xorshift & 0x3f), counter 0, copies the current displacement (3 shorts at +0x400, stride 6) into
 * +0x580 and generates the new displacement = ((rnd&0x1ff)-0x100)*(weight(+0x8c0)*0x17>>5) for x,y,z; otherwise
 * counter+1. Fx_DrawEnergyNet interpolates between the two.
 */

typedef struct S6 {
    s16 x, y, z;
} S6;

typedef struct EnergyNet {
    u8 pad[0x400];
    S6 a[64];
    S6 b[64];
    u8 target[64];
    u8 counter[64];
    u8 pad2[0x140];
    u8 amp[64];
} EnergyNet;

extern EnergyNet *D_8011FC9C;
extern s32 D_8005695C;

void Fx_AnimateEnergyNet(void) {
    EnergyNet *net;
    u16 i;
    S6 tmp;
    s32 scale;
    S6 *pa;
    S6 *pb;
    u8 *pt;
    u8 *pc;
    u8 *pamp;

    net = D_8011FC9C;
    pa = net->a;
    pb = net->b;
    pt = net->target;
    pc = net->counter;
    pamp = net->amp;
    for (i = 0; i < 64; pa++, pb++, pt++, i++, pc++) {
        if (*pc == *pt) {
            D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            *pt = D_8005695C & 0x3F;
            *pc = 0;
            scale = pamp[i];
            scale = scale * 23 >> 5;
            tmp = *pb;
            *pb = *pa;
            D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            pa->x = ((D_8005695C & 0x1FF) - 0x100) * scale;
            D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            pa->y = ((D_8005695C & 0x1FF) - 0x100) * scale;
            D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            pa->z = ((D_8005695C & 0x1FF) - 0x100) * scale;
        } else {
            *pc = *pc + 1;
        }
    }
}
