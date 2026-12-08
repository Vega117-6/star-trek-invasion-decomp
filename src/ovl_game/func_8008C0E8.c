#include "common.h"
/** Tractor_UpdateShipLink @ 0x8008C0E8 (GAME.OVL) [confirmed]
 * State +0xd4: 0 extension (+0xd0 to +0xd2=7 frames, event 0x1a), 1 grab (drags captured ship; destroys list-2
 * objects and projectiles within 4000 of the head with Tractor_PlayContactEffect, -1 at +0xe0=5), 2 release;
 * restores callback and event 0x1b.
 */

typedef struct Owner {
    u8 pad00[0x50];
    s32 id;
    u8 pad54[0xBA - 0x54];
    s16 hitPoints;
    u8 padBC[2];
    s16 kind;
} Owner;

typedef struct Obj {
    Owner *owner;
    u8 pad04[8];
    s8 active;
    s8 power;
    u8 pad0E[6];
    s32 x;
    s32 y;
    s32 z;
    s32 prevX;
    s32 prevY;
    s32 prevZ;
    u8 pad2C[0x3C - 0x2C];
    s32 health;
    s32 field40;
    u8 pad44[4];
    s32 field48;
    void (*update)(struct Obj *);
    u8 pad50[0xFC - 0x50];
    s32 flags;
    u8 pad100[0x138 - 0x100];
    struct Obj *next;
    u8 pad13C[0x160 - 0x13C];
    s16 type;
} Obj;

typedef struct TractorLink {
    Obj *a;
    Obj *b;
    s32 field08;
    s32 field0C;
    u8 pad10[0x34 - 0x10];
    s32 x;
    s32 y;
    s32 z;
    u8 pad40[0x74 - 0x40];
    u16 field74;
    u16 field76;
    u8 pad78[4];
    u16 timer;
    s16 timerMax;
    s16 mode;
    u8 pad82[6];
    s16 pulling;
    s16 strength;
    u16 killCount;
    u16 holdTimer;
    s32 event90;
    s32 event94;
} TractorLink;

typedef struct Tractor {
    u8 pad00[0x4C];
    void (*update)(struct Tractor *);
    u8 pad50[4];
    TractorLink link;
} Tractor;

typedef struct HullQuery {
    u16 field76;
    u16 field74;
    s32 power;
    s32 table;
    void *ship;
} HullQuery;

typedef struct Proj {
    u8 pad00[0x2C];
    s32 pos[3];
    u8 pad38[0x68 - 0x38];
    struct Proj *next;
} Proj;

extern s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
extern void Math_NormalizeVector(s32 *in, s32 *out);
extern Obj *Obj_FindInRadius(Obj *list, s32 *pos, s32 radius);
extern Obj *Obj_GetListHead(s32 kind);
extern void Proj_Kill(Proj *proj);
extern Proj *Projectile_FindInRadius(Proj *list, s32 *pos, s32 radius);
extern void Script_RaiseEventWithPair(s32 a, s32 b, s32 event);
extern void Ship_TransformHullPoint(s32 *out);
extern void Tractor_PlayContactEffect(Tractor *self, void *pos, void *target);

extern s16 D_80058E14;
extern s16 D_80058E16;
extern s32 D_8005C9B8[];
extern Proj *D_8011A1E4;
extern HullQuery D_8011D748;
extern s16 g_TurretMode;

void Tractor_UpdateShipLink(Tractor *arg0) {
    s32 sp10[4];
    s32 sp20[4];
    Obj *a;
    Obj *b;
    TractorLink *link;
    Obj *o;
    Obj *nextObj;
    Proj *p;
    Proj *nextProj;
    s32 power;
    s32 strength;
    s32 flags;

    a = arg0->link.a;
    link = &arg0->link;
    if (a->active != 0) {
        b = arg0->link.b;
        if (b->active == 0 || b->health <= 0 || a->owner->hitPoints == 0) {
            link->mode = 2;
            link->x = link->b->x;
            link->y = link->b->y;
            link->z = link->b->z;
            if (link->b->active != 0) {
                flags = link->b->flags;
                if (((flags & 0x20000) == 0 || D_80058E14 == 0) && ((flags & 0x40000) == 0 || D_80058E16 == 0)) {
                    link->b->field48 = link->field08;
                    link->b->field40 = link->field0C;
                }
            }
            link->b->flags &= ~0x1000;
            Script_RaiseEventWithPair(link->event94, link->event90, 0x1B);
        }
    }
    if (a->active == 0 || a->health <= 0) {
        if (link->b->active != 0) {
            link->b->field40 = link->field0C;
        }
        arg0->update(arg0);
    } else {
        if (link->a->flags & 0x100) {
            D_8011D748.field74 = link->field74;
            D_8011D748.field76 = link->field76;
            D_8011D748.ship = a;
            power = a->power;
            if (power < 0) {
                power = -power;
            }
            D_8011D748.power = power;
            D_8011D748.table = D_8005C9B8[a->type * 25];
            Ship_TransformHullPoint(sp10);
            sp10[0] += link->a->x;
            sp10[1] += link->a->y;
            sp10[2] += link->a->z;
        } else {
            sp10[0] = link->a->x;
            sp10[1] = link->a->y;
            sp10[2] = link->a->z;
        }
        if (a->owner != 0 && a->owner->hitPoints != 0 && a->owner->kind == 1 && link->pulling == 0) {
            sp20[0] = link->x - sp10[0];
            sp20[1] = link->y - sp10[1];
            sp20[2] = link->z - sp10[2];
            if (Math_ApproxDistance3(sp20[0], sp20[1], sp20[2]) <= 0xEA60) {
                if (link->strength < 0x19) {
                    link->pulling = 1;
                } else {
                    link->strength -= 0x28;
                }
            }
            if (link->pulling == 0) {
                Math_NormalizeVector(sp20, sp20);
                link->b->x -= (sp20[0] * link->strength) >> 12;
                link->b->y -= (sp20[1] * link->strength) >> 12;
                link->b->z -= (sp20[2] * link->strength) >> 12;
                if (link->strength < 0x190) {
                    link->strength += 0x14;
                }
            }
        }
        switch (link->mode) {
        case 0:
            link->x = link->b->x;
            link->y = link->b->y;
            link->z = link->b->z;
            link->timer++;
            if ((s16)link->timer >= link->timerMax) {
                Script_RaiseEventWithPair(link->b->owner->id, link->a->owner->id, 0x1A);
                link->mode = 1;
            }
            break;
        case 1:
            link->x = link->b->x;
            link->y = link->b->y;
            link->z = link->b->z;
            sp20[0] = link->a->x - link->a->prevX;
            sp20[1] = link->a->y - link->a->prevY;
            sp20[2] = link->a->z - link->a->prevZ;
            link->b->x += sp20[0];
            link->b->y += sp20[1];
            link->b->z += sp20[2];
            if (link->b->flags & 0x10) {
                link->holdTimer++;
                if ((s16)link->holdTimer >= 0x3C) {
                    link->mode = 2;
                }
            }
            break;
        case 2:
            link->timer--;
            if ((s16)link->timer <= 0) {
                arg0->update(arg0);
                return;
            }
            break;
        }
        if (g_TurretMode == 0 && link->mode == 1) {
            o = Obj_GetListHead(2);
            while ((o = Obj_FindInRadius(o, sp10, 0xFA0)) != 0) {
                nextObj = o->next;
                o->update(o);
                Tractor_PlayContactEffect(arg0, &o->x, &link->x);
                link->killCount--;
                if ((s16)link->killCount <= 0) {
                    link->a->owner->hitPoints = 0;
                }
                o = nextObj;
            }
            p = D_8011A1E4;
            while ((p = Projectile_FindInRadius(p, sp10, 0xFA0)) != 0) {
                nextProj = p->next;
                Proj_Kill(p);
                Tractor_PlayContactEffect(arg0, p->pos, &link->x);
                link->killCount--;
                if ((s16)link->killCount <= 0) {
                    link->a->owner->hitPoints = 0;
                }
                p = nextProj;
            }
        }
    }
}
