#include "common.h"
/** Weapon_FireChargedEnhancedPolaron @ 0x800FA3A4 (GAME.OVL) [confirmed]
 * Read: player only: WeaponCharge_Stop, MuzzleFlash, screen flash 0x60, Ship_CollectInRange with table radius
 * +0x26 and Ship_ApplyDamage(+0x1E shields,+0x1C hull) to all ships except itself,
 * Cam_StartDecayingShake(10,30), sound 0x93.
 */

typedef struct Cam { u8 pad0[4]; void *target; u8 pad8[0x98 - 8]; s16 mode; } Cam;
typedef struct Ship {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xFC - 0x20];
    s32 flags;
    u8 pad100[8];
    s32 owner;
} Ship;
typedef struct Sel { s32 pad0; s32 pad4; s32 type; } Sel;
typedef struct WType {
    u8 pad[0x1C];
    s16 damage;
    s16 kind;
    u8 pad20[6];
    u16 range;
    u8 pad2[0x34 - 0x28];
} WType;

extern Cam *D_80058C98;
extern Ship *D_80059AD8[];
extern s32 D_80116DA0;
extern WType *D_8011C308;
void WeaponCharge_Stop();
void MuzzleFlash_Spawn(Ship *);
void Fx_AddScreenFlash(s32, s32, s32);
s32 Ship_CollectInRange(Ship *, u16, Ship **, s32);
void Math_NormalizeVector(s32 *, s32 *);
void Stats_CountPlayerHit(Ship *, Ship *);
void Ship_ApplyDamage(Ship *, s32, s32 *, s32 *, s32, s32, s32);
void Cam_StartDecayingShake(s32, s32);
void Snd_PlayAtPosition(s32 *, s32);

void Weapon_FireChargedEnhancedPolaron(Ship *ship, Sel *sel) {
    s32 dir[3];
    s32 unused[2];
    s32 hit;
    s32 i;
    s32 count;
    Ship *target;

    hit = 0;
    if (ship->flags & 0x60000) {
        WeaponCharge_Stop();
        MuzzleFlash_Spawn(ship);
        if (D_80058C98->target == ship && D_80058C98->mode == 0) {
            Fx_AddScreenFlash(0x60, 0x60, 0x60);
        }
        count = Ship_CollectInRange(ship, D_8011C308[sel->type].range, D_80059AD8, 0);
        i = 0;
        if (count > 0) {
            do {
                target = D_80059AD8[i];
                if (target != ship) {
                    dir[0] = target->x - ship->x;
                    dir[1] = target->y - ship->y;
                    dir[2] = target->z - ship->z;
                    Math_NormalizeVector(dir, dir);
                    D_80116DA0 = hit;
                    if (hit == 0) {
                        Stats_CountPlayerHit(target, ship);
                    }
                    Ship_ApplyDamage(target, ship->owner, &ship->x, dir, D_8011C308[sel->type].kind, D_8011C308[sel->type].damage, sel->type);
                    hit = 1;
                }
                i++;
            } while (i < count);
        }
        Cam_StartDecayingShake(10, 30);
        Snd_PlayAtPosition(&ship->x, 0x93);
    }
}
