/** Trail_AddPoint @ 0x800D82B0 (GAME.OVL) [confirmed]
 * Writes at the head of the 15-point ring (stride 12 bytes from trail+0x34: 3 shorts of position relative to
 * origin +8/+0xc/+0x10 and 3 shorts of velocity from param_3) at index +0x1a (then incremented modulo 15); if a
 * component exceeds 0x3fff it recenters the origin and subtracts the offset from all 15 points; grows length
 * +0x18 up to 15 and recomputes color +0x20 = step(+0x24 = target color +0x1c / length)*length with code byte
 * +0x23=0x3e (semi-transparent POLY_GT4: 0x3c|2). Only caller Proj_UpdateClass9 (80073fc0).
 */
#include "common.h"

typedef struct TrailPoint {
    s16 x, y, z;
    s16 vx, vy, vz;
} TrailPoint;

typedef struct Trail {
    u8 pad0[8];
    s32 originX;
    s32 originY;
    s32 originZ;
    u8 pad14[4];
    s16 count;
    s16 head;
    u8 baseR, baseG, baseB;
    u8 pad1F;
    u8 colorR, colorG, colorB, colorA;
    u8 stepR, stepG, stepB, stepA;
    u8 pad28[12];
    TrailPoint points[15];
} Trail;

void Trail_AddPoint(Trail *t, s32 *pos, s32 *vel) {
    TrailPoint *p = &t->points[t->head];
    s32 i;

    p->x = pos[0] - t->originX;
    p->y = pos[1] - t->originY;
    p->z = pos[2] - t->originZ;
    p->vx = vel[0];
    p->vy = vel[1];
    p->vz = vel[2];
    if ((__builtin_abs(p->x) | __builtin_abs(p->y) | __builtin_abs(p->z)) >= 0x4000) {
        s16 d[3];
        d[0] = pos[0] - t->originX;
        d[1] = pos[1] - t->originY;
        d[2] = pos[2] - t->originZ;
        p = t->points;
        for (i = 0; i < 15; i++) {
            p->x -= d[0];
            p->y -= d[1];
            p->z -= d[2];
            p++;
        }
        t->originX += d[0];
        t->originY += d[1];
        t->originZ += d[2];
    }
    t->head++;
    if (t->head >= 15) {
        t->head -= 15;
    }
    if (t->count < 15) {
        t->count++;
        t->stepR = t->baseR / t->count;
        t->stepG = t->baseG / t->count;
        t->stepB = t->baseB / t->count;
        t->stepA = 0;
        t->colorR = t->stepR * t->count;
        t->colorA = 0x3E;
        t->colorG = t->stepG * t->count;
        t->colorB = t->stepB * t->count;
    }
}
