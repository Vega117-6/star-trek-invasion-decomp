#include "common.h"
/** Collision_UpdateKnockback @ 0x800B4B4C (GAME.OVL) [confirmed]
 * No direct caller (callback +0x48): adds +0x58 to +0x5C and every 256 subtracts from +0x54; while +0x54>0 moves
 * ship +0xD0 (+0x14..0x1C) along +0xAC*+0x54>>12 and increments angles +0xE/+0x10/+0x12 by +0x54>>5; then calls
 * callback +0x4C.
 */

/* Collision body state: velocity and position (offsets 0xC..0x1C) */
struct ActorBody {
    u8 pad0[0xC];
    s8 flag;        /* 0xC */
    u8 pad1[0x1];
    u16 posX;       /* 0xE */
    u16 posY;       /* 0x10 */
    u16 posZ;       /* 0x12 */
    s32 velX;       /* 0x14 */
    s32 velY;       /* 0x18 */
    s32 velZ;       /* 0x1C */
};

struct Actor {
    u8 pad0[0x4C];
    void (*onKnockback)(void *, void *, void *); /* 0x4C */
    u8 pad1[0x4];
    s32 knockback;      /* 0x54 */
    s32 knockbackStep;  /* 0x58 */
    s32 knockbackAcc;   /* 0x5C */
    u8 pad2[0x4C];
    s32 dirX;           /* 0xAC */
    s32 dirY;           /* 0xB0 */
    s32 dirZ;           /* 0xB4 */
    u8 pad3[0x18];
    struct ActorBody *body; /* 0xD0 */
};

void Collision_UpdateKnockback(struct Actor *actor) {
    struct ActorBody *body;
    s32 sum;
    s32 carry;

    void (*handler)(void *, void *, void *);

    body = actor->body;
    if (body->flag == 0) {
        handler = actor->onKnockback;
        handler(actor, actor, body);
        return;
    }
    sum = actor->knockbackAcc + actor->knockbackStep;
    carry = sum & ~0xFF;
    actor->knockbackAcc = sum;
    if (carry != 0) {
        actor->knockback -= carry >> 8;
        actor->knockbackAcc = (u8)actor->knockbackAcc;
    }
    if (actor->knockback > 0) {
        body->velX += (actor->dirX * actor->knockback) >> 12;
        body->velY += (actor->dirY * actor->knockback) >> 12;
        body->velZ += (actor->dirZ * actor->knockback) >> 12;
        body->posX += actor->knockback >> 5;
        body->posY += actor->knockback >> 5;
        body->posZ += actor->knockback >> 5;
        return;
    }
    handler = actor->onKnockback;
    handler(actor, actor, body);
}
