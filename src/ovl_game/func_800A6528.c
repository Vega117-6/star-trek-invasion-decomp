/** Ship_UpdateWarpIn @ 0x800A6528 (GAME.OVL) [confirmed]
 * Read: pos += (target-pos)>>4 per frame, speed ext+0x2c from type 8011c2fc+0x10; ends when within 0x400 on the
 * axes (or 89999 with +0x54!=0) and calls Ship_EndWarpIn.
 */
#include "common.h"

typedef struct ShipType {
    u8 pad00[0x10];
    s32 speed;
    u8 pad14[0x30];
} ShipType;

typedef struct ShipObj {
    u8 pad0[0x28];
    s32 targetSpeed;
    s32 speed;
    u8 pad30[0x98];
    s16 typeIndex;
} ShipObj;

typedef struct Ship {
    ShipObj *obj;
    u8 pad04[0x10];
    s32 posX;
    s32 posY;
    s32 posZ;
    s32 destX;
    s32 destY;
    s32 destZ;
    u8 pad2C[0x28];
    s32 mode;
    s32 lastDist;
    struct Ship *target;
    u8 pad60[0x4C];
    s32 fallbackX;
    s32 fallbackY;
    s32 fallbackZ;
} Ship;

extern ShipType *g_ShipTypes;
s32 Math_DistanceRefined(void *, void *);
s32 Obj_GetSpeed(void *);
void Ship_EndWarpIn(void *);

void Ship_UpdateWarpIn(Ship *ship) {
    s32 d[3];
    s32 dist;
    s32 done;
    s32 mode;
    s32 t;
    Ship *target;
    ShipType *td;
    s32 limit;

    td = g_ShipTypes;
    td += ship->obj->typeIndex;
    target = ship->target;
    ship->obj->speed = td->speed;
    if (target == 0) {
        d[0] = ship->fallbackX - ship->posX;
        d[1] = ship->fallbackY - ship->posY;
        d[2] = ship->fallbackZ - ship->posZ;
    } else {
        d[0] = target->posX - ship->posX;
        d[1] = target->posY - ship->posY;
        d[2] = target->posZ - ship->posZ;
    }
    ship->posX += d[0] >> 4;
    ship->posY += d[1] >> 4;
    ship->posZ += d[2] >> 4;
    done = 0;
    dist = Math_DistanceRefined(&ship->posX, &ship->destX);
    mode = ship->mode;
    if (mode == 0) {
        t = d[0];
        t = __builtin_abs(t);
        if (t < 0x400) {
            t = d[1];
            t = __builtin_abs(t);
            if (t < 0x400) {
                t = d[2];
                t = __builtin_abs(t);
                if (t < 0x400) goto hit;
            }
        }
        if (ship->lastDist < dist) {
hit:
            ship->destX = ship->posX;
            ship->destY = ship->posY;
            ship->destZ = ship->posZ;
            ship->obj->speed = 0;
            goto fin;
        }
    } else {
        limit = 0x15F8F;
        t = d[0];
        t = __builtin_abs(t);
        if (t <= limit) {
            t = d[1];
            t = __builtin_abs(t);
            if (t <= limit) {
                t = d[2];
                t = __builtin_abs(t);
                if (t <= limit && ((dist << 8) < mode || dist >= ship->lastDist)) {
                    ship->obj->speed = Obj_GetSpeed(ship) << 8;
fin:
                    done = 1;
                    ship->obj->targetSpeed = 0;
                }
            }
        }
    }
    ship->lastDist = dist;
    do { if (done) {
        Ship_EndWarpIn(ship);
    } } while (0);
}
