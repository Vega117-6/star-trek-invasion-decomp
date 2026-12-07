/** Ai_MoveShip @ 0x8007E40C (GAME.OVL) [confirmed]
 * Throttle: ext+0x2C toward ext+0x28 by +0x14 (rising) or -0x1C (falling) per type; then Ai_TurnTowardsBearing
 * and advances obj+0x14..0x1C along the Z column of the matrix (obj+0x110/0x116/0x11C) by vel>>8; flag +0x100&4
 * handles avoidance (ends at distance <0x5DC or after 0x1C2 frames), flag &0x80 roll. 15 callers.
 */
#include "common.h"

typedef struct ShipType {
    u8 pad0[0x14];
    s32 accel;
    u8 pad18[4];
    s32 decel;
    u8 pad20[0x44 - 0x20];
} ShipType;

typedef struct State {
    u8 pad0[0x28];
    s32 targetSpeed;
    s32 speed;
    u8 pad30[0xC8 - 0x30];
    s16 type;
    u8 padCA[0x128 - 0xCA];
    s32 destX;
    s32 destY;
    s32 destZ;
    u8 pad134[0x140 - 0x134];
    s32 f140;
    u8 pad144[2];
    u16 counter;
} State;

typedef struct Ship {
    State *state;
    u8 pad4[0x14 - 4];
    s32 x, y, z;
    u8 pad20[0x100 - 0x20];
    u32 flags;
    u8 pad104[0x110 - 0x104];
    s16 dirX;
    u8 pad112[4];
    s16 dirY;
    u8 pad118[4];
    s16 dirZ;
} Ship;

extern ShipType *D_8011C2FC;

void Ai_TurnTowardsBearing(Ship *, ShipType *, s32);
s32 Math_ApproxDistance3(s32, s32, s32);
void Ai_StopAvoidance(Ship *);
void Ai_UpdateRollManeuver(Ship *, s32, ShipType *, s32, s32);

void Ai_MoveShip(Ship *ship, s32 arg1) {
    State *st;
    ShipType *type;
    s32 speed;
    s32 target;
    s32 z;
    s32 a0;
    s32 v0;
    State *st2;

    st = ship->state;
    speed = st->speed;
    target = st->targetSpeed;
    type = &D_8011C2FC[st->type];
    if (speed < target) {
        st->speed = speed + type->accel;
        st2 = ship->state;
        v0 = st2->speed;
        a0 = st2->targetSpeed;
        if (a0 < v0) {
            st2->speed = a0;
        }
    } else if (target < speed) {
        st->speed = speed - type->decel;
        st2 = ship->state;
        v0 = st2->speed;
        a0 = st2->targetSpeed;
        if (v0 < a0) {
            st2->speed = a0;
        }
    }
    Ai_TurnTowardsBearing(ship, type, arg1);
    ship->x += (ship->dirX * (ship->state->speed >> 8)) >> 12;
    ship->y += (ship->dirY * (ship->state->speed >> 8)) >> 12;
    z = ship->z + ((ship->dirZ * (ship->state->speed >> 8)) >> 12);
    ship->z = z;
    if (ship->flags & 4) {
        if (Math_ApproxDistance3(ship->state->destX - ship->x, ship->state->destY - ship->y, ship->state->destZ - z) < 0x5DC
            || ship->state->counter++ >= 0x1C2) {
            Ai_StopAvoidance(ship);
        }
    }
    if (ship->flags & 0x80) {
        Ai_UpdateRollManeuver(ship, ship->state->f140, type, 0, 1);
    }
}
