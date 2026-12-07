/** Fx_SpawnDetonationFlash @ 0x8010F128 (GAME.OVL) [confirmed]
 * Param (target or NULL, pos*, size, weapon type, flag). Callers: Weapon_UpdateProjectileEntity,
 * Weapon_ApplyAreaDamage, Vortex_Detonate. Creates with Obj_Create(0,x,y,z,1) an object with callback +0x40 =
 * Fx_UpdateDetonationFlash, +0xB8 = 0, +0x54 = size, +0x58 = 0; for type 0x11 sound 0x94 (colors 0xFFFF/0xFF, or
 * 0xFFFFFF/0xFFFF if flag), type 2 sound 0x99 (0xFF00FF/0xFF0000, and target+0xD = 0xFE), type 0x13 sound 0x99
 * (0xFFFF00/0xFF0000), type 0x14 sound 0x93 (0xFF00/0xFF0000); plays with Snd_PlayAtPosition. If the target is
 * not NULL clears 0x8011A084 (no shockwave) and calls Fx_SpawnShipExplosion. Returns the object.
 */
#include "common.h"

typedef struct Owner {
    u8 pad0[0xD];
    s8 state;
} Owner;

typedef struct Pos {
    s32 x;
    s32 y;
    s32 z;
} Pos;

typedef struct FlashObj {
    u8 pad0[0x40];
    void *update;
    u8 pad44[0x10];
    s32 param;
    s32 field58;
    s32 colorA;
    s32 colorB;
    u8 pad64[0x54];
    s32 fieldB8;
} FlashObj;

extern void Fx_UpdateDetonationFlash(void);
extern s32 D_8011A084;
extern FlashObj *Obj_Create(s32, s32, s32, s32, s32);
extern void Snd_PlayAtPosition(Pos *, s32);
extern void Fx_SpawnShipExplosion(Owner *);

FlashObj *Fx_SpawnDetonationFlash(Owner *owner, Pos *pos, s32 param, s32 kind, s32 variant) {
    FlashObj *obj;

    obj = Obj_Create(0, pos->x, pos->y, pos->z, 1);
    obj->update = Fx_UpdateDetonationFlash;
    obj->fieldB8 = 0;
    obj->param = param;
    obj->field58 = 0;
    switch (kind) {
    case 17:
        if (variant != 0) {
            obj->colorA = 0xFFFFFF;
            obj->colorB = 0xFFFF;
            Snd_PlayAtPosition(pos, 0x94);
        } else {
            obj->colorA = 0xFFFF;
            obj->colorB = 0xFF;
            Snd_PlayAtPosition(pos, 0x94);
        }
        break;
    case 20:
        if (variant != 0) {
            obj->colorA = 0xFF00;
            obj->colorB = 0xFF0000;
            Snd_PlayAtPosition(pos, 0x93);
        } else {
            obj->colorA = 0xFF00;
            obj->colorB = 0xFF0000;
            Snd_PlayAtPosition(pos, 0x93);
        }
        break;
    case 19:
        obj->colorA = 0xFFFF00;
        obj->colorB = 0xFF0000;
        Snd_PlayAtPosition(pos, 0x99);
        break;
    case 2:
        obj->colorA = 0xFF00FF;
        obj->colorB = 0xFF0000;
        owner->state = -2;
        Snd_PlayAtPosition(pos, 0x99);
        break;
    }
    if (owner != 0) {
        D_8011A084 = 0;
        Fx_SpawnShipExplosion(owner);
    }
    return obj;
}
