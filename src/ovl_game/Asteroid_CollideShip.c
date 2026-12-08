#include "common.h"
/** Asteroid_CollideShip @ 0x800C61D0 (GAME.OVL) [confirmed]
 * From Collision_UpdateAll: for each node with +0x58!=0, +0xC<25000 and scale<5, radius max(3000,+0x10); if the
 * ship is inside (cube, then Math_ApproxDistance3) adds (ship pos - node pos)*10 to speed +0x2C..0x34,
 * Player_ResetThrust, Pad_RumbleOnImpact and Collision_PlayBumpFeedback.
 */

typedef struct Ship {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad1[0x2C - 0x20];
    s32 vx, vy, vz;
} Ship;

typedef struct Rock {
    s32 x, y, z;
    s32 dist;
    s32 radius;
    u8 pad0[0x46 - 0x14];
    s16 lod;
    u8 pad1[0x58 - 0x48];
    s16 alive;
    u8 pad2[0x60 - 0x5A];
    struct Rock *next;
} Rock;

extern s16 D_8011C36C;
extern Rock *D_8011DA34;
extern Ship *g_PlayerShips;
extern s32 Math_ApproxDistance3(s32, s32, s32);
extern void Player_CancelManeuvers(s32);
extern void Pad_RumbleOnImpact(Ship *, s32);
extern void Collision_PlayBumpFeedback(void *);

void Asteroid_CollideShip(Ship *ship) {
    s32 d[3];
    s32 a;
    Rock *r;
    s32 limit;
    s32 x, y, z, az;

    if (D_8011C36C == 0) {
        for (r = D_8011DA34; r != 0; r = r->next) {
            if (r->alive != 0 && r->dist < 25000 && r->lod < 5) {
                limit = 3000;
                x = ship->x - r->x;
                d[0] = x;
                y = ship->y - r->y;
                d[1] = y;
                z = ship->z - r->z;
                d[2] = z;
                if (limit < r->radius) {
                    limit = r->radius;
                }
                if (x < 0) x = -x;
                if (y < 0) y = -y;
                az = __builtin_abs(z);
                if (x < limit) if (az < limit) if (Math_ApproxDistance3(x, y, az) < limit) {
                    if (ship == g_PlayerShips) Player_CancelManeuvers(0); else Player_CancelManeuvers(1);
                    ship->vx += (d[0] << 3) + (d[0] << 1);
                    ship->vy += (d[1] << 3) + (d[1] << 1);
                    ship->vz += (d[2] << 3) + (d[2] << 1);
                    Pad_RumbleOnImpact(ship, ship->vz);
                    Collision_PlayBumpFeedback(&ship->x);
                }
            }
        }
    }
}
