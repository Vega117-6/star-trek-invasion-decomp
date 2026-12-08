#include "common.h"
/** Ai_UpdateCombat @ 0x800BDFD4 (GAME.OVL) [confirmed]
 * Read and disassembled 800BEA6C..800BEE64: state machine ext+0x80 (jump table 8006CA14, 19 entries): 0 pursuit
 * (if distance 8011B408 < 25000, or 2*radius for capitals, Ai_ChooseEvasion), 6 break-off with random
 * perturbation, 0xC/0xD/0xE/0xF braking and avoidance, 0x10 behind the target (Ai_StartGetBehind), 0x11
 * approach, 0x12 roll (obj+0x7C/0x80); sub-timer ext+0x84, next state ext+0x86; fires with Ai_TryFireAtTarget.
 */

/* Ai_UpdateCombat (GAME.OVL 0x800BDFD4, 959 instructions).
 * - rotation matrix at +0x10C;
 * - `near` (20000/40000, distance from the player) is separate from `range` (25000 or radius*2, must stay in $s6);
 * - `type` is computed before reading `ship->target`. */
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

typedef struct ShipType {
    u8 pad0[0x10];
    s32 speed;          /* 0x10 */
    u8 pad14[0x10];
    u32 actionMask;     /* 0x24 */
    u8 pad28[0x1C];
} ShipType;             /* 0x44 */

struct Ship;

typedef struct Leash {
    u8 pad0[0x1C];
    struct Ship *anchor; /* 0x1C */
} Leash;

typedef struct ShipExt {
    u8 pad0[0x28];
    s32 throttle;       /* 0x28 */
    s32 hull;           /* 0x2C */
    s32 hullMax;        /* 0x30 */
    u8 pad34[0xC];
    s32 steerX;         /* 0x40 */
    s32 steerY;         /* 0x44 */
    u8 pad48[0x8];
    s32 group;          /* 0x50 */
    u8 pad54[0x2C];
    s16 combatState;    /* 0x80 */
    s16 underFire;      /* 0x82 */
    s16 stateTimer;     /* 0x84 */
    s16 nextState;      /* 0x86 */
    u8 pad88[0x40];
    s16 typeIndex;      /* 0xC8 */
    u8 padCA[0x7A];
    u16 combatFrames;   /* 0x144 */
    u16 pad146;
    u16 leashRadius;    /* 0x148 */
    u8 forceSecondary;  /* 0x14A */
    u8 pad14B;
    Leash *leash;       /* 0x14C */
    u8 pad150[0x18];
    s32 suspended;      /* 0x168 */
    u8 pad16C[0x6];
    s16 cloakOffsX;     /* 0x172 */
    s16 cloakOffsY;     /* 0x174 */
    s16 cloakOffsZ;     /* 0x176 */
} ShipExt;

typedef struct Ship {
    ShipExt *ext;       /* 0x00 */
    u8 pad4[0x8];
    s8 alive;           /* 0x0C */
    s8 team;            /* 0x0D */
    u8 padE[0x4];
    s16 roll;           /* 0x12 */
    VECTOR pos;         /* 0x14 */
    u8 pad24[0x58];
    s32 cloakTimer;     /* 0x7C */
    s32 rollSpeed;      /* 0x80 */
    u8 pad84[0x1C];
    VECTOR formationPos; /* 0xA0 */
    u8 padB0[0x28];
    struct Ship *target; /* 0xD8 */
    u8 padDC[0x1C];
    s32 radius;         /* 0xF8 */
    u32 flagsFC;        /* 0xFC */
    u32 flags100;       /* 0x100 */
    u32 flags104;       /* 0x104 */
    u8 pad108[0x4];
    MATRIX rot;         /* 0x10C */
} Ship;

typedef struct { u8 pad0[4]; Ship *player; } Camera;

extern s32 g_RandomSeed;
extern s32 g_FrameCounter;
extern Camera *g_CurrentCamera[];
extern Ship *g_PlayerShips[2];
extern s32 g_BearingDistance[];
extern s32 g_BearingYaw;
extern s32 g_BearingPitch;
extern s32 g_BearingSeenYaw;
extern s32 g_BearingSeenPitch;
extern ShipType *g_ShipTypes;
extern s16 g_TurretMode;

void Ai_SteerTowards(Ship *ship, VECTOR *point, s32 a, s32 b, s32 c);
s32 Ship_GetDistance(Ship *a, Ship *b);
s32 Ship_GetDistanceInRadii(Ship *a, Ship *b);
void Ai_StartRollMatch(Ship *ship, Ship *target);
void Math_NormalizeVector(VECTOR *in, VECTOR *out);
s32 Math_DotProduct(VECTOR *a, VECTOR *b);
void Ai_StartEvade(Ship *ship, Ship *target, s32 a, s32 b);
void Ai_RaiseChasedEvent(Ship *ship, Ship *target);
s32 Ai_RunRandomActionByMask(Ship *ship, ShipType *type, s32 mask);
void Ai_ComputeBearing(Ship *ship, VECTOR *point, s32 a);
void Ai_TryFireAtTarget(Ship *ship, s32 range, s32 arc, Ship *target);
void Vec3_Sub(VECTOR *out, VECTOR *a, VECTOR *b);
void Ai_SetEvadeWaypoint(Ship *ship, VECTOR *point, s32 dist, s32 mask);
void Ai_StopAvoidance(Ship *ship);
s32 Ai_EngageNearestEnemy(s32 group, s32 a);
s32 Ai_TryRetargetFromOrder(Ship *ship);
void Math_SetIdentityMatrix(MATRIX *m);
void Math_RotateMatrixX(MATRIX *in, MATRIX *out, s32 angle);
void ApplyMatrixLV(MATRIX *m, VECTOR *in, VECTOR *out);
s32 Ai_SteerAndCheckAligned(Ship *ship, VECTOR *point);
s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);
void Ai_TurnTowardTarget(Ship *ship, Ship *player);
s32 Math_RandRange(s32 lo, s32 hi);
s32 Math_RandRangeSigned(s32 lo, s32 hi);
void Ai_ChooseEvasion(Ship *ship);
void Ai_StartGetBehind(Ship *ship, Ship *target);
void Ai_MoveShip(Ship *ship, s32 a);

#define AI_RAND() (g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5))

void Ai_UpdateCombat(Ship *ship) {
    Ship *target;
    Ship *player;
    ShipType *type;
    s16 *state;
    s32 dot;
    s32 range;
    s32 near;
    s32 aligned;
    s32 dist;
    s32 dist2;
    s32 ok;
    VECTOR vec;
    VECTOR dir;
    MATRIX m;

    ship->ext->combatFrames++;
    ship->flags100 |= 0x40;
    if (ship->flags104 & 0x200) {
        return;
    }
    type = &g_ShipTypes[ship->ext->typeIndex];
    target = ship->target;
    if (target == NULL) {
        Ai_TryRetargetFromOrder(ship);
        return;
    }

    if ((target->flagsFC & 0x10) || (target->ext != NULL && target->ext->suspended != 0)) {
        vec.vx = target->pos.vx;
        vec.vy = target->pos.vy;
        vec.vz = target->pos.vz;
        if ((g_FrameCounter & 0xFF) <= 0x80) {
            vec.vx += (target->rot.m[0][2] * 100000) >> 12;
            vec.vy += (target->rot.m[1][2] * 100000) >> 12;
            vec.vz += (target->rot.m[2][2] * 100000) >> 12;
        } else {
            vec.vx += (-target->rot.m[0][2] * 100000) >> 12;
            vec.vy += (-target->rot.m[1][2] * 100000) >> 12;
            vec.vz += (-target->rot.m[2][2] * 100000) >> 12;
        }
        ship->ext->hull = type->speed;
        Ai_SteerTowards(ship, &vec, 0, 0, 0);
        goto move;
    }

    if (ship->flags100 & 0x1000000) {
        Ai_SteerTowards(ship, &target->pos, 1, 0, 0);
        if (Ship_GetDistance(ship, target) < 1500) {
            ship->ext->throttle = 0;
        }
        goto move;
    }

    if (!(ship->flagsFC & 0x100000)) {
        range = 25000;
        if (!(AI_RAND() & 1)) {
            Ai_StartRollMatch(ship, target);
        }
        if (target == g_CurrentCamera[0]->player && !(AI_RAND() & 0xF)) {
            vec.vx = ship->pos.vx - target->pos.vx;
            vec.vy = ship->pos.vy - target->pos.vy;
            vec.vz = ship->pos.vz - target->pos.vz;
            Math_NormalizeVector(&vec, &vec);
            dir.vx = ship->rot.m[0][2];
            dir.vy = ship->rot.m[1][2];
            dir.vz = ship->rot.m[2][2];
            dot = Math_DotProduct(&vec, &dir);
            if (Ship_GetDistance(ship, target) <= 100000 && dot > 3000) {
                if (ship->ext->combatFrames >= 120) {
                    if (!(AI_RAND() & 3)) {
                        if (!(AI_RAND() & 3)) {
                            ship->ext->combatState = 12;
                        } else {
                            Ai_StartEvade(ship, target, 8, 0);
                        }
                    } else {
                        Ai_RaiseChasedEvent(ship, target);
                        if (!(type->actionMask & 0x120000) || !(AI_RAND() & 3)) {
                            ok = Ai_RunRandomActionByMask(ship, type, 0x258000);
                        } else {
                            ok = Ai_RunRandomActionByMask(ship, type, 0x120000);
                        }
                        if (!ok) {
                            ship->ext->forceSecondary |= 1;
                        }
                    }
                    ship->ext->combatFrames = 0;
                }
            } else {
                ship->ext->combatFrames = 0;
            }
            if ((dot < -3846 || target->ext->hull < target->ext->hullMax >> 2) && !(AI_RAND() & 1)) {
                Ai_ComputeBearing(ship, &target->pos, 0);
                Ai_TryFireAtTarget(ship, 360000, 750, target);
            }
        }
        if (!(g_FrameCounter & 0x1F)) {
            if (ship->ext->leash != NULL) {
                if (ship->ext->leash->anchor == NULL) {
                    ship->ext->leash = NULL;
                } else {
                    dot = Ship_GetDistanceInRadii(ship->ext->leash->anchor, ship);
                    dist2 = Ship_GetDistanceInRadii(ship->ext->leash->anchor, target);
                    if (!(ship->flags100 & 0x400)) {
                        if (ship->ext->leashRadius < dot && ship->ext->leashRadius < dist2) {
                            Vec3_Sub(&vec, &ship->ext->leash->anchor->pos, &ship->pos);
                            Ai_SetEvadeWaypoint(ship, &vec, (dot * ship->ext->leash->anchor->radius) >> 1, 0x3FF);
                            ship->flags100 |= 0x400;
                        }
                    } else if (ship->ext->leashRadius >= dot && ship->ext->leashRadius >= dist2) {
                        Ai_StopAvoidance(ship);
                    }
                }
            }
            if (ship->flags104 & 0x80) {
                ship->flags104 &= ~0x80;
                if (target == g_CurrentCamera[0]->player && (AI_RAND() & 1)) {
                    Ai_StartEvade(ship, target, 8, 0);
                }
            }
        }
    } else {
        range = ship->radius * 2;
    }

    if (target->alive == 0) {
        if (!(ship->flags104 & 0x4000000)) {
            if (Ai_EngageNearestEnemy(ship->ext->group, 1)) {
                goto engaged;
            }
            goto move;
        }
        if (!Ai_TryRetargetFromOrder(ship)) {
            return;
        }
    engaged:
        aligned = 0;
    } else {
        state = &ship->ext->combatState;
        switch (*state) {
        case 0x10:
            aligned = Ai_SteerAndCheckAligned(ship, &ship->formationPos);
            break;
        case 0x12:
            vec.vx = target->rot.m[0][2];
            vec.vy = target->rot.m[1][2];
            vec.vz = target->rot.m[2][2];
            Math_SetIdentityMatrix(&m);
            Math_RotateMatrixX(&m, &m, 200);
            ApplyMatrixLV(&m, &vec, &vec);
            vec.vx = target->pos.vx + ((vec.vx * (target->radius << 7)) >> 12);
            vec.vy = target->pos.vy + ((vec.vy * (target->radius << 7)) >> 12);
            vec.vz = target->pos.vz + ((vec.vz * (target->radius << 7)) >> 12);
            aligned = Ai_SteerAndCheckAligned(ship, &vec);
            break;
        default:
            if (!(ship->flags104 & 0x4000)) {
                aligned = Ai_SteerAndCheckAligned(ship, &target->pos);
                break;
            }
            vec.vx = target->pos.vx + ship->ext->cloakOffsX;
            vec.vy = target->pos.vy + ship->ext->cloakOffsY;
            vec.vz = target->pos.vz + ship->ext->cloakOffsZ;
            aligned = Ai_SteerAndCheckAligned(ship, &vec);
            break;
        }

        if (!(ship->flags100 & 0x20) && !(ship->flagsFC & 0x100000)) {
            near = 20000;
            if (g_TurretMode != 0 || ship->team >= -1) {
                near = 40000;
            }
            player = g_CurrentCamera[0]->player;
            if (Math_ApproxDistance3(ship->pos.vx - player->pos.vx, ship->pos.vy - player->pos.vy,
                                     ship->pos.vz - player->pos.vz) < near) {
                Ai_TurnTowardTarget(ship, g_PlayerShips[0]);
            }
        }

        if (state[2] != 0) {
            if (--state[2] == 0) {
                state[0] = state[3];
            }
        } else {
            if (state[0] == 14) {
                if (Math_RandRange(0, 100) < 80
                    && (g_BearingSeenYaw < 0 ? -g_BearingSeenYaw : g_BearingSeenYaw) < 280
                    && (g_BearingSeenPitch < 0 ? -g_BearingSeenPitch : g_BearingSeenPitch) < 280) {
                    state[0] = 6;
                } else {
                    state[0] = 0;
                }
            }
            switch (state[0]) {
            case 0:
                if (g_BearingDistance[0] < range) {
                    Ai_ChooseEvasion(ship);
                    break;
                }
                ship->ext->throttle = type->speed;
                ship->ext->steerX = g_BearingYaw;
                ship->ext->steerY = g_BearingPitch;
                break;
            case 6:
                ship->ext->steerX += Math_RandRangeSigned(800, 1400);
                ship->ext->steerY += Math_RandRangeSigned(20, 1024);
                ship->ext->throttle = Math_RandRange(type->speed, type->speed + (type->speed >> 1));
                state[2] = Math_RandRange(60, 180);
                if (target == g_CurrentCamera[0]->player && !(g_FrameCounter & 3) && g_TurretMode == 0) {
                    Ai_StartGetBehind(ship, target);
                    ship->ext->combatState = 6;
                    state[3] = 0x10;
                    break;
                }
                state[3] = 0;
                break;
            case 13:
                if (g_BearingDistance[0] < 40000) {
                    ship->ext->throttle = target->ext->hull - (target->ext->hull >> 4);
                } else if (g_BearingDistance[0] < 120000) {
                    ship->ext->throttle = target->ext->hull;
                } else {
                    ship->ext->throttle = target->ext->hull + (target->ext->hull >> 3);
                }
                if (ship->ext->throttle == 0) {
                    ship->ext->throttle = type->speed >> 1;
                }
                state[2] = Math_RandRange(30, 60);
                state[3] = 0;
                break;
            case 12:
                ship->ext->throttle = type->speed >> 2;
                state[2] = Math_RandRange(30, 60);
                state[3] = 14;
                break;
            case 15:
                if (!(ship->flags100 & 4)) {
                    state[2] = Math_RandRange(30, 60);
                    state[3] = 0;
                    break;
                }
                ship->ext->throttle = type->speed;
                break;
            case 16:
                ship->ext->throttle = type->speed;
                ship->ext->steerX = g_BearingYaw;
                ship->ext->steerY = g_BearingPitch;
                if (g_BearingDistance[0] <= 6000 || ship->ext->combatFrames >= 600) {
                    state[0]++;
                    ship->flags104 &= ~0x40;
                }
                break;
            case 17:
                if (g_BearingDistance[0] < range) {
                    ship->flags104 |= 0x40;
                    ship->cloakTimer = 0;
                    ship->rollSpeed = 0;
                    state[0]++;
                    break;
                }
                ship->ext->throttle = (type->speed * 3) >> 2;
                ship->ext->steerX = g_BearingYaw;
                ship->ext->steerY = g_BearingPitch;
                break;
            case 18:
                ship->ext->throttle = type->speed;
                ship->ext->steerX = g_BearingYaw;
                ship->ext->steerY = g_BearingPitch;
                if (ship->cloakTimer++ < 150) {
                    if (ship->rollSpeed < 40) {
                        ship->rollSpeed += 5;
                    }
                    ship->roll = ship->rollSpeed;
                    ship->flags100 &= ~0x80;
                } else {
                    if (ship->rollSpeed > 0) {
                        ship->rollSpeed -= 2;
                        ship->roll = ship->rollSpeed;
                        ship->flags100 &= ~0x80;
                    }
                    if (ship->cloakTimer < 300) {
                        ship->flags104 &= ~0x40;
                        state[0] = 14;
                    }
                }
                break;
            }
        }
    }

fire:
    if (!((ship->flags100 & 4) | (ship->flags104 & 0x40))) {
        Ai_TryFireAtTarget(ship, 240000, 35 << aligned, target);
    }
move:
    Ai_MoveShip(ship, 0);
}
