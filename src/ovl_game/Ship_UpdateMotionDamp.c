#include "common.h"
/** Ship_UpdateMotionDamp @ 0x800BDAD8 (GAME.OVL) [confirmed]
 * Timer callback: if +0xfc&0x40000==0 sets +0x100|=0x10000 and reduces the displacement (pos minus previous pos)
 * by factor +0x54/256, which grows by 10 per frame up to 255; speed +0x2c from Math_ApproxDistance3, for +0xb8
 * frames; then clears the flag and closes.
 */

typedef struct ShipEffect {
    u8 pad0[0x2C];
    s32 distance;
} ShipEffect;

typedef struct ShipBody {
    ShipEffect *effect;
    u8 pad4[8];
    s8 active;
    u8 padD[7];
    s32 pos[3];
    s32 ref[3];
    u8 pad2C[0xD4];
    s32 flags;
    s32 flags2;
} ShipBody;

typedef struct Ship {
    u8 pad0[0x4C];
    void (*update)(struct Ship *);
    u8 pad50[4];
    s32 damp;
    u8 pad58[0x60];
    s32 counter;
    u8 padBC[0x14];
    ShipBody *body;
} Ship;

s32 Math_ApproxDistance3(s32, s32, s32, s32);

void Ship_UpdateMotionDamp(Ship *ship) {
    ShipBody *body = ship->body;
    s32 d[3];
    s32 flags;

    if (body->active == 0) {
        ship->update(ship);
    } else {
        if (!(body->flags2 & 0x40000)) {
            body->flags |= 0x10000;
            d[0] = body->pos[0] - body->ref[0];
            d[1] = body->pos[1] - body->ref[1];
            d[2] = body->pos[2] - body->ref[2];
            d[0] = d[0] - ((d[0] * ship->damp) >> 8);
            d[1] = d[1] - ((d[1] * ship->damp) >> 8);
            d[2] = d[2] - ((d[2] * ship->damp) >> 8);
            if (body->effect != 0) {
                body->effect->distance = Math_ApproxDistance3(d[0], d[1], d[2], d[0]);
            }
            if (ship->damp < 0xFF) {
                ship->damp = ship->damp + 10;
            } else {
                ship->damp = 0xFF;
            }
            body->pos[0] -= d[0];
            body->pos[1] -= d[1];
            body->pos[2] -= d[2];
            ship->counter--;
            if (ship->counter > 0) {
                return;
            }
        }
        flags = body->flags;
        if (flags & 0x10000) {
            body->flags = flags ^ 0x10000;
        }
        ship->update(ship);
    }
}
