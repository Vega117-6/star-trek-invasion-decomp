/** Ai_OrderSetMotion @ 0x800A6EFC (GAME.OVL) [confirmed]
 * Handler for type 6: installs Ship_UpdateMotion; if the previous opcode (ext+0x76) differs from the current one
 * it freezes direction/speed and sets obj+0xFC|=0x800 (free motion); ext+0x28 = arg1<<8, target rotations
 * obj+0x54/58/5C = arg2..arg4, arg5 (1..10) acceleration time (10 = immediate).
 */
#include "common.h"

typedef struct Body { u8 pad0[0x28]; s32 speed; s32 speedTarget; u8 pad30[0x46]; s16 mode; s16 modeOld; } Body;
typedef struct Ship {
    Body *body; u8 pad4[0x44]; void *update; u8 pad4c[8];
    s32 vx; s32 vy; s32 vz;
    s32 ax; s32 ay; s32 az;
    u8 pad6c[0x28];
    s32 field94; s32 field98;
    u8 pad9c[0x10];
    s32 rx; s32 ry; s32 rz;
    u8 padb8[0xC];
    u16 hx; u16 hy; u16 hz;
    u8 padCA[0x32];
    s32 flags;
    u8 pad100[0x10];
    u16 s110; u8 pad112[4]; u16 s116; u8 pad118[4]; u16 s11c;
} Ship;
typedef struct Obj { u8 pad0[0x1C]; Ship *ship; } Obj;
typedef struct Order { u8 pad0[4]; Obj *obj; s32 speed; s32 x; s32 y; s32 z; s32 mode; } Order;

s32 Ai_IsPlacedObjectAlive(void *);
s32 Obj_GetSpeed(void *);
extern void Ship_UpdateMotion();

void Ai_OrderSetMotion(Order *order) {
    Obj *obj = order->obj;
    s32 mode = order->mode;
    s32 speed = order->speed;
    s32 x = order->x;
    s32 y = order->y;
    s32 z = order->z;
    Ship *ship;

    if (Ai_IsPlacedObjectAlive(obj)) {
        ship = obj->ship;
        ship->update = Ship_UpdateMotion;
        if (ship->body->mode != ship->body->modeOld) {
            ship->ax = 0;
            ship->ay = 0;
            ship->az = 0;
            ship->rx = 0;
            ship->ry = 0;
            ship->rz = 0;
            ship->flags |= 0x800;
            ship->body->speedTarget = Obj_GetSpeed(ship) << 8;
            ship->hx = ship->s110;
            ship->hy = ship->s116;
            ship->hz = ship->s11c;
        }
        ship->vx = x;
        ship->vy = y;
        ship->vz = z;
        ship->body->speed = speed << 8;
        if (mode < 1 || mode > 10) {
            mode = 10;
        }
        if (mode < 2) {
            mode = 1;
        }
        if (mode == 10) {
            ship->ax = ship->vx;
            ship->ay = ship->vy;
            ship->az = ship->vz;
            ship->body->speedTarget = ship->body->speed;
            ship->field94 = 150;
            ship->field98 = 525;
        } else {
            ship->field94 = mode * 3;
            ship->field98 = mode * 35;
        }
    }
}
