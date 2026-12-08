#include "common.h"
/** Weapon_FireChargedGraviticMines @ 0x800FB250 (GAME.OVL) [confirmed]
 * Read: WeaponCharge_Stop, loaded mine (param_7=1 -> +0x100|=0x80000) at pos - Z axis*0x7D>>7 with velocity -Z
 * axis*0x55F>>10, model 8011A188, life table +0x18*30, 80116A24/A28=1, sounds 0x94 and 0xD4.
 */

typedef struct Ship {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xFC - 0x20];
    s32 flags;
    u8 pad100[0x110 - 0x100];
    s16 vx;
    u8 pad112[4];
    s16 vy;
    u8 pad118[4];
    s16 vz;
} Ship;
typedef struct Sel { s32 pad0; s32 pad4; s32 type; } Sel;
typedef struct WType { u8 pad[0x18]; u16 mineLife; } WType;

extern s32 D_80116A24;
extern s32 D_80116A28;
extern s16 D_8011A188;
extern u8 *D_8011C308;
void WeaponCharge_Stop();
void Snd_Play(s32, s32);
void Snd_PlayAtPosition(void *, s32);
void D_800AF644(void *, s32 *, s32 *, s16, s32, s32, s32);

void Weapon_FireChargedGraviticMines(Ship *ship, Sel *sel) {
    s32 pos[3];
    s32 vel[3];

    WeaponCharge_Stop();
    pos[0] = ship->x;
    pos[1] = ship->y;
    pos[2] = ship->z;
    pos[0] = pos[0] - ((ship->vx * 125) >> 7);
    pos[1] = pos[1] - ((ship->vy * 125) >> 7);
    pos[2] = pos[2] - ((ship->vz * 125) >> 7);
    vel[0] = -((ship->vx * 0x55F) >> 10);
    vel[1] = -((ship->vy * 0x55F) >> 10);
    vel[2] = -((ship->vz * 0x55F) >> 10);
    if (ship->flags & 0x20000) {
        D_80116A24 = 1;
    } else if (ship->flags & 0x40000) {
        D_80116A28 = 1;
    }
    D_800AF644(ship, pos, vel, D_8011A188, sel->type, ((WType *)(D_8011C308 + sel->type * 0x34))->mineLife * 30, 1);
    Snd_Play(0x94, 0xF);
    Snd_PlayAtPosition(&ship->x, 0xD4);
}
