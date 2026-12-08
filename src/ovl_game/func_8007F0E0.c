#include "common.h"
/** Ai_SteerTowards @ 0x8007F0E0 (GAME.OVL) [confirmed]
 * Ai_ComputeBearing toward param_2 (or toward the avoidance point ext+0x128 if obj+0x100&4), writes
 * ext+0x40/+0x44 (yaw and pitch error), with param_3 calls Ai_TurnTowardsBearing; returns true if
 * |errors|>>param_4 == 0 (aligned). 13 callers.
 */

typedef struct ShipType { u8 pad0[0x10]; s32 maxSpeed; u8 pad14[0x30]; } ShipType;
typedef struct Body {
    u8 pad0[0x28]; s32 speed; u8 pad2c[0x14]; s32 yaw; s32 pitch;
    u8 pad48[0x80]; s16 type; u8 padCA[0x5E]; u8 bearingSrc[1];
} Body;
typedef struct Ship {
    Body *body; u8 pad4[0xF8]; s32 flags; s32 flags2;
} Ship;

s32 Ai_ComputeBearing(Ship *, void *, s32);
s32 Ai_TurnTowardsBearing(Ship *, ShipType *, s32);
extern ShipType *D_8011C2FC;
extern s32 D_8011B40C;
extern s32 D_8011B410;

s32 Ai_SteerTowards(Ship *ship, void *target, u8 turn, u16 shift, s32 extra) {
    Body *body = ship->body;
    ShipType *st = &D_8011C2FC[body->type];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 result;
    Body *body2;

    if (!(ship->flags2 & 4)) {
        Ai_ComputeBearing(ship, target, extra);
    } else {
        Ai_ComputeBearing(ship, body->bearingSrc, 0);
        if (ship->flags & 0x100000) {
            c = D_8011B40C;
            d = D_8011B410;
            if (c < 0) {
                c = -c;
            }
            if (d < 0) {
                d = -d;
            }
            if (c + d < 0x12D) {
                ship->body->speed = st->maxSpeed;
            } else {
                ship->body->speed = st->maxSpeed >> 1;
            }
        }
    }
    ship->body->yaw = D_8011B40C;
    ship->body->pitch = D_8011B410;
    if (turn) {
        Ai_TurnTowardsBearing(ship, st, 0);
    }
    body2 = ship->body;
    a = __builtin_abs(body2->yaw);
    result = 0;
    if ((a >> shift) == 0) {
        a = body2->pitch;
        if (a < 0) {
            a = -a;
        }
        a = a >> shift;
        result = a == 0;
    }
    return result;
}
