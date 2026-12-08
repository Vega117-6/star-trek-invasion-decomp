#include "common.h"
/** Collision_ProjectilesVsShipPart @ 0x800B7F38 (GAME.OVL) [confirmed]
 * As ProjectilesVsShip but against a part (sphere from Ship_GetPartSphere and Collision_SegmentNearSphere, then
 * Collision_SegmentVsPartMesh); min radius 0x708, damage Ship_ApplyDamage with the same fields
 * proj+0x50/+0x52/+1, Ship_DamageComponent on the part (ship flags &0x800 and +0x104&0x80000 off) and callback
 * proj+0x54 with normal 8011D880.
 */

typedef struct PartInfo {
    s16 solid;
    s16 radius;
} PartInfo;

typedef struct ShipSlot {
    s32 flags;
    u8 pad4[0x10];
    u8 *obj;
    u8 pad18[4];
    PartInfo *partInfo;
    u8 pad20[0x44];
} ShipSlot;

typedef struct Ship {
    u8 pad0[0xC];
    s8 isActive;
    s8 shift;
    u8 padE[6];
    s32 pos[3];
    u8 pad20[0x1C];
    s32 health;
    u8 pad40[0xC0];
    u32 flags;
    u32 flags2;
    u8 pad108[0x58];
    s16 slot;
} Ship;

typedef struct Projectile Projectile;
struct Projectile {
    u8 active;
    u8 damage;
    u8 kind;
    u8 pad3;
    s16 radius;
    u8 pad6[2];
    u16 flags;
    u8 padA[2];
    s32 info;
    Ship *owner;
    u8 pad14[0x18];
    s32 pos[3];
    s32 prev[3];
    u8 pad44[0xC];
    s16 hitA;
    s16 hitB;
    void (*onHit)(Projectile *, Ship *, s32 *, void *);
    u8 pad58[0x10];
    Projectile *next;
};

s16 Collision_SegmentNearSphere(s32 *, s32 *, s32 *, s32, s32);
s16 Collision_SegmentVsPartMesh(s32 *, s32 *, Ship *, void *, s32, s32, s32, s32);
void Proj_Bounce(Projectile *, s32 *, Ship *, void *);
void Proj_Kill(Projectile *);
void Projectile_MarkPlayerHit(Projectile *);
void Ship_ApplyDamage(Ship *, s32, s32 *, s32 *, s32, s32, s32);
void Ship_DamageComponent(Ship *, s32, void *, s32);
void Ship_GetPartSphere(Ship *, void *, s32, s32 *, s32 *, s32);
void Snd_PlayAtPosition(s32 *, s32);
void Stats_CountPlayerHit(Ship *, Ship *);
void Versus_ScoreKill(Ship *, Ship *);
void Weapon_AcquireNearestTarget(Projectile *);
void Weapon_StunHit(Projectile *, Ship *);

extern ShipSlot D_8005C9B0[];
extern s32 D_8011D758;
extern s32 D_8011D7B8;
extern s32 D_8011D7BC;
extern s32 D_8011D7C0;
extern s32 D_8011D7F0;
extern s32 D_8011D838;
extern u8 D_8011D880[];

void Collision_ProjectilesVsShipPart(Ship *ship, Projectile *proj, void *part, s32 partId) {
    s32 pos[3];
    s32 vec[3];
    s32 radius;
    ShipSlot *slot;
    PartInfo *info;
    s16 isSphere;
    s32 r;
    s32 dx;
    s32 dy;
    s32 dz;
    s16 hit;
    void *extra;

    slot = &D_8005C9B0[ship->slot];
    if (*(u32 *)((u8 *)part + 0x34) & 8) {
        return;
    }
    if (slot->flags & 1) {
        info = slot->partInfo;
    } else {
        info = *(PartInfo **)(slot->obj + 0x30);
    }
    if (info->solid == 0 || (slot->flags & 1) || (ship->flags & 0x1000) || ship->shift < 0) {
        pos[0] = ship->pos[0];
        pos[1] = ship->pos[1];
        pos[2] = ship->pos[2];
        isSphere = 0;
        if (ship->shift >= 0) {
            radius = info->radius << ship->shift;
        } else {
            radius = info->radius >> -ship->shift;
        }
    } else {
        isSphere = 1;
        Ship_GetPartSphere(ship, part, partId, &radius, pos, 1);
    }
    radius += 0xC8;
    if (radius < 0x708) {
        radius = 0x708;
    }
    if (proj == 0) {
        return;
    }
    for (; proj != 0; proj = proj->next) {
        if (ship->isActive == 0) {
            return;
        }
        if (proj->active != 0 && (proj->flags & 1) && (proj->owner != ship || D_8011D758 != 0) &&
            (proj->owner == 0 || !(proj->owner->flags & ship->flags & 0x2000))) {
            if (ship->shift >= 0) {
                r = proj->radius << ship->shift;
            } else {
                r = proj->radius >> -ship->shift;
            }
            if (radius < r) {
                radius = r;
            }
            hit = 0;
            if (isSphere == 0) {
                dx = proj->pos[0] - pos[0];
                if (dx < 0) {
                    dx = pos[0] - proj->pos[0];
                }
                if (dx < radius) {
                    dy = proj->pos[1] - pos[1];
                    if (dy < 0) {
                        dy = pos[1] - proj->pos[1];
                    }
                    if (dy < radius) {
                        dz = proj->pos[2] - pos[2];
                        if (dz < 0) {
                            dz = pos[2] - proj->pos[2];
                        }
                        if (dz < radius) {
                            hit = 1;
                        }
                    }
                }
            } else {
                if (Collision_SegmentNearSphere(proj->pos, proj->prev, pos, radius, 1)) {
                    hit = Collision_SegmentVsPartMesh(proj->pos, proj->prev, ship, part, partId, 1, 0, 0);
                } else {
                    continue;
                }
            }
            if (hit) {
                s32 d0;
                s32 d1;
                s32 d2;
                vec[0] = proj->pos[0] - proj->prev[0];
                vec[1] = proj->pos[1] - proj->prev[1];
                vec[2] = proj->pos[2] - proj->prev[2];
                if (info->solid != 0 && !(ship->flags & 0x1000)) {
                    *(volatile s32 *)&proj->pos[0] = D_8011D7B8;
                    *(volatile s32 *)&proj->pos[1] = D_8011D7BC;
                    *(volatile s32 *)&proj->pos[2] = D_8011D7C0;
                }
                Projectile_MarkPlayerHit(proj);
                Stats_CountPlayerHit(ship, proj->owner);
                if (proj->flags & 8) {
                    Ship_ApplyDamage(ship, proj->info, proj->pos, vec, proj->hitA, proj->hitB, -proj->damage);
                } else if (proj->kind == 0xB) {
                    Ship_ApplyDamage(ship, proj->info, proj->pos, vec, 0x1E, 0x1E, proj->damage);
                } else {
                    Ship_ApplyDamage(ship, proj->info, proj->pos, vec, proj->hitA, proj->hitB, proj->damage);
                }
                if (ship->health <= 0) {
                    Versus_ScoreKill(ship, proj->owner);
                }
                if (ship->isActive != 0) {
                    if (partId != 0 && !(ship->flags & 0x800) && !(ship->flags2 & 0x80000)) {
                        Ship_DamageComponent(ship, partId, part, proj->hitB);
                    }
                    if (info->solid == 0 || (ship->flags & 0x1000)) {
                        proj->onHit(proj, ship, proj->pos, 0);
                    } else {
                        proj->onHit(proj, ship, proj->pos, D_8011D880);
                    }
                }
                if ((proj->flags & 2) || (ship->flags & 0x10000000)) {
                    if (info->solid == 0 || (ship->flags & 0x1000)) {
                        Proj_Bounce(proj, vec, ship, 0);
                    } else {
                        Proj_Bounce(proj, vec, ship, D_8011D880);
                    }
                    if (ship->flags & 0x10000000) {
                        Snd_PlayAtPosition(proj->pos, 0xBF);
                    }
                } else if (proj->flags & 8) {
                    Weapon_AcquireNearestTarget(proj);
                    proj->hitA = D_8011D838 < proj->hitA ? proj->hitA - D_8011D838 : 0;
                    proj->hitB = D_8011D7F0 < proj->hitB ? proj->hitB - D_8011D7F0 : 0;
                    if (proj->hitA + proj->hitB == 0) {
                        Proj_Kill(proj);
                    }
                } else if (proj->flags & 0x10) {
                    Weapon_StunHit(proj, ship);
                } else {
                    Proj_Kill(proj);
                }
            }
        }
    }
}
