/** Weapon_FireChargedTrilithiumMines @ 0x800FB468 (GAME.OVL) [confirmed]
 * Read: identical to FireChargedGraviticMines but model 8011A18A: loaded mine via Weapon_SpawnProjectileEntity
 * (param_7=1), life table +0x18*30, sounds 0x94/0xD4.
 */
#include "common.h"

typedef struct Ship {
    u8 pad0[0x14];
    s32 pos[3];
    u8 pad20[0xFC - 0x20];
    s32 flags;
    u8 pad100[0x110 - 0x100];
    s16 velX;
    u8 pad112[4];
    s16 velY;
    u8 pad118[4];
    s16 velZ;
} Ship;

typedef struct WeaponDef {
    s32 pad0;
    s32 pad4;
    s32 slot;
} WeaponDef;

typedef struct MineInfo {
    u8 pad0[0x18];
    u16 cost;
} MineInfo;

void WeaponCharge_Stop(Ship *ship, WeaponDef *def);
void D_800AF644(Ship *ship, s32 *pos, s32 *vel, s16 a3, s32 slot, s32 b, s32 c);
void Snd_Play(s32 a, s32 b);
void Snd_PlayAtPosition(s32 *pos, s32 id);

extern s32 D_80116A24;
extern s32 D_80116A28;
extern s16 D_8011A18A;
extern u8 *D_8011C308;

void Weapon_FireChargedTrilithiumMines(Ship *ship, WeaponDef *def) {
    s32 pos[3];
    s32 vel[3];
    s32 flags;

    WeaponCharge_Stop(ship, def);
    pos[0] = ship->pos[0];
    pos[1] = ship->pos[1];
    pos[2] = ship->pos[2];
    pos[0] = pos[0] - ((ship->velX * 0x7D) >> 7);
    pos[1] = pos[1] - ((ship->velY * 0x7D) >> 7);
    pos[2] = pos[2] - ((ship->velZ * 0x7D) >> 7);
    vel[0] = -((ship->velX * 0x55F) >> 10);
    vel[1] = -((ship->velY * 0x55F) >> 10);
    vel[2] = -((ship->velZ * 0x55F) >> 10);
    flags = ship->flags;
    if (flags & 0x20000) {
        D_80116A24 = 1;
    } else if (flags & 0x40000) {
        D_80116A28 = 1;
    }
    D_800AF644(ship, pos, vel, D_8011A18A, def->slot,
                           ((MineInfo *)(D_8011C308 + def->slot * 0x34))->cost * 0x1E, 1);
    Snd_Play(0x94, 0xF);
    Snd_PlayAtPosition(ship->pos, 0xD4);
}
