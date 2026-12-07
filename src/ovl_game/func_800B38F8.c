/** Projectile_SpawnFromTemplate @ 0x800B38F8 (GAME.OVL) [confirmed]
 * Chooses the template per race 80116B5C[ship class +0x2D] entry weapon*0x10, fires with Proj_FireFromShip
 * 800723EC and completes with Projectile_ApplyTemplate; sole caller Weapon_FirePlasmaBurstVolley 800FA9C4
 * (weapon 2, direction from 80119F9C); matrices 8005BDC4/8005BF84 for players.
 */
#include "common.h"

typedef struct Owner { u8 pad[0xC8]; s16 classIndex; } Owner;
typedef struct Ship { Owner *owner; u8 pad0[0xFC - 4]; u32 flags; u8 pad1[0x10C - 0x100]; u8 matrix[32]; } Ship;
typedef struct ShipClass { u8 pad[0x2D]; u8 weaponSet; u8 pad1[0x44 - 0x2E]; } ShipClass;
typedef struct Template { u8 pad[4]; u16 speed; u8 pad1[52 - 6]; } Template;
typedef struct Dir { u8 pad[0xC]; s32 valid; } Dir;
typedef struct WeaponEntry { u8 id; u8 pad[15]; } WeaponEntry;

extern ShipClass *g_ShipTypes;
extern Template *D_8011C308;
extern WeaponEntry *D_80116B5C[];
extern u8 D_8005BDC4[];
extern u8 D_8005BF84[];

extern s32 Obj_GetSpeed(Ship *ship);
extern void Math_MatrixFromDirection(u8 *mat, Dir *dir);
extern void MulMatrix0(u8 *a, u8 *b, u8 *out);
extern s32 Proj_FireFromShip(Ship *ship, u8 *m, Dir *dir, s32 id, s32 speed, s32 a5, s32 a6, s32 index);
extern void Projectile_ApplyTemplate(Ship *ship, s32 proj, Dir *dir, s32 index, s32 a4, WeaponEntry *set);

s32 Projectile_SpawnFromTemplate(Ship *ship, s32 a1, s32 index, s32 a3, Dir *dir) {
    s32 result = 0;
    s32 weaponSet;
    u8 *m;
    Template *tpl;
    Dir *d;
    WeaponEntry *entries;
    u8 mat[32];

    if (ship->owner != 0) {
        weaponSet = g_ShipTypes[ship->owner->classIndex].weaponSet;
    } else {
        weaponSet = 0;
    }
    tpl = &D_8011C308[index];
    entries = D_80116B5C[weaponSet];
    if (ship->owner == 0) {
        return result;
    }
    result = Obj_GetSpeed(ship);
    if (result < 0) {
        result = 0;
        d = 0;
    }
    if (ship->flags & 0x60000) {
        result += tpl->speed * 2;
    } else {
        result += tpl->speed;
    }
    if (ship->flags & 0x20000) {
        m = D_8005BDC4;
    } else {
        m = ship->matrix;
        if (ship->flags & 0x40000) {
            m = D_8005BF84;
        }
    }
    if (dir->valid != 0) {
        Math_MatrixFromDirection(mat, dir);
        MulMatrix0(m, mat, mat);
        d = (Dir *)mat;
    } else {
        d = (Dir *)m;
    }
    result = Proj_FireFromShip(ship, m, d, entries[index].id, result, a1, 0, index);
    if (result != 0) {
        Projectile_ApplyTemplate(ship, result, d, index, a3, entries);
    }
    return result;
}
