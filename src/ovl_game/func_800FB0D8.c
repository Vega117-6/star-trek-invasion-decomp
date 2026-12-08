#include "common.h"
/** Weapon_FireChargedPlasmaBurst @ 0x800FB0D8 (GAME.OVL) [confirmed]
 * Read: does not fire: WeaponCharge_Stop, creates object (draw +0x40=800facac, life +0xB8=0xF0=240 frames) with
 * the 3 hardpoint positions (+0x58,+0x60,+0x68) and sets ship+0x104|=0x20, which enables
 * Weapon_FirePlasmaBurstVolley for the primaries.
 */

typedef struct ShipData {
    u8 pad0[0xC8];
    s16 weaponLevel;
} ShipData;

typedef struct Ship {
    ShipData *data;
    u8 pad4[0x100];
    u32 flags104;
} Ship;

typedef struct WeaponLevel {
    u8 pad0[0x2C];
    u8 hardpointCount;
    u8 pad2D[0x44 - 0x2D];
} WeaponLevel;

typedef struct PlasmaBurst {
    u8 pad0[0x40];
    void (*update)(void);
    u8 pad44[0x10];
    Ship *owner;
    u8 pad58[0xB8 - 0x58];
    s32 lifetime;
} PlasmaBurst;

extern WeaponLevel *D_8011C2FC;

extern void WeaponCharge_Stop(void);
extern PlasmaBurst *Obj_Create(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void func_800FACAC(void);
extern void Ship_GetHardpointPos(Ship *ship, s32 index, s32 *pos);

void Weapon_FireChargedPlasmaBurst(Ship *ship) {
    PlasmaBurst *burst;
    WeaponLevel *level;
    s16 *points;
    s32 pos[3];
    s32 i;

    WeaponCharge_Stop();
    burst = Obj_Create(0, 0, 0, 0, 1);
    burst->lifetime = 0xF0;
    burst->update = func_800FACAC;
    ship->flags104 |= 0x20;
    burst->owner = ship;
    level = &D_8011C2FC[ship->data->weaponLevel];
    points = (s16 *)((u8 *)burst + 0x54);
    for (i = 0; i < level->hardpointCount; i++) {
        Ship_GetHardpointPos(ship, i, pos);
        if (pos[2] > 0) {
            if (pos[0] < -300) {
                points[2] = pos[0];
                points[3] = pos[1];
                points[4] = pos[2];
            } else if (pos[0] >= 301) {
                points[10] = pos[0];
                points[11] = pos[1];
                points[12] = pos[2];
            } else {
                points[6] = pos[0];
                points[7] = pos[1];
                points[8] = pos[2];
            }
        }
    }
    points[14] = -4;
    points[15] = -2;
    points[16] = 0;
    points[17] = -2;
    points[18] = -4;
}
