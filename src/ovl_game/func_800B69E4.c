/** Collision_UpdateAll @ 0x800B69E4 (GAME.OVL) [confirmed]
 * Per frame: Beam_CheckCollisions, for each ship in list 1 (ship+0x100&0x8000 off, +0xFC&0x10010==0x10000)
 * Collision_ProjectilesVsShip(8011A1E4), Collision_ShipVsObjects, ShipVsShip against the players,
 * Shield_TestPoint; then asteroids, list 3 objects (Collision_ObjectVsShips) and list 4 objects destroyed by
 * player projectiles within 3000; finally Proj_FlushDeleted.
 */
#include "common.h"

typedef struct Obj Obj;
typedef struct Proj Proj;

struct Obj {
    u8 pad00[0xC];
    s8 alive;
    s8 kind;
    u8 pad0E[6];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad20[0x18];
    s32 field38;
    u8 pad3C[0x10];
    void (*onHit)(Obj *);
    u8 pad50[0x80];
    Obj *target;
    u8 padD4[0x22];
    s16 fieldF6;
    u8 padF8[4];
    u32 flagsFC;
    u32 flags100;
    u32 flags104;
    u8 pad108[0x28];
    Obj *nextA;
    u8 pad134[4];
    Obj *nextB;
};

struct Proj {
    u8 active;
    u8 pad01[0xF];
    Obj *owner;
    u8 pad14[0x18];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad38[0x30];
    Proj *next;
};

extern void Beam_CheckCollisions(void);
extern Obj *Obj_GetListHead(s32 list);
extern void Collision_ProjectilesVsShip(Obj *ship, Proj *proj);
extern void Collision_ShipVsObjects(Obj *ship);
extern void Collision_ShipVsShip(Obj *a, Obj *b);
extern s32 Shield_TestPoint(void *p, Obj *o, s32 z);
extern void Asteroid_CollideShip(Obj *ship);
extern void Asteroid_CollideProjectiles(Obj *ship);
extern s32 Collision_ObjectVsShips(Obj *o);
extern void Proj_DestroyProxy(Obj *o, Proj *p);
extern void Proj_Kill(Proj *p);
extern void Proj_FlushDeleted(void);

extern s16 D_80058DCA;
extern Obj *D_8005BF2C;
extern Obj *D_8005C0EC;
extern Obj *D_80115ED4;
extern Obj *D_80115ED8;
extern Proj *D_8011A1E4;
extern s8 D_8011D7B4;
extern s8 D_8011D7B5;
extern s16 D_8011DA84;

void Collision_UpdateAll(void) {
    Obj *o;
    Proj *p;
    Proj *next;
    Obj *owner;
    s32 d;

    D_8011D7B4 = 1;
    D_8011D7B5 = 1;
    D_8005BF2C = 0;
    D_8005C0EC = 0;
    Beam_CheckCollisions();
    for (o = Obj_GetListHead(1); o != 0; o = o->nextA) {
        if (!(o->flags100 & 0x8000) && o->alive != 0 && (o->flagsFC & 0x10010) == 0x10000) {
            Collision_ProjectilesVsShip(o, D_8011A1E4);
            if (o->alive != 0) {
                Collision_ShipVsObjects(o);
                if (o->alive != 0) {
                    if (o != D_80115ED4) {
                        Collision_ShipVsShip(D_80115ED4, o);
                    }
                    if (D_80058DCA == 2 && o != D_80115ED8) {
                        Collision_ShipVsShip(D_80115ED8, o);
                    }
                }
            }
            if (o->kind >= 2 && o->field38 != 0 && o->fieldF6 == 0) {
                if (Shield_TestPoint((u8 *)D_80115ED4 + 0x14, o, 0) != 0) {
                    D_8005BF2C = o;
                }
                if (D_80058DCA >= 2 && Shield_TestPoint((u8 *)D_80115ED8 + 0x14, o, 0) != 0) {
                    D_8005C0EC = o;
                }
            }
        }
    }
    if (D_8011DA84 != 0) {
        Asteroid_CollideShip(D_80115ED4);
        Asteroid_CollideProjectiles(D_80115ED4);
        if (D_80058DCA == 2) {
            Asteroid_CollideShip(D_80115ED8);
            Asteroid_CollideProjectiles(D_80115ED8);
        }
    }
    for (o = Obj_GetListHead(3); o != 0; o = o->nextB) {
        if (o->alive != 0 && (o->flags104 & 1)) {
            owner = o->target;
            if (owner != 0 && owner->alive != 0 && (Collision_ObjectVsShips(owner) << 16) != 0) {
                o->onHit(o);
            }
        }
    }
    for (o = Obj_GetListHead(4); o != 0; o = o->nextB) {
        if (o->alive != 0) {
            for (p = D_8011A1E4; p != 0; p = next) {
                next = p->next;
                if (p->active != 0 && p->owner != 0 && (p->owner->flagsFC & 0x60000) && o->target != p->owner) {
                    d = p->posX - o->posX;
                    if (d < 0) d = o->posX - p->posX;
                    if (d < 0xBB8) {
                        d = p->posY - o->posY;
                        if (d < 0) d = o->posY - p->posY;
                        if (d < 0xBB8) {
                            d = p->posZ - o->posZ;
                            if (d < 0) d = o->posZ - p->posZ;
                            if (d < 0xBB8) {
                                Proj_DestroyProxy(o, next);
                                Proj_Kill(p);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    Proj_FlushDeleted();
}
