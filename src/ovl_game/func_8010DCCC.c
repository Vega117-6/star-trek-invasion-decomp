#include "common.h"
/** Ship_UpdateFighterDeathDrift @ 0x8010DCCC (GAME.OVL) [confirmed]
 * Disassembled (absent from the index): steers velocity +0x2c..0x34 with average (13*v+dir*obj+0x54)/15 toward
 * the player (0x80115ed4) or the camera, renormalizes, counts frames in +0xb8 (-1) and +0x58 (at 16 arms +0x50 =
 * 0x800c0fd8); at +0xb8<=0 calls that destruction callback. Callback +0x48 of fighter death (alternative to
 * Ship_OnDestroyed).
 */

typedef struct Ship {
    u8 pad0[0x14];
    s32 pos[3];
    u8 padp[0xC];
    s32 vel[3];
    u8 pad1[0x18];
    void (*onUpdate)(struct Ship *, s32, s32);
    s32 speed;
    s32 timer;
    u8 pad2[0x5C];
    s32 life;
} Ship;

extern s32 D_80058DB4;
extern s16 D_8011E164;
extern s32 D_80058DA4;
extern s32 D_80058DA8;
extern s32 D_80058DAC;
extern Ship *D_80115ED4;

extern void Math_NormalizeVector(s32 *, s32 *);
extern void Ship_OnDestroyed(Ship *, s32, s32);

void Ship_UpdateFighterDeathDrift(Ship *ship) {
    s32 dir[3]; s32 x; s32 y; s32 v2; s32 sp; s32 l; s32 z; 

    if (D_80058DB4 != 0 && D_8011E164 == 0) {
        dir[0] = -D_80058DA4;
        dir[1] = -D_80058DA8;
        dir[2] = -D_80058DAC;
    } else {
        dir[0] = D_80115ED4->pos[0] - ship->pos[0];
        dir[1] = D_80115ED4->pos[1] - ship->pos[1];
        dir[2] = D_80115ED4->pos[2] - ship->pos[2];
    }
    Math_NormalizeVector(dir, dir);
    dir[0] = (dir[0] * ship->speed) >> 12;
    dir[1] = (dir[1] * ship->speed) >> 12;
    dir[2] = (dir[2] * ship->speed) >> 12;
    ship->vel[0] = (ship->vel[0] * 13 + dir[0]) / 14;
    ship->vel[1] = (ship->vel[1] * 13 + dir[1]) / 14;
    ship->vel[2] = (ship->vel[2] * 13 + dir[2]) / 14;
    Math_NormalizeVector(ship->vel, ship->vel);
    {
        x = ship->vel[0] * *(volatile s32 *)&ship->speed;
        y = ship->vel[1] * *(volatile s32 *)&ship->speed;
        v2 = *(volatile s32 *)&ship->vel[2]; sp = *(volatile s32 *)&ship->speed;  do { } while (0); l = *(volatile s32 *)&ship->life; z = v2 * sp;
        ship->life = l - 1;
        ship->vel[0] = x >> 12;
        ship->vel[1] = y >> 12;
        ship->vel[2] = z >> 12;
    }
    if (++ship->timer >= 16) {
        ship->onUpdate = Ship_OnDestroyed;
    }
    if (ship->life <= 0) {
        ship->onUpdate = Ship_OnDestroyed;
        ship->onUpdate(ship, y, x);
    }
}
