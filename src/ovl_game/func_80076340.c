#include "common.h"
/** Player_OnShipDestroyed @ 0x80076340 (GAME.OVL) [confirmed]
 * String 'Player Craft Destroyed' (Msg_Push); installed by Mission_SpawnPlayer and Versus_ResetPlayerShip; stops
 * weapons and vibration, sets the death camera and callback 0x80076564 (in versus calls 0x800C94FC).
 */

typedef struct DeathCam {
    s16 active;
    s16 pad2;
    s32 ship;
    s32 x, y, z;
    u8 pad14[0x58 - 0x14];
    s16 mode;
    s16 pad5A;
} DeathCam;

typedef struct PlayerShip {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad20[0x48 - 0x20];
    void *updateFn;
    u8 pad4C[4];
    void *drawFn;
    s32 f54, f58, f5C;
    u8 pad60[0xAC - 0x60];
    s32 dx, dy, dz;
    s32 timer;
    u8 padBC[0x110 - 0xBC];
    s16 vx;
    u8 pad112[4];
    s16 vy;
    u8 pad118[4];
    s16 vz;
} PlayerShip;

typedef struct PlayerSlot {
    u8 pad[0x1C0 - 2];
    s16 flag;
} PlayerSlot;

extern void Weapon_StopFiring(s32);
extern void Pad_StopVibration(s32);
extern void Tractor_ReleaseHeldObjectOfShip(PlayerShip *);
extern void Msg_Push(s32, s32, s32, s32, s32);
extern void Versus_StartMatchEnd(PlayerShip *);
extern void Cam_SaveState(s32);
extern void Callback_Nop(void);
extern void Player_UpdateDeathSequence(void);
extern PlayerShip *g_PlayerShips;
extern s32 D_8004F928;
extern s16 D_80058E14[];
extern u16 D_80059066;
extern DeathCam D_8005B470[];
extern s32 D_8005BD00;
extern s16 D_8005BE72[];

void Player_OnShipDestroyed(PlayerShip *ship) {
    s32 idx;
    s16 one;
    DeathCam *cam;

    idx = ship != g_PlayerShips;
    Weapon_StopFiring(idx);
    Pad_StopVibration(idx);
    Tractor_ReleaseHeldObjectOfShip(ship);
    Msg_Push(D_8004F928, 0x3C, idx, -1, 0);

    *(s16 *)((u8 *)D_8005BE72 + idx * 0x1C0) = 1;
    if (D_8005BD00 != 0) {
        Versus_StartMatchEnd(ship);
        return;
    }
    *(s16 *)((u8 *)D_80058E14 + idx * 2) = 1;
    D_80059066 += 1;
    Cam_SaveState(idx);
    cam = &D_8005B470[idx];
    cam->active = 1;
    cam->mode = 2;
    cam->ship = (s32)ship;
    cam->x = ship->x;
    cam->y = ship->y;
    cam->z = ship->z;
    cam->x += (ship->vx * 0x659) >> 10;
    cam->y += (ship->vy * 0x659) >> 10;
    cam->z += (ship->vz * 0x659) >> 10;
    ship->dx = cam->x - ship->x;
    ship->dy = cam->y - ship->y;
    ship->dz = cam->z - ship->z;
    ship->drawFn = Callback_Nop;
    ship->updateFn = Player_UpdateDeathSequence;
    ship->timer = 0x96;
    ship->f54 = 0;
    ship->f58 = idx;
    ship->f5C = 0;
}
