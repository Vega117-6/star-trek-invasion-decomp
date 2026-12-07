/** Ai_TurnTowardTarget @ 0x800BDC8C (GAME.OVL) [confirmed]
 * If the ship has speed and the target is ahead (dot >= 3000, or 500 if obj+0x100&8 is off) blends the forward
 * axis and the 'up' axis toward the target in steps >>5 and rebuilds matrix obj+0x10C (Math_LookAtMatrix): an
 * aiming aid that turns the nose. Callers Ai_FindObstacle and Ai_UpdateCombat.
 */
#include "common.h"

typedef struct ShipDef { u8 pad[0x2C]; s32 f2C; } ShipDef;
typedef struct Ship {
    ShipDef *def;
    u8 pad04[0x10];
    s32 pos[3];
    u8 pad20[0xE0];
    u32 flags;
    u8 pad104[8];
    s16 m[9];
} Ship;

void Math_NormalizeVector(s32 *dst, s32 *src);
s32 Math_DotProduct(s32 *a, s32 *b);
void Math_LookAtMatrix(s32 *a, s32 *b, s16 *m);
extern s16 D_8011E164;
extern Ship *D_80115ED4;

s32 Ai_TurnTowardTarget(Ship *ship, Ship *target) {
    s32 a[3];
    s32 d[3];
    s32 b[3];
    s32 c[3];
    s32 *dp;
    s32 thr;
    s32 dot;

    if (ship->def->f2C == 0) {
        return 0;
    }
    dp = d;
    d[0] = target->pos[0] - ship->pos[0];
    d[1] = target->pos[1] - ship->pos[1];
    d[2] = target->pos[2] - ship->pos[2];
    Math_NormalizeVector(dp, dp);
    a[0] = ship->m[2];
    a[1] = ship->m[5];
    a[2] = ship->m[8];
    dot = Math_DotProduct(a, dp);
    thr = 3000;
    if (!(ship->flags & 8)) {
        thr = 500;
    }
    if (dot >= thr) {
        b[0] = ship->m[0];
        b[1] = ship->m[3];
        b[2] = ship->m[6];
        if (Math_DotProduct(b, dp) < 0) {
            b[0] = -b[0];
            b[1] = -b[1];
            b[2] = -b[2];
        }
        a[0] += (a[0] - b[0]) >> 5;
        a[1] += (a[1] - b[1]) >> 5;
        a[2] += (a[2] - b[2]) >> 5;
        Math_NormalizeVector(a, a);
        if (D_8011E164 == 0 || target != D_80115ED4) {
            c[0] = -ship->m[1];
            c[1] = -ship->m[4];
            c[2] = -ship->m[7];
            if (Math_DotProduct(c, dp) < 0) {
                c[0] = -c[0];
                c[1] = -c[1];
                c[2] = -c[2];
            }
        } else {
            c[0] = target->m[1];
            c[1] = target->m[4];
            c[2] = target->m[7];
        }
        a[0] += (a[0] - c[0]) >> 5;
        a[1] += (a[1] - c[1]) >> 5;
        a[2] += (a[2] - c[2]) >> 5;
        Math_NormalizeVector(a, a);
        c[0] = -ship->m[1];
        c[1] = -ship->m[4];
        c[2] = -ship->m[7];
        Math_LookAtMatrix(a, c, ship->m);

        return 1;
    }
    return 0;
}
