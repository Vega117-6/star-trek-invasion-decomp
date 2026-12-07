/** Weapon_DeployGraviticMine @ 0x800AF19C (GAME.OVL) [confirmed]
 * Fire handler assigned to slot 'GRAVITIC MINES' by Weapon_BuildSecondaryList: leaves behind the ship a mine
 * entity model 0x8011a188 with Weapon_SpawnProjectileEntity (sound 0x94, event 0x33 for players).
 */
#include "common.h"

typedef struct Ship {
    u8 *owner;
    u8 pad4[0x14 - 4];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 padEnd[0xFC - 0x20];
    u32 flags;
} Ship;

typedef struct Dir {
    u8 pad0[4];
    s16 x;
    u8 padA[4];
    s16 y;
    u8 pad10[4];
    s16 z;
} Dir;

typedef struct WeaponSlot {
    u8 pad0[8];
    s32 type;
} WeaponSlot;

typedef struct WeaponInfo {
    u8 pad0[0x14];
    u16 reload;
    u8 pad16[0x34 - 0x16];
} WeaponInfo;

typedef struct DirBlock {
    u8 pad[0x1C0];
} DirBlock;

s32 Mission_PostShipEvent(s32, s32, s32, s32, s32);
s32 Snd_Play(s32, s32);
s32 WeaponType_CanFire(s32);
s32 D_800AF644(Ship *, s32 *, s32 *, s16, s32, s32, s32);
extern s16 D_80058DCC;
extern DirBlock D_8005BDC4[];
extern s32 D_80116A24;
extern s32 D_80116A28;
extern s16 D_8011A188;
extern WeaponInfo *D_8011C308;

void Weapon_DeployGraviticMine(Ship *ship, WeaponSlot *slot) {
    Dir *dir;
    s32 scale;
    s32 pos[3];
    s32 vel[3];
    u32 flags;

    if (ship->flags & 0x60000) {
        Mission_PostShipEvent(*(s32 *)(ship->owner + 0x50), 0x33, 0, 0, 0);
        scale = 0x1770;
        dir = (Dir *)&D_8005BDC4[D_80058DCC];
    } else {
        if (!WeaponType_CanFire(slot->type)) {
            return;
        }
        dir = (Dir *)((u8 *)ship + 0x10C);
        scale = 0xFA0;
    }
    pos[0] = ship->posX;
    pos[1] = ship->posY;
    pos[2] = ship->posZ;
    pos[0] = pos[0] - ((dir->x * scale) >> 12);
    pos[1] = pos[1] - ((dir->y * scale) >> 12);
    pos[2] = pos[2] - ((dir->z * scale) >> 12);
    vel[0] = -((dir->x * 0x55F) >> 10);
    vel[1] = -((dir->y * 0x55F) >> 10);
    vel[2] = -((dir->z * 0x55F) >> 10);
    flags = ship->flags;
    if (flags & 0x20000) {
        D_80116A24 = 1;
    } else if (flags & 0x40000) {
        D_80116A28 = 1;
    }
    Snd_Play(0x94, 0xF);
    D_800AF644(ship, &pos[0], &vel[0], D_8011A188, slot->type, D_8011C308[slot->type].reload * 30, 0);
}
