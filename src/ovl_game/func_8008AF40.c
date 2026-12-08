#include "common.h"
/** Ship_UpdateWarpOut @ 0x8008AF40 (GAME.OVL) [confirmed]
 * Read: while ext+0x54==0 stretches (draw Ship_DrawWarpStretch, +0x54 += 600 up to 28000), accelerates
 * x1.25/frame; beyond 2000000 from camera calls Mission_OnShipDestroyed, Fx_SpawnGlow and +0x50; otherwise
 * Ai_ComputeBearing toward the point and Ai_MoveShip.
 */

typedef struct ShipType {
    u8 pad00[0x2D];
    u8 glow;
    u8 pad2E[0x16];
} ShipType;

typedef struct ShipDef {
    u8 pad00[0x1A];
    u8 typeIndex;
} ShipDef;

typedef struct Owner {
    u8 pad00[0x14];
    s32 x;
    s32 y;
    s32 z;
} Owner;

typedef struct Target {
    u8 pad00[8];
    s32 x;
    s32 y;
    s32 z;
    u8 pad14[8];
    Owner *owner;
} Target;

typedef struct ShipObj {
    u8 pad00[0x2C];
    s32 speed;
    u8 pad30[0x10];
    s32 steerYaw;
    s32 steerPitch;
    u8 pad48[4];
    s32 trail;
    ShipDef *def;
    Target *target;
} ShipObj;

typedef struct Ship {
    ShipObj *obj;
    u8 pad04[0x10];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad20[0x20];
    void *drawFn;
    u8 pad44[0xC];
    void (*onDone)(struct Ship *);
    s32 warpTimer;
    s32 notified;
    u8 pad5C[0xB4];
    s16 dirX;
    u8 pad112[4];
    s16 dirY;
    u8 pad118[4];
    s16 dirZ;
} Ship;

typedef struct Camera {
    u8 pad00[8];
    s32 x;
    s32 y;
    s32 z;
} Camera;

extern ShipType *g_ShipTypes;
extern Camera *g_CurrentCamera;
extern s32 g_BearingYaw;
extern s32 g_BearingPitch;
extern u8 Ship_DrawWarpStretch[];

void Ai_ComputeBearing(Ship *, s32 *, s32);
void Ai_MoveShip(Ship *, s32);
void Fx_SpawnGlow(void *, s32);
s32 Math_ApproxDistance3(s32, s32, s32);
void Mission_OnShipDestroyed(void *, void *, s32);
void Trail_FreeAll(Ship *, ShipObj *);

void Ship_UpdateWarpOut(Ship *ship) {
    s32 v[3];
    Target *target;
    Owner *owner;
    s32 timer;
    s32 pz;
    ShipObj *obj;
    u8 glow;

    target = ship->obj->target;
    if (target != 0) {
        owner = target->owner;
        if (owner != 0) {
            v[0] = owner->x;
            v[1] = owner->y;
            v[2] = owner->z;
        } else {
            v[0] = target->x;
            v[1] = ship->obj->target->y;
            v[2] = ship->obj->target->z;
        }
        Ai_ComputeBearing(ship, v, 0);
        if (g_BearingYaw == 0 && g_BearingPitch == 0) {
            ship->obj->target = 0;
        } else {
            ship->obj->steerYaw = g_BearingYaw;
            ship->obj->steerPitch = g_BearingPitch;
        }
        Ai_MoveShip(ship, 0);
        return;
    }
    timer = ship->warpTimer;
    ship->drawFn = Ship_DrawWarpStretch;
    if (timer < 0x6D60) {
        ship->warpTimer = timer + 0x258;
    }
    ship->obj->speed += ship->obj->speed >> 2;
    ship->posX += (ship->dirX * (ship->obj->speed >> 8)) >> 12;
    ship->posY += (ship->dirY * (ship->obj->speed >> 8)) >> 12;
    pz = ship->posZ + ((ship->dirZ * (ship->obj->speed >> 8)) >> 12);
    *(s32 *)((u8 *)ship + 0x1C) = pz;
    if (Math_ApproxDistance3(ship->posX - g_CurrentCamera->x, ship->posY - g_CurrentCamera->y, pz - g_CurrentCamera->z) > 0x1E8480) {
        obj = ship->obj;
        if (obj != 0) {
            glow = g_ShipTypes[obj->def->typeIndex].glow;
            if (obj->trail != 0) {
                Trail_FreeAll(ship, obj);
            }
            if (ship->notified != 0) {
                Mission_OnShipDestroyed(ship->obj->def, ship->obj->def, 0);
            }
        } else {
            glow = 0;
        }
        Fx_SpawnGlow(&ship->posX, glow);
        ship->onDone(ship);
    }
}
