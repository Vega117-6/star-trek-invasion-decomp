/** Weapon_DeployTorpedo @ 0x800B22A4 (GAME.OVL) [confirmed]
 * Callback +9 of slot 'TORPEDO' and string 'TORPEDO DEPLOYED': creates the torpedo entity (model 0x8011a196,
 * update 0x800b24f8, detonation 0x800b2670) in front of the ship.
 */
#include "common.h"

typedef struct { s32 v[4]; } Vec4;
typedef struct { u8 pad[8]; s32 type; } Weapon;
typedef struct { u8 pad0[4]; u16 a; u8 pad1[0x14 - 6]; u16 b; u8 pad2[0x34 - 0x16]; } WType;
typedef struct Obj {
    s32 *model;
    u8 pad4[0x14 - 4];
    s32 x, y, z;
    u8 pad20[0x48 - 0x20];
    void *onUpdate;
    u8 pad4C[0x50 - 0x4C];
    void *onDetonate;
    u8 pad54[0x54 - 0x54];
    s32 speed;
    s32 speedDiv;
    s32 life;
    s16 a60;
    u16 a62;
    s16 a64;
    u8 pad66[2];
    struct Obj *source;
    u8 pad6C[0xD - 0xC];
} ObjDummy;
typedef struct Ship {
    s32 *model;
    u8 pad4[0xC];
    u8 padX[0x14 - 0x10];
    s32 x, y, z;
    u8 pad20[0xFC - 0x20];
    s32 flags;
} Ship;
typedef struct Torp {
    u8 pad0[0xD];
    s8 b0D;
    u8 pad0E[0x14 - 0xE];
    s32 x, y, z;
    u8 pad20[0x48 - 0x20];
    void *onUpdate;
    u8 pad4C[4];
    void *onDetonate;
    s32 speed;
    s32 speedDiv;
    s32 life;
    s16 stepA;
    u16 stepB;
    s16 zero64;
    u8 pad66[2];
    Ship *source;
    u8 pad6C[0xD0 - 0x6C];
    Ship *owner;
    s32 d4;
    s32 d8;
    u8 padDC[0xF8 - 0xDC];
    s32 f8;
    u8 padFC[0x108 - 0xFC];
    s32 f108;
    u8 mtx[0x168 - 0x10C];
    s8 type;
} Torp;
typedef struct ShipX {
    s32 *model;
    u8 pad4[0x10];
    s32 x, y, z;
    u8 pad20[0xD0 - 0x20];
    s32 pad;
} ShipX;

extern Vec4 D_8006C974[];
extern s16 D_80058DCC;
extern u8 D_8005BDC4[];
extern s32 D_8004F87C[];
extern s16 D_8011A196;
extern u8 *D_8011C308;
extern void Weapon_UpdateDeployedTorpedo();
extern void Weapon_DetonateTorpedo();

void WeaponCharge_Stop(Ship *);
void Snd_PlayAtPosition(void *, s32);
void Hud_ShowMessage(s32, s32, s32, s32, s32, s32, s32);
Torp *Obj_Create(s16, s32, s32, s32, s32);
void ApplyMatrixLV(void *, Vec4 *, void *);
void Math_CopyMatrixRot(void *, void *);
s32 Obj_GetSpeed(Ship *);

void Weapon_DeployTorpedo(Ship *ship, Weapon *weapon) {
    Vec4 off;
    WType *wt;
    u8 *mtx;
    Torp *t;
    s32 spd;
    s32 idx;
    off = D_8006C974[0];
    WeaponCharge_Stop(ship);
    Snd_PlayAtPosition(&ship->x, 0);
    wt = (WType *)(D_8011C308 + weapon->type * 0x34);
    if (ship->flags & 0x60000) {
        mtx = D_8005BDC4 + D_80058DCC * 0x1C0;
        Hud_ShowMessage(D_8004F87C[0], 0, 1, 0x1E, 0x96, 1, 0);
    } else {
        mtx = (u8 *)ship + 0x10C;
    }
    t = Obj_Create(D_8011A196, 0, 0, 0, 2);
    t->onUpdate = Weapon_UpdateDeployedTorpedo;
    t->onDetonate = Weapon_DetonateTorpedo;
    t->b0D = -2;
    t->f8 = 0xBB8;
    t->owner = ship;
    t->d4 = *(s16 *)((u8 *)ship + 0x164);
    ApplyMatrixLV(mtx, &off, &t->x);
    t->x += ship->x;
    t->y += ship->y;
    t->z += ship->z;
    t->type = weapon->type;
    t->f108 = *(s32 *)((u8 *)ship->model + 0x50);
    t->d8 = 0;
    Math_CopyMatrixRot(mtx, (u8 *)t + 0x10C);
    t->life = wt->b * 30;
    t->zero64 = 0;
    t->stepA = wt->a / 30;
    t->stepB = wt->a;
    spd = Obj_GetSpeed(ship);
    t->speed = spd + 0x96;
    t->source = ship;
    t->speedDiv = (spd + 0x96) / 30;
}
