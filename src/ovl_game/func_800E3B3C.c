/** Player_UpdateLockMode @ 0x800E3B3C (GAME.OVL) [confirmed]
 * Player mode +0x0C==1 (switch in Player_UpdateTargeting): counter +0x9C, lockmode state at
 * 8011E360+player*0x80, reads keys with Player_ReadFlightButtons, orbits the target (offset 8011E39C rotated
 * with target matrix +0x10C), Ai_ComputeBearing, collision radius Collision_SegmentVsShip, exits with
 * Player_DisableLockMode if the target is dead or beyond 3000 units.
 */
#include "common.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s32 pad0[0x34 / 4];
    s32 rate[3];
} ShipSub;

typedef struct {
    ShipSub *sub;
    u8 pad4[0xC - 4];
    s8 alive;
    s8 hp;
    s16 yaw;
    s16 pitch;
    s16 roll;
    s32 x, y, z;
    s32 prevX, prevY, prevZ;
    s32 velX, velY, velZ;
    u8 pad38[0xFC - 0x38];
    s32 flags;
    u8 pad100[0x10C - 0x100];
    MATRIX mat;
    u8 pad12C[0x160 - 0x12C];
    s16 model;
} Ship;

typedef struct {
    u8 pad0[0x14];
    s16 decay;
    u8 pad16[0x44 - 0x16];
    s16 maskLock;
    s16 pad46;
    s16 maskYaw;
    s16 maskYaw2;
    s16 maskPitch;
    s16 maskPitch2;
    u8 pad50[0x58 - 0x50];
    s16 outYaw;
    s16 pad5A;
    s16 outPitch;
    s16 pad5E;
    s16 outRoll;
    u8 pad62[0x9C - 0x62];
    s32 frames;
    u8 padA0[0xB6 - 0xA0];
    s16 player;
    u8 padB8[0xD0 - 0xB8];
    s16 kickA;
    s16 padD2;
    s16 kickAStep;
    u8 padD6[0xE4 - 0xD6];
    s16 kickB;
    s16 padE6;
    s16 kickBStep;
    u8 padEA[0xF8 - 0xEA];
    s16 kickC;
    s16 padFA;
    s16 kickCStep;
    u8 padFE[0x10C - 0xFE];
    s16 kickD;
    s16 pad10E;
    s16 kickDStep;
} PlayerCtl;

typedef struct {
    s32 held;
    s32 unk4;
    s32 pressed;
} PadState;

typedef struct {
    u8 pad0[4];
    u8 yawAssist;
    u8 yawAssist2;
    u8 pitchAssist;
    u8 pitchAssist2;
    u8 rollAssist;
    u8 rollAssist2;
    u8 padA[2];
} FlightCfg;

typedef struct {
    s32 bank;
    s32 bankMax;
    s32 bankStep;
    s32 speed;
    s32 speedMax;
    s32 accel;
    s32 yawVel;
    s32 pitchVel;
    s32 turnStep;
    s32 yawMax;
    s32 pitchMax;
    s32 roll;
    s32 rollMax;
    s32 rollStep;
    s32 pad38;
    VECTOR offset;
    s32 active;
    s32 sxy;
    s32 pad54;
    s32 pull;
    s32 yawVel2;
    s32 yawStep2;
    s32 yawSpeed;
    s32 pitchVel2;
    s32 pitchStep2;
    s32 pitchSpeed;
    s32 range;
    s32 *ref;
    s32 pad7C;
} LockState;

typedef struct {
    u8 pad0[0x18];
    s32 enabled;
    u8 pad1C[0xC8 - 0x1C];
} LockCfg;

typedef struct {
    s32 flags;
    u8 pad4[0x64 - 4];
} Model;

typedef struct {
    u8 pad0[8];
    s32 x, y, z;
} Camera;

s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);
s32 Math_ApproachZero(s32 v, s32 step);
s32 Math_ApproachClamped(s32 v, s32 target, s32 step);
s32 Math_ClampAbs(s32 v, s32 lim);
void Math_NormalizeVector(VECTOR *in, VECTOR *out);
void Math_CopyVector(void *src, void *dst);
s32 Math_DistanceRefined(void *a, VECTOR *b);
void ApplyMatrixLV(MATRIX *m, VECTOR *in, VECTOR *out);
s32 Ai_ComputeBearing(Ship *ship, VECTOR *pos, s32 mode);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
void Player_ReadFlightButtons(PlayerCtl *p);
s32 Collision_SegmentVsShip(VECTOR *a, VECTOR *b, Ship *ship, s32 radius, s32 mode);
void Player_DisableLockMode(s32 player);

extern Camera *g_CurrentCamera;
extern PadState *D_80058C9C;
extern s16 D_80058DCC[];
extern MATRIX D_8005B400;
extern s16 D_8005BD2C[];
extern FlightCfg D_8005C2E8[];
extern Model D_8005C9B0[];
extern s16 D_8011A5C0;
extern s16 D_8011AB90;
extern s16 D_8011AC10;
extern s16 D_8011AC12;
extern s16 D_8011AC14;
extern s16 D_8011AC24;
extern s16 D_8011B3E4;
extern s16 D_8011B3FC;
extern s16 D_8011B3FE;
extern s16 D_8011B400;
extern s32 g_BearingYaw;
extern s32 g_BearingPitch;
extern LockState D_8011E360[];
extern LockCfg D_8011E650[];

void Player_UpdateLockMode(Ship *ship, Ship *target, PlayerCtl *ctl) {
    VECTOR dir;
    VECTOR pos;
    SVECTOR sv;
    VECTOR old;
    VECTOR delta;
    VECTOR end;
    s32 sxyDepth;
    s32 flag;
    s32 rollMax;
    LockState *lock;
    LockCfg *lcfg;
    FlightCfg *cfg;
    s32 yawSpeed;
    s32 pitchSpeed;
    s32 yawMax;
    s32 pitchMax;
    s32 bad;
    s32 scale;
    s32 dist;
    s32 shift;
    s32 bits;
    s32 lim;
    s32 active;
    s32 v;
    s32 a;
    s32 b;
    s32 q;
    s32 sp;
    s32 r;
    Camera *cam;
    s32 *pp;
    s32 goal;


    lock = &D_8011E360[D_80058DCC[0]];
    ctl->frames++;
    lcfg = &D_8011E650[D_80058DCC[0]];
    if (target == NULL) {
        bad = 1;
    } else if (target->alive == 0) {
        bad = 1;
    } else if (lcfg->enabled == 0) {
        bad = 1;
    } else if (ship->flags & 0x1000) {
        bad = 1;
    } else {
        bad = 0;
        if (lock->ref != NULL) {
            bad = *lock->ref & 1;
            bad = bad == 0;

        }
    }
    if (bad) {
        Player_DisableLockMode(D_80058DCC[0]);
        return;
    }
    if (Math_ApproxDistance3(target->x - target->prevX, target->y - target->prevY, target->z - target->prevZ) > 3000) {
        Player_DisableLockMode(D_80058DCC[0]);
        return;
    }
    Player_ReadFlightButtons(ctl);
    yawSpeed = lock->yawSpeed;
    pitchSpeed = lock->pitchSpeed;
    yawMax = lock->yawMax;
    pitchMax = lock->pitchMax;
    rollMax = lock->rollMax;
    cfg = &D_8005C2E8[D_80058DCC[0]];
    switch (D_8005BD2C[D_80058DCC[0]]) {
    case 3:
    case 5:
        if (D_8011AC14 == 0) {
            if ((scale = cfg->yawAssist) != 0 && !(D_80058C9C->held & ctl->maskYaw)) {
                yawSpeed = yawSpeed * scale / 127;
                yawMax = yawMax * scale / 127;
            }
            if ((scale = cfg->yawAssist2) != 0 && !(D_80058C9C->held & ctl->maskYaw2)) {
                yawSpeed = yawSpeed * scale / 127;
                yawMax = yawMax * scale / 127;
            }
        }
        if (D_8011AC10 == 0) {
            if ((scale = cfg->pitchAssist) != 0 && !(D_80058C9C->held & ctl->maskPitch)) {
                pitchSpeed = pitchSpeed * scale / 127;
                pitchMax = pitchMax * scale / 127;
            }
            if ((scale = cfg->pitchAssist2) != 0 && !(D_80058C9C->held & ctl->maskPitch2)) {
                pitchSpeed = pitchSpeed * scale / 127;
                pitchMax = pitchMax * scale / 127;
            }
        }
        break;
    case 4:
        if (cfg->rollAssist != 0) {
            rollMax = rollMax * cfg->rollAssist / 127;
        }
        if (cfg->rollAssist2 != 0) {
            rollMax = rollMax * cfg->rollAssist2 / 127;
        }
        break;
    }
    if (ctl->kickA != 0) {
        ctl->kickA = Math_ApproachZero(ctl->kickA, ctl->kickAStep * 2);
    }
    if (ctl->kickB != 0) {
        ctl->kickB = Math_ApproachZero(ctl->kickB, -ctl->kickBStep * 2);
    }
    if (ctl->kickC != 0) {
        ctl->kickC = Math_ApproachZero(ctl->kickC, -ctl->kickCStep >> 1);
    }
    if (ctl->kickD != 0) {
        ctl->kickD = Math_ApproachZero(ctl->kickD, ctl->kickDStep >> 1);
    }
    if (ship->sub->rate[0] != 0) {
        ship->sub->rate[0] = Math_ApproachZero(ship->sub->rate[0], ctl->decay);
    }
    if (ship->sub->rate[1] != 0) {
        ship->sub->rate[1] = Math_ApproachZero(ship->sub->rate[1], ctl->decay);
    }
    if (ship->sub->rate[2] != 0) {
        ship->sub->rate[2] = Math_ApproachZero(ship->sub->rate[2], ctl->decay);
    }
    ApplyMatrixLV(&target->mat, &lock->offset, &pos);
    pos.vx += target->x;
    pos.vy += target->y;
    pos.vz += target->z;
    Ai_ComputeBearing(ship, &pos, 0);
    *(s32 *)((u8 *)lock + 0x4C) = 1;
    cam = g_CurrentCamera;
    dir.vx = pos.vx - cam->x;
    dir.vy = pos.vy - cam->y;
    dir.vz = pos.vz - cam->z;
    shift = 0;
    bits = (__builtin_abs(dir.vx) | __builtin_abs(dir.vy) | __builtin_abs(dir.vz)) >> 14;
    while (bits != 0) {
        bits >>= 1;
        shift++;
    }
    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    sv.vx = dir.vx >> shift;
    sv.vy = dir.vy >> shift;
    sv.vz = dir.vz >> shift;
    SetRotMatrix(&D_8005B400);
    SetTransMatrix(&D_8005B400);
    RotTransPers(&sv, &lock->sxy, &sxyDepth, &flag);
    dist = Math_DistanceRefined(&ship->x, &pos);
    if (dist <= 0x7FFF) {
        yawSpeed += yawSpeed * 2 - (dist * yawSpeed * 2 >> 15);
        pitchSpeed += pitchSpeed * 2 - (dist * pitchSpeed * 2 >> 15);
    }
    if (g_BearingYaw != 0 || g_BearingPitch != 0) {
        v = lock->bank;
        a = __builtin_abs(g_BearingYaw);
        q = v * v / lock->bankStep;
        if (a < __builtin_abs(g_BearingPitch)) {
            a = __builtin_abs(g_BearingPitch);
        }

        r = __builtin_abs((a << 8) - v);
        if (q < r) {


            lock->bank = Math_ApproachClamped(v, lock->bankMax, lock->bankStep);
        } else {
            lock->bank = v - lock->bankStep;
            if (lock->bank < lock->bankStep) {
                lock->bank = lock->bankStep;
            }
        }
        ship->yaw = Math_ClampAbs(g_BearingYaw, lock->bank >> 8);
        ship->pitch = Math_ClampAbs(g_BearingPitch, lock->bank >> 8);
    } else if (lock->bank != 0) {
        lock->bank = Math_ApproachZero(lock->bank, lock->bankStep);
    }
    active = 0;
    lim = pitchMax + (pitchMax >> 2) + (pitchMax >> 3);
    if (D_8011AC24 != 0 && !(D_80058C9C->held & ctl->maskLock)) {
        if (-lim < lock->pitchVel) {
            lock->pitchVel = Math_ApproachClamped(lock->pitchVel, -lim, -lock->turnStep);
        } else if (lock->pitchVel < -lim) {
            lock->pitchVel = Math_ApproachClamped(lock->pitchVel, -lim, lock->turnStep);
        }
        if (-pitchSpeed < lock->pitchVel2) {
            lock->pitchVel2 = Math_ApproachClamped(lock->pitchVel2, -pitchSpeed, -lock->pitchStep2);
        } else if (lock->pitchVel2 < -pitchSpeed) {
            lock->pitchVel2 = Math_ApproachClamped(lock->pitchVel2, -pitchSpeed, lock->pitchStep2);
        }
        active = 1;
    }
    if (D_8011B400 != 0 && !(D_80058C9C->held & ctl->maskLock)) {
        if (lock->pitchVel < pitchMax) {
            lock->pitchVel = Math_ApproachClamped(lock->pitchVel, pitchMax, lock->turnStep);
        } else if (pitchMax < lock->pitchVel) {
            lock->pitchVel = Math_ApproachClamped(lock->pitchVel, pitchMax, -lock->turnStep);
        }
        if (lock->pitchVel2 < pitchSpeed) {
            lock->pitchVel2 = Math_ApproachClamped(lock->pitchVel2, pitchSpeed, lock->pitchStep2);
        } else if (pitchSpeed < lock->pitchVel2) {
            lock->pitchVel2 = Math_ApproachClamped(lock->pitchVel2, pitchSpeed, -lock->pitchStep2);
        }
        active = 1;
    }
    if (!active) {
        lock->pitchVel = Math_ApproachZero(lock->pitchVel, lock->turnStep >> 1);
        lock->pitchVel2 = Math_ApproachZero(lock->pitchVel2, lock->pitchStep2);
    }
    active = 0;
    if (D_8011B3FE != 0 && !(D_80058C9C->held & ctl->maskLock)) {
        if (-yawMax < lock->yawVel) {
            lock->yawVel = Math_ApproachClamped(lock->yawVel, -yawMax, -lock->turnStep);
        } else if (lock->yawVel < -yawMax) {
            lock->yawVel = Math_ApproachClamped(lock->yawVel, -yawMax, lock->turnStep);
        }
        if (-yawSpeed < lock->yawVel2) {
            lock->yawVel2 = Math_ApproachClamped(lock->yawVel2, -yawSpeed, -lock->yawStep2);
        } else if (lock->yawVel2 < -yawSpeed) {
            lock->yawVel2 = Math_ApproachClamped(lock->yawVel2, -yawSpeed, lock->yawStep2);
        }
        active = 1;
    }
    if (D_8011A5C0 != 0 && !(D_80058C9C->held & ctl->maskLock)) {
        if (lock->yawVel < yawMax) {
            lock->yawVel = Math_ApproachClamped(lock->yawVel, yawMax, lock->turnStep);
        } else if (yawMax < lock->yawVel) {
            lock->yawVel = Math_ApproachClamped(lock->yawVel, yawMax, -lock->turnStep);
        }
        if (lock->yawVel2 < yawSpeed) {
            lock->yawVel2 = Math_ApproachClamped(lock->yawVel2, yawSpeed, lock->yawStep2);
        } else if (yawSpeed < lock->yawVel2) {
            lock->yawVel2 = Math_ApproachClamped(lock->yawVel2, yawSpeed, -lock->yawStep2);
        }
        active = 1;
    }
    if (!active) {
        lock->yawVel = Math_ApproachZero(lock->yawVel, lock->turnStep >> 1);
        lock->yawVel2 = Math_ApproachZero(lock->yawVel2, lock->yawStep2);
    }
    ctl->outRoll = lock->yawVel >> 9;
    ctl->outYaw = -lock->yawVel2 >> 8;
    ctl->outPitch = lock->pitchVel2 >> 8;
    active = 0;
    if (D_8011B3E4 != 0) {
        if (-rollMax < lock->roll) {
            lock->roll -= lock->rollStep;
            if (lock->roll < -rollMax) {
                lock->roll = -rollMax;
            }
        }
        active = 1;
    }
    if (D_8011B3FC != 0) {
        if (lock->roll < rollMax) {
            lock->roll += lock->rollStep;
            if (rollMax < lock->roll) {
                lock->roll = rollMax;
            }
        }
        active = 1;
    }
    if (!active) {
        lock->roll = Math_ApproachZero(lock->roll, lock->rollStep);
    }
    r = dist - lock->range;
    if (r > 0) {
        lock->pull = r / 2;
        dir.vx = pos.vx - ship->x;
        dir.vy = pos.vy - ship->y;
        dir.vz = pos.vz - ship->z;
        Math_NormalizeVector(&dir, &dir);
        ship->velX += dir.vx * lock->pull >> 12;
        ship->velY += dir.vy * lock->pull >> 12;
        ship->velZ += dir.vz * lock->pull >> 12;
    }
    sp = lock->speed >> 8;
    q = sp * sp / lock->accel;
    dist -= 15000;
    r = dist - sp;
    if (r < q) {
        goal = r;
    } else {
        goal = lock->speedMax;
    }
    if (D_8011AB90 != 0) {
        if (lock->speed < goal) {
            lock->speed = lock->speed + lock->accel;
        }
    } else if (D_8011AC12 != 0) {
        if (-lock->speedMax < lock->speed) {
            lock->speed = lock->speed - lock->accel;
        }
    } else {
        lock->speed = Math_ApproachZero(lock->speed, lock->accel << 2);
    }
    pp = &ship->x;
    Math_CopyVector(pp, &old);
    ship->x += ship->mat.m[0][2] * (lock->speed >> 8) >> 12;
    ship->y += ship->mat.m[1][2] * (lock->speed >> 8) >> 12;
    ship->z += ship->mat.m[2][2] * (lock->speed >> 8) >> 12;
    dist = Math_DistanceRefined(pp, &pos);
    if (lock->yawVel != 0) {
        ship->x += ship->mat.m[0][0] * (lock->yawVel >> 8) >> 12;
        ship->y += ship->mat.m[1][0] * (lock->yawVel >> 8) >> 12;
        ship->z += ship->mat.m[2][0] * (lock->yawVel >> 8) >> 12;
    }
    if (lock->pitchVel != 0) {
        ship->x += ship->mat.m[0][1] * (lock->pitchVel >> 8) >> 12;
        ship->y += ship->mat.m[1][1] * (lock->pitchVel >> 8) >> 12;
        ship->z += ship->mat.m[2][1] * (lock->pitchVel >> 8) >> 12;
    }
    if (lock->roll & ~0xFF) {
        ship->roll = lock->roll >> 8;
    }
    if (dist <= 30000) {
        dir.vx = ship->x - pos.vx;
        dir.vy = ship->y - pos.vy;
        dir.vz = ship->z - pos.vz;
        Math_NormalizeVector(&dir, &dir);
        ship->x = pos.vx + (dir.vx * dist >> 12);
        ship->y = pos.vy + (dir.vy * dist >> 12);
        ship->z = pos.vz + (dir.vz * dist >> 12);
    }
    if (target->hp > 0 && !(D_8005C9B0[target->model].flags & 1)) {
        delta.vx = ship->x - old.vx;
        delta.vy = ship->y - old.vy;
        delta.vz = ship->z - old.vz;
        end.vx = ship->x + (delta.vx >> 2);
        end.vy = ship->y + (delta.vy >> 2);
        end.vz = ship->z + (delta.vz >> 2);
        if (Collision_SegmentVsShip(&end, &old, target, 3000, 1)) {
            delta.vx = old.vx - ship->x;
            delta.vy = old.vy - ship->y;
            delta.vz = old.vz - ship->z;
            ship->velX += delta.vx << 3;
            ship->velY += delta.vy << 3;
            ship->velZ += delta.vz << 3;
            Math_CopyVector(&old, pp);
            Player_DisableLockMode(ctl->player);
        }
    }
}
