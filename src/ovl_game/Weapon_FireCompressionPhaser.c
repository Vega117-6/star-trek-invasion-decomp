#include "common.h"
/** Weapon_FireCompressionPhaser @ 0x800B3100 (GAME.OVL) [confirmed]
 * Fire handler assigned to slot 'COMPRESSION PHASER' by Weapon_BuildPrimaryList 0x8007c24c: Beam_Alloc beam with
 * colour scaled by Color_ScaleByIntensity.
 */

typedef struct Vec3 { s32 x, y, z; } Vec3;
typedef struct PlayerSlot { u8 pad[448]; } PlayerSlot;
typedef struct ShipData { u8 pad0[0x6E]; s16 colorIndex; u8 pad70[0xC8 - 0x70]; s16 mountClass; } ShipData;
typedef struct Ship { ShipData *data; u8 pad4[0x14 - 4]; Vec3 pos; u8 pad20[0xFC - 0x20]; u32 flags; u8 pad100[0x10C - 0x100]; u8 mountState; } Ship;
typedef struct Weapon { u8 pad0[8]; s32 type; } Weapon;
typedef struct BeamPart { s32 field0; s32 field4; s32 field8; } BeamPart;
typedef struct Beam {
    u8 pad0[8]; u32 flags; u8 pad0C[0x18 - 0xC]; void *owner; Vec3 pos; u8 pad28[0x40 - 0x28];
    s32 vel0; s32 vel1; s32 vel2; u8 pad4C[0x94 - 0x4C]; s32 field94; s32 field98; s32 field9C;
    u8 padA0[0xB0 - 0xA0]; BeamPart part; u8 padBC[0xC8 - 0xBC]; s32 color;
} Beam;
typedef struct Hardpoints { u32 mask; u32 pad[3]; } Hardpoints;
typedef struct MountClass { u8 pad0[0x28]; Hardpoints *points; u8 count; u8 pad2D[68 - 0x2D]; } MountClass;
typedef struct WeaponStats { u8 pad0[4]; u16 field4; u8 pad6[0x14 - 6]; u16 field14; u8 pad16[52 - 0x16]; } WeaponStats;
extern s16 D_80058DCC;
extern PlayerSlot D_8005BDC4[];
extern MountClass *D_8011C2FC;
extern WeaponStats *D_8011C308;
extern s32 D_80116B30[];
extern s32 WeaponType_CanFire(s32 type);
extern Beam *Beam_Alloc(Ship *ship, s32 kind, s32 flag);
extern void Ship_GetHardpointPos(Ship *ship, s32 index, Vec3 *out);
extern s32 Color_ScaleByIntensity(s32 color, s32 intensity);
extern void Snd_PlayAtPosition(Vec3 *pos, s32 sound);

void Weapon_FireCompressionPhaser(Ship *ship, Weapon *weapon) {
    void *owner;
    MountClass *mount;
    Hardpoints *points;
    Beam *beam;
    BeamPart *part;
    s32 i;
    s32 z;
    Vec3 pos;

    if (ship->flags & 0x60000) {
        owner = &D_8005BDC4[D_80058DCC];
    } else {
        if (WeaponType_CanFire(weapon->type) == 0) {
            return;
        }
        owner = &ship->mountState;
    }
    mount = &D_8011C2FC[ship->data->mountClass];
    points = mount->points;
    for (i = 0; i < mount->count; i++, points++) {
        if (points->mask & (1 << weapon->type)) {
            beam = Beam_Alloc(ship, 3, weapon->type);
            if (beam != 0) {
                beam->owner = owner;
                beam->flags |= 3;
                Ship_GetHardpointPos(ship, i, &pos);
                part = &beam->part;
                if (pos.y < 0x8C) {
                    pos.y = 0x8C;
                }
                beam->pos.x = pos.x;
                beam->pos.y = pos.y;
                z = pos.z;
                beam->vel0 = 0;
                beam->vel1 = 0;
                beam->vel2 = 0x1000;
                beam->field98 = 0;
                beam->field94 = 0;
                beam->pos.z = z;
                if (ship->data != 0 && ship->data->colorIndex != 0) {
                    beam->color = Color_ScaleByIntensity(0x20B0, D_80116B30[ship->data->colorIndex]);
                } else {
                    beam->color = 0x20B0;
                }
                beam->field9C = D_8011C308[weapon->type].field14 * 30;
                part->field0 = 0x8CA0;
                part->field4 = D_8011C308[weapon->type].field4;
                part->field8 = 0;
            }
        }
    }
    Snd_PlayAtPosition(&ship->pos, 0x1A);
}
