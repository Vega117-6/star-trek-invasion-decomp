#include "common.h"
/** Ship_UpdateAppear @ 0x800A61C8 (GAME.OVL) [confirmed]
 * Read: +0xb8++, at 1 Snd_PlayAtPosition(0x13), at >=0x5a restores +0x40 from +0x44 and clears 0x400000 of
 * +0xfc, then +0x4C.
 */

void Snd_PlayAtPosition(void *pos, s32 id);
typedef struct Target { u8 pad0[0xC]; s8 active; u8 pad1[7]; u8 pos[0x2C]; s32 cur; s32 saved; u8 pad2[0xB4]; s32 flags; } Target;
typedef struct Ship { u8 pad0[0x4C]; void (*next)(void *); u8 pad1[0x68]; s32 timer; u8 pad2[0x14]; Target *target; } Ship;

void Ship_UpdateAppear(Ship *ship) {
    Target *target;

    target = ship->target;
    if (target->active != 0) {
        ship->timer++;
        if (ship->timer == 1) {
            Snd_PlayAtPosition(&target->pos[0], 0x13);
        }
        if (ship->timer >= 0x5A) {
            target->cur = target->saved;
            target->flags &= 0xFFBFFFFF;
            ship->next(ship);
        }
    } else {
        ship->next(ship);
    }
}
