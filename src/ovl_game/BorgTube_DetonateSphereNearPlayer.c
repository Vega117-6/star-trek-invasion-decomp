#include "common.h"
/** BorgTube_DetonateSphereNearPlayer @ 0x800D02BC (GAME.OVL) [confirmed]
 * Sole caller BorgTube_UpdateSphere 80102D24 (it is not a mine): if player 0 80115ED4 is within 0x4E20
 * (|dx|,|dy|,|dz| and Math_ApproxDistance3) does red flash 0x2C, Ship_ApplyDamage(50,50), Cam_StartShake(10,10),
 * Snd_PlayExplosion and calls the destructor +0x50 of the object.
 */

typedef struct {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0x50 - 0x20];
    void (*destroy)(void *);
} Sphere;

extern Sphere *g_PlayerShips;

int abs(int);
s32 Math_ApproxDistance3(s32, s32, s32);
void Fx_AddScreenFlash(s32, s32, s32);
void Ship_ApplyDamage(void *, s32, void *, s32 *, s32, s32, s32);
void Cam_StartShake(s32, s32);
void Snd_PlayExplosion(void *, s32);

void BorgTube_DetonateSphereNearPlayer(Sphere *sphere) {
    s32 delta[3];
    s32 dx;
    s32 dy;
    s32 dz;
    s32 ax;
    s32 ay;
    s32 az;

    dx = g_PlayerShips->x - sphere->x;
    delta[0] = dx;
    dy = g_PlayerShips->y - sphere->y;
    delta[1] = dy;
    dz = g_PlayerShips->z - sphere->z;
    delta[2] = dz;
    if ((abs(dx) | abs(dy) | abs(dz)) < 0x4E21) {
        if (Math_ApproxDistance3(dx, dy, dz) < 0x4E21) {
            Fx_AddScreenFlash(0x2C, 0, 0);
            Ship_ApplyDamage(g_PlayerShips, 0, &sphere->x, delta, 0x32, 0x32, 0);
            Cam_StartShake(0xA, 0xA);
            Snd_PlayExplosion(&sphere->x, -2);
            sphere->destroy(sphere);
        }
    }
}
