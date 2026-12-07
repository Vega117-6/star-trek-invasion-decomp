/** Collision_ShipVsObjects @ 0x800BA3F8 (GAME.OVL) [confirmed]
 * For each object in list 2 (Obj_GetListHead(2), next +0x138) with flag +0xfc&0x200 and owner +0xd0 different
 * from the ship, box filter on ship radius*1.5, then segment prev(+0x20)->pos against the ship with
 * Collision_SegmentVsShip; on impact calls callback obj+0x50 (then stub 80030514) with +0xd8=ship, +0xdc=short
 * +0x164, or if the ship has +0x100&0x20000000 attaches with Obj_AttachTo and mission event 0x2b; exact object
 * type not verified.
 */
#include "common.h"

typedef struct Owner { u8 pad[0x50]; void *f50; } Owner;
typedef struct Obj Obj;

struct Obj {
    Owner *owner;
    u8 pad04[8];
    s8 active;
    u8 pad0d[7];
    s32 x, y, z;
    s32 px, py, pz;
    u8 pad2C[0x1C];
    void (*onMove)(void);
    u8 pad4C[4];
    void (*onHit)(Obj *);
    u8 pad54[0x7C];
    Obj *hitBy;
    u8 padD4[4];
    Obj *hitBy2;
    s32 hitArg;
    u8 padE0[0x18];
    s32 radius;
    u32 flags;
    u32 flags2;
    u8 pad104[0x34];
    Obj *next;
    u8 pad13C[0x28];
    s16 field164;
};

void Callback_Nop(void);
s32 Collision_SegmentVsShip(void *, s32 *, void *, s32, s32);
void Math_NormalizeVector(s32 *, s32 *);
void Mission_PostShipEvent(void *, s32, s32, s32, s32);
void Obj_AttachTo(Obj *, Obj *, s32);
Obj *Obj_GetListHead(s32);

void Collision_ShipVsObjects(Obj *ship) {
    s32 v[3];
    Obj *o;
    s32 reach;
    s32 t;
    s32 r;
    s32 dx, dy, dz;
    s32 ex;

    if (ship->active != 0) {
        t = ship->radius;
        reach = t + (t >> 1);
        o = Obj_GetListHead(2);
        if (o != 0) {
            do {
                if (ship != o && o->active != 0 && (o->flags & 0x200) && o->hitBy != ship) {
                    t = o->radius;
                    if (reach < t) {
                        r = t;
                    } else {
                        r = reach;
                    }
                                        ex = o->x - ship->x;
                    dx = ex;
                    if (ex < 0) {
                        dx = ship->x - o->x;
                    }
                    if (dx < r) {
                                                dy = o->y - ship->y;
                        if (dy < 0) {
                            dy = ship->y - o->y;
                        }
                        if (dy < r) {
                                                        dz = o->z - ship->z;
                            if (dz < 0) {
                                dz = ship->z - o->z;
                            }
                            if (dz < r) {
                                dx = o->x - o->px;
                                dy = o->y - o->py;
                                dz = o->z - o->pz;
                                if ((dx < 0 ? -dx : dx) < 400 && (dy < 0 ? -dy : dy) < 400 && (dz < 0 ? -dz : dz) < 400) {
                                    v[0] = ex;
                                    v[1] = o->y - ship->y;
                                    v[2] = o->z - ship->z;
                                    Math_NormalizeVector(v, v);
                                    v[0] = o->x + ((v[0] << 11) >> 12);
                                    v[1] = o->y + ((v[1] << 11) >> 12);
                                    v[2] = o->z + ((v[2] << 11) >> 12);
                                } else {
                                    v[0] = o->px;
                                    v[1] = o->py;
                                    v[2] = o->pz;
                                }
                                if (Collision_SegmentVsShip(&o->x, v, ship, o->radius, 1) != 0) {
                                    if (ship->flags2 & 0x20000000) {
                                        o->onMove = Callback_Nop;
                                        o->flags &= ~0x200;
                                        o->x = o->px;
                                        o->y = o->py;
                                        o->z = o->pz;
                                        Obj_AttachTo(o, ship, 1);
                                        if (ship->owner != 0 && ship->owner->f50 != 0) {
                                            Mission_PostShipEvent(ship->owner->f50, 0x2B, 0, 0, 0);
                                        }
                                    } else {
                                        o->hitBy2 = ship;
                                        o->hitArg = ship->field164;
                                        o->onHit(o);
                                        o->onHit = (void (*)(Obj *))Callback_Nop;
                                    }
                                }
                            }
                        }
                    }
                }
                o = o->next;
            } while (o != 0);
        }
    }
}
