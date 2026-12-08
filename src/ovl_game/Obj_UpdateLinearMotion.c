#include "common.h"
/** Obj_UpdateLinearMotion @ 0x80094F18 (GAME.OVL) [confirmed]
 * Adds velocity +0xac/+0xb0/+0xb4 to position +0x14/+0x18/+0x1c and, if timer +0xb8 is non-zero, decrements it
 * and at zero calls +0x4c; no direct caller (callback installed by pointer).
 */

typedef struct Obj {
    u8 pad[0x14];
    s32 x, y, z;
    u8 pad2[0x4C - 0x20];
    void (*onExpire)(struct Obj *);
    u8 pad3[0xAC - 0x50];
    s32 vx, vy, vz;
    s32 timer;
} Obj;
void Obj_UpdateLinearMotion(Obj *o) {
    o->x += o->vx;
    o->y += o->vy;
    o->z += o->vz;
    if (o->timer != 0) {
        if (--o->timer <= 0) {
            o->onExpire(o);
        }
    }
}
