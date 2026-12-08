#include "common.h"
/** Ai_TurnAxis @ 0x8007F270 (GAME.OVL) [confirmed]
 * Updates the turn rate ext+0x34/0x38/0x3C: accelerates by type+0x1A up to type+0x18 (or ext+0x184/0x186 if
 * obj+0x104&0x2000000, or obj+0x54+0x24/0x26) and brakes when v²/acc >= residual angle*256; then Math_ClampAbs
 * subtracts the step from the error. Called by Ai_TurnTowardsBearing, Ai_FollowPath, Ai_ComputePathTurnRates.
 */

typedef struct TurnState {
    u8 pad0[0x12];
    u8 active;
    u8 pad13[0x24 - 0x13];
    s16 maxSpeed;
    s16 accel;
    u8 pad28[0x48 - 0x28];
    s32 rate48;
    s32 rate4C;
    s32 acc50;
    s32 acc54;
} TurnState;

typedef struct TurnAux {
    u8 pad0[0x18];
    s16 maxSpeed;
    s16 accel;
} TurnAux;

typedef struct TurnInfo {
    u8 pad0[0x184];
    s16 maxSpeed;
    s16 accel;
} TurnInfo;

typedef struct TurnShip {
    TurnInfo *info;
    u8 pad4[0xE - 4];
    s16 axis;
    u8 pad10[0xFC - 0x10];
    s32 flags;
    u8 pad100[4];
    s32 flags2;
} TurnShip;

extern s32 Math_ClampAbs(s32 value, s32 limit);

void Ai_TurnAxis(TurnShip *ship, s32 *step, s32 *remain, s16 *out, TurnAux *aux, TurnState *state) {
    s32 maxSpeed;
    s32 accel;
    s32 rem;
    s32 speed;
    s32 v;
    s32 turns;
    s32 lim;

    if (state != 0) {
        if ((ship->flags & 0x100000) && state->active) {
            *step = 0;
            if (out == &ship->axis) {
                state->acc50 += state->rate48;
                while (state->acc50 >= 0x100) {
                    *step += 0x100;
                    state->acc50 -= 0x100;
                }
            } else {
                state->acc54 += state->rate4C;
                while (state->acc54 >= 0x100) {
                    *step += 0x100;
                    state->acc54 -= 0x100;
                }
            }
            turns = *step >> 8;
            if (turns != 0) {
                goto clamp;
            }
            *step = 0;
            return;
        }
        maxSpeed = state->maxSpeed;
        accel = state->accel;
    } else if (!(ship->flags2 & 0x2000000)) {
        maxSpeed = aux->maxSpeed;
        accel = aux->accel;
    } else {
        maxSpeed = ship->info->maxSpeed;
        accel = ship->info->accel;
    }
    rem = *remain;
    if (rem != 0) {
        speed = *step;
        v = (speed * speed) / accel;
        if (v < __builtin_abs(rem << 8)) {
            *step = speed + accel;
            if (maxSpeed < *step) {
                *step = maxSpeed;
            }
        } else if (accel < speed) {
            *step = speed - accel;
            if (*step < accel) {
                *step = accel;
            }
        } else {
            *step = accel;
        }
        turns = *step >> 8;
        if (turns != 0) {
clamp:
            *out = Math_ClampAbs(*remain, turns);
            *remain -= (s16)*out;
        }
    } else {
        *step = 0;
    }
}
