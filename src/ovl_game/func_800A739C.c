/** Ai_UpdateStopMotion @ 0x800A739C (GAME.OVL) [confirmed]
 * Reduces the rotation speeds obj+0x60..0x68 by obj+0x94 per frame and the speed ext+0x2C by obj+0x98, moves the
 * ship along the stored direction; when all are zero clears obj+0xFC 0x800 and calls Ai_FinishOrder.
 */
#include "common.h"

typedef struct Body {
    u8 pad0[0x2C];
    s32 speed;
} Body;

typedef struct Ship {
    Body *body;
    u8 pad04[10];
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0x40];
    s32 spinX;
    s32 spinY;
    s32 spinZ;
    u8 pad6C[0x28];
    s32 spinDecay;
    s32 speedDecay;
    u8 pad9C[0x10];
    s32 accX;
    s32 accY;
    s32 accZ;
    u8 padB8[0xC4 - 0xB8];
    s16 dirX;
    s16 dirY;
    s16 dirZ;
    u8 padCA[0xFC - 0xCA];
    s32 flags;
} Ship;

void Ai_FinishOrder(Ship *s);

void Ai_UpdateStopMotion(Ship *s) {
    if (s->spinX > 0) {
        s->spinX -= s->spinDecay;
        if (s->spinX < 0) {
            s->spinX = 0;
        }
    }
    if (s->spinY > 0) {
        s->spinY -= s->spinDecay;
        if (s->spinY < 0) {
            s->spinY = 0;
        }
    }
    if (s->spinZ > 0) {
        s->spinZ -= s->spinDecay;
        if (s->spinZ < 0) {
            s->spinZ = 0;
        }
    }
    s->accX += s->spinX;
    if (s->accX & ~0xFF) {
        s->rotX = s->accX >> 8;
        s->accX = (u8)s->accX;
    }
    s->accY += s->spinY;
    if (s->accY & ~0xFF) {
        s->rotY = -(s->accY >> 8);
        s->accY = (u8)s->accY;
    }
    s->accZ += s->spinZ;
    if (s->accZ & ~0xFF) {
        s->rotZ = s->accZ >> 8;
        s->accZ = (u8)s->accZ;
    }
    if (s->body->speed != 0) {
        s->body->speed -= s->speedDecay;
        if (s->body->speed <= 0) {
            s->body->speed = 0;
        }
    }
    s->x += (s->dirX * (s->body->speed >> 8)) >> 12;
    s->y += (s->dirY * (s->body->speed >> 8)) >> 12;
    s->z += (s->dirZ * (s->body->speed >> 8)) >> 12;
    if (s->body->speed == 0 && s->spinX == 0 && s->spinY == 0 && s->spinZ == 0) {
        s->flags &= ~0x800;
        Ai_FinishOrder(s);
    }
}
