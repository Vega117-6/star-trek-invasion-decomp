/** Collision_ProjectilesVsShip @ 0x800B77C0 (GAME.OVL) [confirmed]
 * Projectile list 8011A1E4 against the ship: box prefilter, shield with Shield_IntersectSegment (ship+0x38
 * shield, +0xF6 shield down), damage Ship_ApplyDamage(ship,proj+0xC,proj pos+0x2C,dir,proj+0x50
 * shields,proj+0x52 hull, proj weapon id +1 negated if flag 8; fixed 30 for class 11), callback proj+0x54,
 * Weapon_StunHit (flag 0x10), Proj_Bounce (flag 2), Versus_ScoreKill at hull +0x3C<=0; then goes on via
 * Collision_ProjectilesVsShipPart.
 */
#include "common.h"

typedef struct ShipType {
    u8 pad0[0xA];
    s16 kind;
    u8 pad0C[0x38];
} ShipType;

typedef struct ShipBase {
    u8 pad0[0xC8];
    s16 type;
} ShipBase;

typedef struct Part {
    s32 flags;
    u8 pad4[0xC];
} Part;

typedef struct Ship {
    ShipBase *base;
    u8 pad4[8];
    s8 active;
    u8 padD[7];
    s32 pos[3];
    u8 pad20[0x18];
    s32 f38;
    s32 hp;
    u8 pad40[0xB6];
    s16 fF6;
    s32 radius;
    s32 fFC;
    s32 f100;
    s32 f104;
    u8 pad108[0x3C];
    Part *parts;
    u8 pad148[0x18];
    s16 idx;
    u8 pad162[9];
    u8 partIdx;
} Ship;

typedef struct Proj Proj;
struct Proj {
    u8 alive;
    u8 damage;
    u8 kind;
    u8 pad3[5];
    u16 flags;
    u8 pad0A[2];
    s32 owner_id;
    Ship *owner;
    u8 pad14[0x18];
    s32 pos[3];
    s32 prev[3];
    u8 pad44[0xC];
    s16 f50;
    s16 f52;
    void (*onHit)(Proj *, Ship *, s32 *, s32);
    u8 pad58[0x10];
    Proj *next;
};

typedef struct Rec {
    s32 flags;
    u8 pad4[0xC];
    u16 count;
    u8 pad12[2];
    u8 *items;
    u8 pad18[0x4C];
} Rec;

extern Rec D_8005C9B0[];
extern Ship *D_80115ED4;
extern Ship *D_80115ED8;
extern Ship *D_8011E544;
extern s32 D_8011D758;
extern s16 D_8005BE74;
extern s16 D_8005BE82;
extern s16 D_8005C034;
extern s16 D_8005C042;
extern u16 D_8011E540;
extern s16 D_80058DCA;
extern ShipType *D_8011C2FC;
extern s32 D_8011D838;
extern s32 D_8011D7F0;
extern s32 D_8011D83C;

s32 Shield_IntersectSegment();
void Fx_ProjectileImpact();
void Projectile_MarkPlayerHit();
void Stats_CountPlayerHit();
void Ship_ApplyDamage();
void Versus_ScoreKill();
void Shield_SpawnHit();
void Proj_Bounce();
void Snd_PlayAtPosition();
void Weapon_AcquireNearestTarget();
void Weapon_StunHit();
void Proj_Kill();
void Collision_ProjectilesVsShipPart();

void Collision_ProjectilesVsShip(Ship *s, Proj *list) {
    s32 d20[3];
    s32 d30[4];
    s32 d40[4];
    Rec *rec;
    Proj *p;
    Part *part;
    u8 *item;
    s32 flag16;
    s32 reach;
    s32 limit;
    s32 flag;
    s32 diff;
    s32 t;
    s32 prevHp;
    s32 va, vb;
    s16 ra, rb;
    s16 i;
    u16 cnt16;
    u16 pf;

    if (list == 0) {
        return;
    }
    rec = &D_8005C9B0[s->idx];
    if (s == D_80115ED4) {
        flag = 0;
        if (D_8005BE74 != 0) {
            flag = D_8005BE82 != 2;
        }
        D_8011D758 = flag;
    } else if (s == D_80115ED8) {
        flag = 0;
        if (D_8005C034 != 0) {
            flag = D_8005C042 != 2;
        }
        D_8011D758 = flag;
    } else {
        D_8011D758 = 0;
    }

    flag16 = 0;
    if (s == D_8011E544) {
        flag16 = D_8011E540;
        reach = s->radius * 8;
    } else {
        reach = s->radius + (s->radius >> 1);
    }
    limit = 0x1964;
    if (D_80058DCA == 1) {
        limit = 0x11F8;
    }
    if (reach < limit) {
        reach = limit;
    }

    if (((s16)flag16 != 0 || (s->f38 != 0 && s->fF6 == 0) || (s->fFC & 8)) &&
        ((s->f100 & 0x2000) ||
         (s->base != 0 &&
          ((t = (&D_8011C2FC[s->base->type])->kind) == 0 || t == 0xD))) &&
        !(D_8005C9B0[s->idx].flags & 6)) {
        p = list;
        if (p != 0) {
            do {
                if (s->active == 0) break;
                if (p->alive != 0 && (p->flags & 1) &&
                    (p->owner != s || D_8011D758 != 0) &&
                    (p->owner == 0 || !(p->owner->f100 & s->f100 & 0x2000))) {
                    diff = p->pos[0] - s->pos[0];
                    if (diff < 0) {
                        diff = s->pos[0] - p->pos[0];
                    }
                    if (diff < reach) {
                        diff = p->pos[1] - s->pos[1];
                        if (diff < 0) {
                            diff = s->pos[1] - p->pos[1];
                        }
                        if (diff < reach) {
                            diff = p->pos[2] - s->pos[2];
                            if (diff < 0) {
                                diff = s->pos[2] - p->pos[2];
                            }
                            if (diff < reach &&
                                Shield_IntersectSegment(p, s, d30, d40) != 0) {
                                d20[0] = p->pos[0] - p->prev[0];
                                d20[1] = p->pos[1] - p->prev[1];
                                d20[2] = p->pos[2] - p->prev[2];
                                prevHp = s->f38;
                                if ((s16)flag16 != 0) {
                                    Fx_ProjectileImpact(p, s);
                                } else {
                                    Projectile_MarkPlayerHit(p);
                                    Stats_CountPlayerHit(s, p->owner);
                                    if (!(p->owner->f104 & 0x400000) ||
                                        !(s->f104 & 0x400000)) {
if (p->flags & 8) { Ship_ApplyDamage(s, p->owner_id, p->pos, d20, p->f50, p->f52, -p->damage); } else if (p->kind == 0xB) { Ship_ApplyDamage(s, p->owner_id, p->pos, d20, 0x1E, 0x1E, p->damage); } else { Ship_ApplyDamage(s, p->owner_id, p->pos, d20, p->f50, p->f52, p->damage); }
                                        if (s->hp <= 0) {
                                            Versus_ScoreKill(s, p->owner);
                                        }
                                    }
                                }
                                p->onHit(p, s, p->pos, 0);
                                if (s->active != 0 &&
                                    (prevHp != s->f38 || (s->fFC & 0x800000))) {
                                    Shield_SpawnHit(s, d30, d40);
                                }
                                pf = p->flags;
                                if ((pf & 2) || (s->f100 & 0x10000000)) {
                                    Proj_Bounce(p, d20, s, d40);
                                    if (s->f100 & 0x10000000) {
                                        Snd_PlayAtPosition(p->pos, 0xBF);
                                    }
                                } else if (pf & 8) {
                                    Weapon_AcquireNearestTarget(p);
                                    p->f50 = D_8011D838 < p->f50 ? p->f50 - D_8011D838 : 0;
                                    p->f52 = D_8011D7F0 < p->f52 ? p->f52 - D_8011D7F0 : 0;
                                    if (p->f50 + p->f52 == 0) {
                                        Proj_Kill(p);
                                    }
                                } else if ((pf & 0x10) && s->active != 0) {
                                    Weapon_StunHit(p, s);
                                } else {
                                    Proj_Kill(p);
                                }
                            }
                        }
                    }
                }
                p = p->next;
            } while (p != 0);
        }
        if (s->f38 != 0 && s != D_8011E544) {
            return;
        }
    }

    if (s->active != 0) {
        if ((rec->flags & 1) || (s->f100 & 0x1000)) {
            Collision_ProjectilesVsShipPart(s, list, rec->items, s->parts);
            return;
        }
        if (!(D_8005C9B0[s->idx].flags & 6)) {
            item = rec->items;
            if (item != 0) {
                if ((s->f100 & 0x800) || (s->f104 & 0x80000)) {
                    part = s->parts + s->partIdx;
                    item += s->partIdx * 0x3C;
                    cnt16 = 1;
                    D_8011D83C |= 1;
                } else {
                    part = s->parts;
                    cnt16 = rec->count;
                    D_8011D83C = 0;
                }
                i = 0;
                if ((s16)cnt16 > 0) {
                    flag16 = (s16)cnt16;
                    do {
                        if (part->flags & 2) {
                            Collision_ProjectilesVsShipPart(s, list, item, part);
                        }
                        part++;
                        i++;
                        item += 0x3C;
                    } while (i < flag16);
                }
            }
        }
    }
}
