/** Tractor_InitBeamStrip @ 0x800A8438 (GAME.OVL) [confirmed]
 * Fills the beam structure: +0 source, +4 target, max width +0x7a = 0x398/7 strips if the target is the player
 * (80058c98+4), otherwise 0xaf0/8; +0x82 = dist/3000 or /6000 (min 2), colour +0x10 0x600060 (0x53900 if
 * +0xfc&0x4000) and strip colours from 80116b10/80116b20.
 */
#include "common.h"

typedef struct Ship {
    u8 pad0[0xFC];
    u32 flags;
} Ship;

typedef struct Camera {
    s32 pad0;
    s32 id;
} Camera;

typedef struct BeamStrip {
    Ship *ship;
    s32 id;
    void (*cb0)(void);
    void (*cb1)(void);
    s32 color;
    s32 palette[8];
    u8 pad34[0x10];
    s16 posA[8];
    s16 posB[8];
    s16 posC[8];
    u8 pad74[4];
    s16 life;
    s16 range;
    s16 curA;
    s16 curB;
    s16 curC;
    s16 segments;
    s16 numA;
    s16 count;
} BeamStrip;

s32 Math_RandRange(s32, s32);
s32 Math_RandRangeSigned(s32, s32);
extern void Callback_Nop(void);
extern s32 D_80116B10[];
extern s32 D_80116B20[];
extern Camera *g_CurrentCamera[];

void Tractor_InitBeamStrip(Ship *ship, s32 id, BeamStrip *strip, s32 n) {
    s32 spawnMin;
    s32 spawnMax;
    s32 spread;
    s32 i;
    s32 j;
    s32 base;
    s16 r;
    s32 color;
    s32 *baseA;
    s32 *baseB;

    strip->ship = ship;
    strip->id = id;
    strip->life = 100;
    j = 0;
    baseA = D_80116B10;
    baseB = D_80116B20;
    if (g_CurrentCamera[0]->id == id) {
        spread = 0x25;
        spawnMin = 0x1B;
        spawnMax = 0x4F;
        strip->range = 0x398;
        strip->numA = 5;
        strip->count = 7;
        strip->segments = n / 3000;
    } else {
        spread = 0xC8;
        spawnMin = 0x37;
        spawnMax = 0x9E;
        strip->range = 0xAF0;
        strip->numA = 2;
        strip->count = 8;
        strip->segments = n / 6000;
    }
    if (strip->segments < 2) {
        strip->segments = 2;
    }
    if (ship->flags & 0x4000) {
        strip->color = 0x53900;
    } else {
        strip->color = 0x600060;
    }
    strip->curA = 0;
    strip->curB = 7;
    strip->curC = 0;
    for (i = 0; i < strip->count; i++) {
        base = spread + Math_RandRange(-spread >> 1, spread * 8);
        r = Math_RandRange(-strip->range, strip->range - base);
        strip->posA[i] = r;
        strip->posB[i] = r + base;
        strip->posC[i] = Math_RandRangeSigned(spawnMin, spawnMax);
        if (ship->flags & 0x4000) {
            color = baseB[j];
        } else {
            color = baseA[j];
        }
        j++;
        if (j >= 4) {
            j = base = 0;
        }
        strip->palette[i] = color;
    }
    strip->cb0 = Callback_Nop;
    strip->cb1 = Callback_Nop;
}
