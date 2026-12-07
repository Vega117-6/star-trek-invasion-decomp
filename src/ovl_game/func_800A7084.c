/** Ship_UpdateMotion @ 0x800A7084 (GAME.OVL) [confirmed]
 * Read: moves +0x60..68 toward +0x54..5c with step +0x94, accumulates +0x2c..34 and writes angles
 * +0xe/+0x10/+0x12 on 8-bit carry, moves ext+0x2c toward ext+0x28 with step +0x98; caller
 * Ship_UpdateBreakApartController.
 */
#include "common.h"

typedef struct ShipObj {
    u8 pad0[0x28];
    s32 targetSpeed;
    s32 speed;
} ShipObj;

typedef struct Ship {
    ShipObj *obj;
    u8 pad04[0x0A];
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad20[0x34];
    s32 targetX;
    s32 targetY;
    s32 targetZ;
    s32 curX;
    s32 curY;
    s32 curZ;
    u8 pad6C[0x28];
    s32 step;
    s32 accel;
    u8 pad9C[0x10];
    s32 accX;
    s32 accY;
    s32 accZ;
    u8 padB8[0x0C];
    s16 dirX;
    s16 dirY;
    s16 dirZ;
} Ship;

void Ship_UpdateMotion(Ship *ship) {
    if (ship->curX != ship->targetX) {
        if (ship->targetX > 0) {
            ship->curX += ship->step;
            if (ship->targetX < ship->curX) ship->curX = ship->targetX;
        } else {
            ship->curX -= ship->step;
            if (ship->curX < ship->targetX) ship->curX = ship->targetX;
        }
    }
    if (ship->curY != ship->targetY) {
        if (ship->targetY > 0) {
            ship->curY += ship->step;
            if (ship->targetY < ship->curY) ship->curY = ship->targetY;
        } else {
            ship->curY -= ship->step;
            if (ship->curY < ship->targetY) ship->curY = ship->targetY;
        }
    }
    if (ship->curZ != ship->targetZ) {
        if (ship->targetZ > 0) {
            ship->curZ += ship->step;
            if (ship->targetZ < ship->curZ) ship->curZ = ship->targetZ;
        } else {
            ship->curZ -= ship->step;
            if (ship->curZ < ship->targetZ) ship->curZ = ship->targetZ;
        }
    }
    {
        s32 a = ship->accX + ship->curX;
        ship->accX = a;
        if (a & ~0xFF) {
            ship->rotX = a >> 8;
            ship->accX = (u8)ship->accX;
        }
    }
    {
        s32 a = ship->accY + ship->curY;
        ship->accY = a;
        if (a & ~0xFF) {
            ship->rotY = -(a >> 8);
            ship->accY = (u8)ship->accY;
        }
    }
    {
        s32 a = ship->accZ + ship->curZ;
        ship->accZ = a;
        if (a & ~0xFF) {
            ship->rotZ = a >> 8;
            ship->accZ = (u8)ship->accZ;
        }
    }
    if (ship->obj->speed < ship->obj->targetSpeed) {
        ship->obj->speed += ship->accel;
        if (ship->obj->speed > ship->obj->targetSpeed) ship->obj->speed = ship->obj->targetSpeed;
    }
    if (ship->obj->speed > ship->obj->targetSpeed) {
        ship->obj->speed -= ship->accel;
        if (ship->obj->speed < ship->obj->targetSpeed) ship->obj->speed = ship->obj->targetSpeed;
    }
    ship->posX += (ship->dirX * (ship->obj->speed >> 8)) >> 12;
    ship->posY += (ship->dirY * (ship->obj->speed >> 8)) >> 12;
    ship->posZ += (ship->dirZ * (ship->obj->speed >> 8)) >> 12;
}
