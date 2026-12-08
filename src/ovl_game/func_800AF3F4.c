#include "common.h"
/** Weapon_DeployTrilithiumMine @ 0x800AF3F4 (GAME.OVL) [confirmed]
 * Fire handler assigned to slot 'TRILITHIUM MINES' by Weapon_BuildSecondaryList: like the gravitic mine but with
 * model 0x8011a18a.
 */

typedef struct Dir {
    u8 pad0[4];
    s16 x;
    u8 pad6[4];
    s16 y;
    u8 padC[4];
    s16 z;
} Dir;
typedef struct Ship {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xFC - 0x20];
    s32 flags;
    u8 pad100[0x10C - 0x100];
    Dir dir;
} Ship;
typedef struct Sel { s32 pad0; s32 pad4; s32 type; } Sel;
typedef struct WType { u8 pad[0x14]; u16 mineLife; u8 pad2[0x34 - 0x16]; } WType;

extern s16 D_80058DCC;
extern Dir D_8005BDC4[];
extern s32 D_80116A24;
extern s32 D_80116A28;
extern s16 D_8011A18A;
extern WType *D_8011C308;
s32 WeaponType_CanFire(s32);
void Snd_Play(s32, s32);
void D_800AF644(void *, s32 *, s32 *, s16, s32, s32, s32);

void Weapon_DeployTrilithiumMine(Ship *ship, Sel *sel) {
    s32 pos[3];
    s32 vel[3];
    Dir *dir;

    if (ship->flags & 0x60000) {
        dir = (Dir *)((u8 *)D_8005BDC4 + D_80058DCC * 0x1C0);
    } else {
        if (WeaponType_CanFire(sel->type) == 0) {
            return;
        }
        dir = &ship->dir;
    }
    pos[0] = ship->x;
    pos[1] = ship->y;
    pos[2] = ship->z;
    pos[0] = pos[0] - ((dir->x * 125) >> 7);
    pos[1] = pos[1] - ((dir->y * 125) >> 7);
    pos[2] = pos[2] - ((dir->z * 125) >> 7);
    vel[0] = -((dir->x * 0x55F) >> 10);
    vel[1] = -((dir->y * 0x55F) >> 10);
    vel[2] = -((dir->z * 0x55F) >> 10);
    if (ship->flags & 0x20000) {
        D_80116A24 = 1;
    } else if (ship->flags & 0x40000) {
        D_80116A28 = 1;
    }
    Snd_Play(0x94, 0xF);
    D_800AF644(ship, pos, vel, D_8011A18A, sel->type, D_8011C308[sel->type].mineLife * 30, 0);
}
