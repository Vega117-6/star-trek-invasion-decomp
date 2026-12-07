/** Weapon_FireChargedType10Phaser @ 0x800FA628 (GAME.OVL) [confirmed]
 * Read: player only: creates a vortex object (Obj_Create) with +0x50=Vortex_TriggerCollapse, weapon id +0x168,
 * random RotMatrixYXZ rotation, Z-axis speed viewport*20000>>8 in +0x2C.., Vortex_AttachParticles(9999), life
 * +0xB8=0x3C, sounds 0x33/0x35.
 */
#include "common.h"

typedef struct Dir {
    u8 pad0[4];
    s16 x;
    u8 pad6[4];
    s16 y;
    u8 padC[4];
    s16 z;
} Dir;
typedef struct Ship {
    s32 *model;
    u8 pad4[0x10];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xFC - 0x20];
    s32 flags;
    u8 pad100[0x108 - 0x100];
    s32 f108;
    Dir dir;
    u8 pad11E[0x164 - 0x11E];
    s16 s164;
} Ship;
typedef struct Sel { s32 pad0; s32 pad4; s32 type; } Sel;
typedef struct Cam { s32 pad0; Ship *ship; } Cam;
typedef struct Vortex {
    u8 pad0[4];
    s16 rx, ry, rz;
    u8 pad0A[0x2C - 0xA];
    s32 vx, vy, vz;
    u8 pad38[0x40 - 0x38];
    void *onUpdate;
    u8 pad44[0x50 - 0x44];
    void *onCollapse;
    u8 pad54[0x78 - 0x54];
    Ship *source;
    u8 pad7C[0xB8 - 0x7C];
    s32 lifeB8;
    u8 padBC[0xD0 - 0xBC];
    Ship *owner;
    s32 d4;
    s32 d8;
    s32 dC;
    u8 padE0[0xFC - 0xE0];
    s32 flags;
    u8 pad100[0x108 - 0x100];
    s32 f108;
    Dir mtx;
    u8 pad11E[0x166 - 0x11E];
    s8 b166;
    u8 pad167;
    s8 type;
} Vortex;

extern s16 D_80058DCC;
extern u8 D_8005BDC4[];
extern Cam *D_80058C98;
extern s32 D_8005695C;
extern void Vortex_UpdateAndDraw();
extern void Vortex_TriggerCollapse();

void WeaponCharge_Stop(Ship *);
Vortex *Obj_Create(s32, s32, s32, s32, s32);
void RotMatrixYXZ(s16 *, void *);
s16 Math_RandRange(s32, s32);
void Vortex_AttachParticles(Vortex *, s32, s32);
void Snd_Play(s32, s32);

void Weapon_FireChargedType10Phaser(Ship *ship, Sel *sel) {
    s16 ang[3];
    Dir *src;
    Vortex *v;
    s32 seed;
    s32 fl;

    if (ship->flags & 0x60000) {
        src = (Dir *)(D_8005BDC4 + D_80058DCC * 0x1C0);
    } else {
        src = &ship->dir;
    }
    if (ship->flags & 0x60000) {
        WeaponCharge_Stop(ship);
        ship = D_80058C98->ship;
        v = Obj_Create(0, ship->x, ship->y, ship->z, 2);
        if (v) {
            v->onUpdate = Vortex_UpdateAndDraw;
            v->onCollapse = Vortex_TriggerCollapse;
            v->type = sel->type;
            if (ship->model) {
                v->f108 = *(s32 *)((u8 *)ship->model + 0x50);
            }
            v->owner = ship;
            v->d4 = ship->s164;
            v->d8 = 0;
            v->dC = 0;
            D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
            ang[0] = D_8005695C & 0xFFF;
            D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
            ang[1] = D_8005695C & 0xFFF;
            D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
            ang[2] = D_8005695C & 0xFFF;
            RotMatrixYXZ(ang, &v->mtx);
            v->rx = Math_RandRange(-10, 10);
            v->ry = Math_RandRange(-10, 10);
            v->rz = Math_RandRange(-10, 10);
            fl = v->flags;
            fl |= 1;
            v->flags = fl;
            Vortex_AttachParticles(v, 0x270F, 1);
            v->vx = (src->x * 0x4E20) >> 8;
            v->vy = (src->y * 0x4E20) >> 8;
            v->vz = (src->z * 0x4E20) >> 8;
            v->b166 = 0;
            v->lifeB8 = 0x3C;
            v->f108 = *(s32 *)((u8 *)ship->model + 0x50);
            v->source = ship;
        }
        Snd_Play(0x33, 0xF);
        Snd_Play(0x35, 0xF);
    }
}
