/** Ai_SteerAndCheckAligned @ 0x800C00BC (GAME.OVL) [confirmed]
 * Ai_SteerTowards toward the point passing the target's matrix (updates 8011B414/18), then compares errors with
 * 0x78 and with ratan2(15000,dist) and updates the counter ext+0x82 (+-150) by how much the target is aiming at
 * the ship; returns alignment (0/1). Sole caller Ai_UpdateCombat.
 */
#include "common.h"

typedef struct ShipData {
    u8 pad[0x82];
    s16 turnRate;
} ShipData;

typedef struct Ship {
    ShipData *data;
    u8 pad[0xD4];
    u8 *steer;
} Ship;

typedef struct BearingInfo { s32 distance; s32 yaw; s32 pitch; s32 seenYaw; s32 seenPitch; } BearingInfo;
extern BearingInfo g_BearingDistance;

s32 ratan2(s32, s32);
void Ai_SteerTowards(Ship *, void *, s32, s32, u8 *);

s32 Ai_SteerAndCheckAligned(Ship *ship, void *target) {
    s32 limit;
    s32 aligned;
    s32 score;
    s32 v;
    s32 tmp;

    Ai_SteerTowards(ship, target, 0, 0, ship->steer + 0x10C);
    score = 0;
    limit = ratan2(0x3A98, g_BearingDistance.distance);
    v = g_BearingDistance.yaw;
    limit = __builtin_abs(limit);
    v = __builtin_abs(v);
    if (v < 0x78) {
        aligned = 1;
        if (__builtin_abs(g_BearingDistance.pitch) < 0x78) {
            score = 2;
            goto seen;
        }
    }
    aligned = 0;
    if (__builtin_abs(g_BearingDistance.yaw) < limit) {
        if (__builtin_abs(g_BearingDistance.pitch) < limit) {
            { score++; v = 0; }
        }
    }
seen:
    if (__builtin_abs(g_BearingDistance.seenYaw) < 0x78) {
        if (__builtin_abs(g_BearingDistance.seenPitch) < 0x78) {
            score -= 2;
            goto done;
        }
    }
    if (__builtin_abs(g_BearingDistance.seenYaw) < limit) {
        if (__builtin_abs(g_BearingDistance.seenPitch) < limit) {
            { score--; v = 0; }
        }
    }
done:
    if (score == 0) {
        s16 t = ship->data->turnRate;
        if (t > 0) {
            ship->data->turnRate = t - 1;
        } else if (t < 0) {
            ship->data->turnRate = t + 1;
        }
    } else {
        s16 t;
        ship->data->turnRate += score;
        t = ship->data->turnRate;
        if (t >= 0x97) {
            ship->data->turnRate = 0x96;
        } else if (t < -0x96) {
            ship->data->turnRate = -0x96;
        }
    }
    return aligned;
}
