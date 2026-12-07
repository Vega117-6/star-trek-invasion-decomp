/** Ship_GetWeakPointMultiplier @ 0x80112580 (GAME.OVL) [confirmed]
 * Called by Ship_ApplyDamage with hull: class weak points (8005ca04 count, 8005ca0c record 0x2C: center short
 * +0/+2/+4, radius +8, multiplier +0xA, normal +0x18/+0x1A/+0x1C); a hit within the radius with dot(normal, hit
 * direction) < -500 gives the max multiplier, default 1.
 */
#include "common.h"

typedef struct WeakPoint {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 radius;
    s16 multiplier;
    u8 pad[0xC];
    s16 nx;
    s16 ny;
    s16 nz;
    u8 pad2[0xE];
} WeakPoint;

typedef struct ShipDef {
    u8 pad[0x54];
    s16 weakPointCount;
    u8 pad2[6];
    WeakPoint *weakPoints;
    u8 pad3[4];
} ShipDef;

typedef struct Ship {
    u8 pad0[0xD];
    s8 shift;
    u8 pad1[6];
    s32 pos[3];
    u8 pad2[0xEC];
    u8 matrix[0x54];
    s16 type;
} Ship;

extern ShipDef D_8005C9B0[];

extern void ApplyTransposeMatrixLV(void *, s32 *, s32 *);
extern s32 Math_ApproxDistance3(s32, s32, s32);
extern s32 Math_DotProduct(s32 *, s32 *);
extern void Math_NormalizeVector(s32 *, s32 *);

s16 Ship_GetWeakPointMultiplier(Ship *ship, s32 *target, s32 *dir) {
    s32 local[3];
    s32 delta[3];
    s32 normal[3];
    s32 localDir[3];
    ShipDef *def;
    WeakPoint *wp;
    s32 best;
    s32 i;

    def = &D_8005C9B0[ship->type];
    best = 1;
    if (def->weakPointCount == 0) {
        return 1;
    }
    local[0] = target[0] - ship->pos[0];
    local[1] = target[1] - ship->pos[1];
    local[2] = target[2] - ship->pos[2];
    ApplyTransposeMatrixLV(ship->matrix, local, local);
    if (ship->shift >= 0) {
        local[0] = local[0] >> ship->shift;
        local[1] = local[1] >> ship->shift;
        local[2] = local[2] >> ship->shift;
    } else {
        local[0] = local[0] << -ship->shift;
        local[1] = local[1] << -ship->shift;
        local[2] = local[2] << -ship->shift;
    }
    wp = def->weakPoints;
    for (i = 0; i < def->weakPointCount; i++, wp++) {
        s32 dx, dy, dz;
        dx = local[0] - wp->x;
        delta[0] = dx;
        dy = local[1] - wp->y;
        delta[1] = dy;
        dz = local[2] - wp->z;
        delta[2] = dz;
        if (abs(dx) < wp->radius && abs(dy) < wp->radius && abs(dz) < wp->radius
            && Math_ApproxDistance3(dx, dy, dz) < wp->radius) {
            normal[0] = wp->nx;
            normal[1] = wp->ny;
            normal[2] = wp->nz;
            ApplyTransposeMatrixLV(ship->matrix, dir, localDir);
            Math_NormalizeVector(localDir, localDir);
            if (Math_DotProduct(normal, localDir) < -500) {
                if (best < wp->multiplier) {
                    best = wp->multiplier;
                }
            }
        }
    }
    return best;
}
