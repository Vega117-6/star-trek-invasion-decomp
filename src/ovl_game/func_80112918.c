/** Ai_UpdateCloakAttack @ 0x80112918 (GAME.OVL) [confirmed]
 * Read: ambush loop: Ship_StartVanish at distance < 300000 if behind the player, wait 120-183 frames,
 * Ship_StartAppear at a random position near the player (Ship_FindNearestOther), then for 300 frames
 * Ai_FireWeaponWithSpread (weapon 0x13); elsewhere uses Ai_ExecuteAction (weapons 20 and 21) and
 * Ai_FireRandomWeapon; rotates ext+0x172..0x176 for roll. Used only by the name HCOLA.
 */
#include "common.h"

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

typedef struct ShipType {
    u8 pad0[0x10];
    s32 speed;          /* 0x10 */
    u8 pad14[0x30];
} ShipType;             /* 0x44 */

typedef struct ShipExt {
    u8 pad0[0x28];
    s32 throttle;       /* 0x28 */
    s32 hull;           /* 0x2C */
    u8 pad30[0x10];
    s32 steerX;         /* 0x40 */
    s32 steerY;         /* 0x44 */
    u8 pad48[0x80];
    s16 typeIndex;      /* 0xC8 */
    u8 padCA[0xA8];
    s16 cloakOffsX;     /* 0x172 */
    s16 cloakOffsY;     /* 0x174 */
    s16 cloakOffsZ;     /* 0x176 */
} ShipExt;

typedef struct Ship {
    ShipExt *ext;       /* 0x00 */
    u8 pad4[0xE];
    s16 roll;           /* 0x12 */
    VECTOR pos;         /* 0x14 */
    u8 pad24[0xD4];
    s32 radius;         /* 0xF8 */
    u32 flagsFC;        /* 0xFC */
    u32 flags100;       /* 0x100 */
    u32 flags104;       /* 0x104 */
    u8 pad108[0x4];
    MATRIX rot;         /* 0x10C */
} Ship;

typedef struct Group {
    u8 pad0[0x1C];
    Ship *leader;       /* 0x1C */
} Group;

/* stato dell'attacco col cloak, dentro l'oggetto a +0x54 */
typedef struct CloakState {
    Ship *ship;         /* 0x00 */
    Group *ownGroup;    /* 0x04 */
    Group *enemyGroup;  /* 0x08 */
    s16 speed;          /* 0x0C */
    u16 counter;        /* 0x0E */
    u8 active;          /* 0x10 */
    u8 phase;           /* 0x11 */
    s16 accum;          /* 0x12 */
    s16 limit;          /* 0x14 */
    u8 flag16;          /* 0x16 */
    u8 armed;           /* 0x17 */
    u16 timer;          /* 0x18 */
    u8 waitFront;       /* 0x1A */
    u8 glowFrames;      /* 0x1B */
    u8 mode;            /* 0x1C */
    u8 pad1D;
    u16 wait;           /* 0x1E */
    u16 fireTimer;      /* 0x20 */
} CloakState;

typedef struct CloakObj {
    u8 pad0[0x54];
    CloakState state;   /* 0x54 */
} CloakObj;

extern s32 g_RandomSeed;
extern s32 g_FrameCounter;
extern ShipType *g_ShipTypes;
extern s32 D_8011C308;
extern u8 D_80121190;
extern u8 D_80121191;
extern u8 D_80121192;

void Ai_FinishOrder(Ship *ship);
void Obj_Destroy(void *obj);
s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);
void Vec3_Sub(VECTOR *out, VECTOR *a, VECTOR *b);
void Math_NormalizeVector(VECTOR *in, VECTOR *out);
s32 Math_DotProduct(VECTOR *a, VECTOR *b);
void Ai_ResetCloakAttackState(Ship *ship, CloakState *state);
void Ai_TryArmCloakAttack(Ship *ship, CloakState *state);
s32 Ai_IsFrontClearOfCapitalShips(Ship *ship, CloakState *state);
void Fx_EmitHardpointGlows(Ship *ship, ShipType *type, s32 amount);
void Ai_StopAvoidance(Ship *ship);
void Ai_ExecuteAction(Ship *ship, s32 action);
void Ai_FireRandomWeapon(Ship *ship, s32 a);
void Ship_StartVanish(Ship *ship);
void Ship_StartAppear(Ship *ship);
s32 Ship_FindNearestOther(Ship *ship, s32 a, Ship *other);
void Math_LookAtMatrix(VECTOR *fwd, VECTOR *up, MATRIX *out);
void Ai_FireWeaponWithSpread(Ship *ship, Ship *target, s32 a, s32 b, s32 dist, s32 c);

#define AI_RAND() (g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5))

void Ai_UpdateCloakAttack(CloakObj *obj) {
    Ship *enemy;
    Ship *ship;
    CloakState *state;
    ShipType *type;
    ShipExt *ext;
    s32 dist;
    s32 dot;
    s16 speed;
    VECTOR dir;
    VECTOR fwd;
    VECTOR pos;
    VECTOR up;

    enemy = obj->state.enemyGroup->leader;
    ship = obj->state.ship;
    state = &obj->state;
    if (enemy == NULL || obj->state.ownGroup->leader == NULL) {
        Ai_FinishOrder(ship);
        Obj_Destroy(obj);
        if (D_80121192++ == 0) {
            D_80121191 = 1;
        }
        D_80121190 = 0;
        return;
    }
    type = &g_ShipTypes[ship->ext->typeIndex];
    if (!(ship->flags100 & 0x40)) {
        return;
    }
    ship->flags104 &= ~0x800000;
    dist = Math_ApproxDistance3(ship->pos.vx - enemy->pos.vx, ship->pos.vy - enemy->pos.vy,
                                ship->pos.vz - enemy->pos.vz);
    Vec3_Sub(&dir, &enemy->pos, &ship->pos);
    Math_NormalizeVector(&dir, &dir);
    fwd.vx = ship->rot.m[0][2];
    fwd.vy = ship->rot.m[1][2];
    fwd.vz = ship->rot.m[2][2];
    dot = Math_DotProduct(&dir, &fwd);
    if (obj->state.active == 0 && (ship->flags104 & 0x2000)) {
        Ai_ResetCloakAttackState(ship, state);
        if (!(AI_RAND() & 0xF)) {
            obj->state.flag16 = 1;
        }
    }

    if (D_80121191 == 0) {
        if (state->active != 0) {
            switch (state->phase) {
            case 0:
                if (state->counter++ < 31) {
                    if (g_FrameCounter & 1) {
                        state->speed++;
                    }
                } else {
                    state->phase++;
                }
                break;
            case 1:
                if (--state->speed == 0) {
                    s32 accum = state->accum;
                    state->accum = 0;
                    state->limit = (accum * 3) >> 1;
                }
                if (state->limit != -1) {
                    s32 v = state->accum;
                    if (v < 0) {
                        v = -v;
                    }
                    if (v >= state->limit) {
                        state->accum = 0;
                        state->counter = 0;
                        state->phase++;
                    }
                }
                break;
            case 2:
                if (++state->speed >= 7) {
                    state->phase++;
                }
                break;
            case 3:
                if (--state->speed <= 0) {
                    state->active = 0;
                    Ai_TryArmCloakAttack(ship, state);
                    ship->ext->cloakOffsX = (AI_RAND() & 0x7FF) + 0x400;
                    ship->ext->cloakOffsY = (AI_RAND() & 0x7FF) + 0x400;
                    ship->ext->cloakOffsZ = (AI_RAND() & 0x7FF) + 0x400;
                    if (AI_RAND() & 1) {
                        ship->ext->cloakOffsX = -ship->ext->cloakOffsX;
                    }
                    if (AI_RAND() & 1) {
                        ship->ext->cloakOffsY = -ship->ext->cloakOffsY;
                    }
                    if (AI_RAND() & 1) {
                        ship->ext->cloakOffsZ = -ship->ext->cloakOffsZ;
                    }
                }
                break;
            }
            speed = state->speed;
            ship->roll = speed;
            state->accum += speed;
        }

        if (state->armed != 0) {
            if (state->waitFront != 0) {
                if (ship->ext->steerX == 0 && ship->ext->steerY == 0) {
                    if (Ai_IsFrontClearOfCapitalShips(ship, state)) {
                        D_80121190 = 1;
                        state->waitFront = 0;
                        state->glowFrames = 15;
                    } else {
                        state->armed = 0;
                    }
                }
            } else if (state->glowFrames == 0) {
                if (state->timer++ < 32) {
                    Fx_EmitHardpointGlows(ship, type, 5000);
                    ship->ext->throttle = type->speed * 10;
                    ship->ext->hull += ((ship->ext->throttle - ship->ext->hull) * state->timer) >> 5;
                } else {
                    ship->ext->throttle = type->speed;
                    ext = ship->ext;
                    if (ext->hull > ext->throttle) {
                        ext->hull -= ((ext->hull - ext->throttle) * (state->timer - 32)) >> 6;
                    }
                    if (state->timer >= 96) {
                        state->armed = 0;
                        Ai_StopAvoidance(ship);
                        D_80121190 = 0;
                    }
                }
            } else {
                state->glowFrames--;
                Fx_EmitHardpointGlows(ship, type, 1000);
            }
        } else if (dist > 250000) {
            if (dot >= 0) {
                Ai_TryArmCloakAttack(ship, state);
            }
        }

        if (dot < -1000) {
            if ((u32)(dist - 50000) <= 150000) {
                if (!(AI_RAND() & 7)) {
                    Ai_ExecuteAction(ship, D_8011C308 + 0x410);
                }
            }
        }
        if (dot >= 1000) {
            if ((u32)(dist - 50000) <= 150000) {
                if (!(AI_RAND() & 0x1F)) {
                    Ai_ExecuteAction(ship, D_8011C308 + 0x444);
                }
            }
        }
        if (dot >= 3000) {
            if (dist <= 450000) {
                if (!(AI_RAND() & 3)) {
                    Ai_FireRandomWeapon(ship, 0);
                }
            }
        }
    } else {
        switch (state->mode) {
        case 0:
            ship->flags104 |= 0x200;
            state->mode++;
            break;
        case 1:
            fwd.vx = enemy->rot.m[0][2];
            fwd.vy = enemy->rot.m[1][2];
            fwd.vz = enemy->rot.m[2][2];
            if (Math_DotProduct(&dir, &fwd) < -2999 && dist <= 300000) {
                Ship_StartVanish(ship);
                state->wait = (AI_RAND() & 0x3F) + 120;
                state->mode++;
            }
            break;
        case 2:
            if (state->wait != 0) {
                state->wait--;
                break;
            }
            pos.vx = enemy->pos.vx + ((enemy->rot.m[0][2] + ((AI_RAND() & 0xFF) - 0x80)) << 5);
            pos.vy = enemy->pos.vy + ((enemy->rot.m[1][2] + ((AI_RAND() & 0xFF) - 0x80)) << 5);
            pos.vz = enemy->pos.vz + ((enemy->rot.m[2][2] + ((AI_RAND() & 0xFF) - 0x80)) << 5);
            ship->pos.vx = pos.vx;
            ship->pos.vy = pos.vy;
            ship->pos.vz = pos.vz;
            if (Ship_FindNearestOther(ship, 0, enemy) >= ship->radius * 2) {
                Ship_StartAppear(ship);
                fwd.vx = -enemy->rot.m[0][2];
                fwd.vy = -enemy->rot.m[1][2];
                fwd.vz = -enemy->rot.m[2][2];
                up.vx = -enemy->rot.m[0][1];
                up.vy = -enemy->rot.m[1][1];
                up.vz = -enemy->rot.m[2][1];
                Math_LookAtMatrix(&fwd, &up, &ship->rot);
                state->fireTimer = 0;
                state->mode++;
            }
            break;
        case 3:
            if (state->fireTimer++ >= 300) {
                D_80121191 = 0;
                ship->flags104 ^= 0x200;
                Ai_ResetCloakAttackState(ship, state);
            } else if (g_FrameCounter & 1) {
                Ai_FireWeaponWithSpread(ship, enemy, 0x13, 0x1FF, dist, 0);
            }
            break;
        }
    }
}
