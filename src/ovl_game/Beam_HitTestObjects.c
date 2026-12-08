#include "common.h"
/** Beam_HitTestObjects @ 0x800E760C (GAME.OVL) [confirmed]
 * Segment +0x60..0x6C/+0x70..0x7C tested against list 1 ships (Coll_SegmentVsObjectShield,
 * Collision_RaycastShip) and asteroids 8011DA34 (Coll_SegmentVsObject, radius 5000, Asteroid_OnHit); picks the
 * nearest hit (+0x98 distance, +0x90 hit), sparks Fx_SpawnSparkBurst 0xFF8080 or Shield_SpawnHit, then
 * Ship_ApplyDamage(+0x10 shields,+0x12 hull,+0xC weapon, negated if flag 0x1000), Ship_DamageComponent and
 * Versus_ScoreKill.
 */

typedef struct {
    s32 x, y, z, pad;
} Vec4;

typedef struct {
    s32 flags;
    u8 pad[0x60];
} ShipClass;

typedef struct Weapon {
    u8 pad0[0x50];
    s32 id;
} Weapon;

typedef struct Ship {
    Weapon *weapon;          /* 0x00 */
    u8 pad04[0x08];
    s8 active;               /* 0x0C */
    u8 pad0D[0x2B];
    s32 shield;              /* 0x38 */
    s32 hp;                  /* 0x3C */
    u8 pad40[0xB6];
    s16 shieldDown;          /* 0xF6 */
    u8 padF8[0x04];
    u32 flagsFC;             /* 0xFC */
    u32 flags100;            /* 0x100 */
    u32 flags104;            /* 0x104 */
    u8 pad108[0x28];
    struct Ship *next;       /* 0x130 */
    u8 pad134[0x2C];
    s16 classId;             /* 0x160 */
} Ship;

typedef struct Rock {
    s32 x, y, z;             /* 0x00 */
    s32 pad0C;
    s32 radius;              /* 0x10 */
    u8 orient[0x32];         /* 0x14 */
    s16 unk46;               /* 0x46 */
    u8 pad48[0x10];
    s16 active;              /* 0x58 */
    s16 unk5A;               /* 0x5A */
    u8 pad5C[4];
    struct Rock *next;       /* 0x60 */
} Rock;

typedef struct Beam {
    u8 pad00[0x08];
    s32 flags;               /* 0x08 */
    s32 damage;              /* 0x0C */
    s16 unk10;               /* 0x10 */
    s16 unk12;               /* 0x12 */
    Ship *owner;             /* 0x14 */
    u8 pad18[0x28];
    s32 dir[3];              /* 0x40 */
    u8 pad4C[0x14];
    Vec4 start;              /* 0x60 */
    Vec4 end;                /* 0x70 */
    u8 pad80[0x10];
    s32 hit;                 /* 0x90 */
    s32 range;               /* 0x94 */
    s32 hitDist;             /* 0x98 */
    u8 pad9C[4];
    s32 unkA0;               /* 0xA0 */
    s32 unkA4;               /* 0xA4 */
    u8 padA8[0x38];
    Ship *lastTarget;        /* 0xE0 */
    s32 lastTimer;           /* 0xE4 */
} Beam;

extern ShipClass D_8005C9B0[];
extern Ship *g_PlayerShips;
extern s32 D_80116DA4;
extern s32 D_80116DA8;
extern s32 D_8011D810;
extern s32 D_8011D824;
extern Rock *D_8011DA34;
extern s16 D_8011DA84;
extern s16 D_8011DAF6;
extern s16 g_TurretMode;
extern s32 D_8011E540;
extern Ship *D_8011E544;

void Beam_MarkPlayerHit(Beam *);
s32 Coll_SegmentVsObjectEllipsoid(Vec4 *, Vec4 *, Rock *, void *, s32, s32, Vec4 *, s32);
s32 Coll_SegmentVsObjectShield(Vec4 *, Vec4 *, Ship *, Vec4 *);
s32 Collision_RaycastShip(Vec4 *, Vec4 *, Ship *, Vec4 *);
void Fx_SpawnSparkBurst(Vec4 *, s32, s32, s32, s32);
void Math_NormalizeVector(s32 *, s32 *);
s32 Math_VectorLength(s32 *);
void Shield_SpawnHit(Ship *, Vec4 *, s32);
void Ship_ApplyDamage(Ship *, s32, Vec4 *, s32 *, s32, s32, s32);
void Ship_DamageComponent(Ship *, s32, s32, s32);
void Stats_CountPlayerHit(Ship *, Ship *);
void Versus_ScoreKill(Ship *, Ship *);
void Asteroid_OnHit(void *, Vec4 *);

void Beam_HitTestObjects(Beam *beam, Ship *ship)
{
    Vec4 hit;
    Vec4 bestHit;
    s32 diff[4];
    s32 dir[4];
    Vec4 start;
    Vec4 end;
    s32 neg[4];
    s32 kind;
    Ship *best;
    s32 bestDist;
    s32 component;
    s32 subComponent;
    s32 result;
    s32 dist;
    Ship *owner;
    Rock *rock;
    s32 weapon;
    s16 a, b;

    kind = -1;
    best = NULL;
    bestDist = 0;
    component = 0;
    subComponent = 0;
    if (beam->unkA4 != 0 && beam->unkA0 == 0) {
        return;
    }
    for (; ship != NULL; ship = ship->next) {
        u32 flags;
        if (ship->active == 0) continue;
        flags = ship->flagsFC;
        if ((flags & 0x10010) != 0x10000) continue;
        owner = beam->owner;
        if (ship == owner) continue;
        if (D_8005C9B0[ship->classId].flags & 6) continue;
        if (owner->flags100 & ship->flags100 & 0x2000) continue;
        if (owner->flags104 & ship->flags104 & 0x800000) continue;
        if (owner->flagsFC & flags & 0x1000000) continue;
        if (g_TurretMode != 0 && (owner->flags100 & 0x100) && ship == g_PlayerShips) continue;
        start = beam->start;
        end = beam->end;
        result = 0;
        if ((ship->shield != 0 && ship->shieldDown == 0) || (ship == D_8011E544 && D_8011E540 != 0)) {
            D_8011D810 = 0;
            D_8011D824 = 0;
            result = Coll_SegmentVsObjectShield(&end, &start, ship, &hit);
        }
        if (result == 0) {
            if (ship->shield == 0 || ship->shieldDown != 0 || ship == D_8011E544) {
                D_8011D810 = 0;
                D_8011D824 = 0;
                if ((D_8005C9B0[ship->classId].flags & 1) || (ship->flags100 & 0x1000)) {
                    result = Coll_SegmentVsObjectShield(&end, &start, ship, &hit);
                } else {
                    result = Collision_RaycastShip(&end, &start, ship, &hit);
                }
            }
            if (result == 0) continue;
        }
        diff[0] = hit.x - beam->end.x;
        diff[1] = hit.y - beam->end.y;
        diff[2] = hit.z - beam->end.z;
        dist = Math_VectorLength(diff);
        if (best != NULL) { if (dist >= bestDist) continue; }
        {
            kind = 0;
            best = ship;
            bestDist = dist;
            bestHit = hit;
            component = D_8011D810;
            subComponent = D_8011D824;
        }
    }
    if (D_8011DA84 != 0) {
        for (rock = D_8011DA34; rock != NULL; rock = rock->next) {
            if (rock->active == 0) continue;
            start = beam->start;
            end = beam->end;
            if (!(rock->x - rock->radius < beam->start.x || rock->x - rock->radius < beam->end.x)) continue;
            if (!(beam->start.x < rock->x + rock->radius || beam->end.x < rock->x + rock->radius)) continue;
            if (!(rock->y - rock->radius < beam->start.y || rock->y - rock->radius < beam->end.y)) continue;
            if (!(beam->start.y < rock->y + rock->radius || beam->end.y < rock->y + rock->radius)) continue;
            if (!(rock->z - rock->radius < beam->start.z || rock->z - rock->radius < beam->end.z)) continue;
            if (!(beam->start.z < rock->z + rock->radius || beam->end.z < rock->z + rock->radius)) continue;
            if (Coll_SegmentVsObjectEllipsoid(&end, &start, rock, rock->orient, rock->unk5A, rock->unk46, &hit, 5000) == 0) continue;
            diff[0] = hit.x - beam->end.x;
            diff[1] = hit.y - beam->end.y;
            diff[2] = hit.z - beam->end.z;
            dist = Math_VectorLength(diff);
            if (best != NULL) { if (dist >= bestDist) continue; }
        {
                kind = 1;
                best = (Ship *)rock;
                bestDist = dist;
                bestHit = hit;
                component = 0;
                subComponent = 0;
            }
        }
    }
    if (best != NULL) {
        beam->hitDist = bestDist;
        switch (kind) {
        case 0:
            if ((best->flagsFC & 0x60000) && (beam->owner->flagsFC & 0x60000)) {
                beam->flags |= 0x80;
            }
            if (!(beam->flags & 0x100) && beam->unkA0 == 0) {
                if (best->shield != 0 && best->shieldDown == 0 && best != D_8011E544) {
                    Shield_SpawnHit(best, &bestHit, 0);
                } else {
                    Fx_SpawnSparkBurst(&bestHit, 3, 0, 0xFF8080, 15);
                }
                beam->hit = 1;
                neg[0] = -beam->dir[0];
                neg[1] = -beam->dir[1];
                neg[2] = -beam->dir[2];
                dir[0] = beam->start.x - beam->end.x;
                dir[1] = beam->start.y - beam->end.y;
                dir[2] = beam->start.z - beam->end.z;
                Math_NormalizeVector(dir, dir);
                weapon = 0;
                if (beam->owner->weapon != NULL) {
                    weapon = beam->owner->weapon->id;
                }
                if ((beam->flags & 0x800) || (best == D_8011E544 && D_8011E540 != 0)) {
                    Beam_MarkPlayerHit(beam);
                    D_80116DA4 = 1;
                    Stats_CountPlayerHit(best, beam->owner);
                    if (beam->lastTarget == best && beam->lastTimer != 0) {
                        D_80116DA8 = 1;
                    }
                    if (best->flagsFC & 0x400) {
                        a = beam->unk10;
                        b = beam->unk12;
                    } else {
                        a = 0;
                        b = 0;
                    }
                    if (beam->flags & 0x1000) {
                        Ship_ApplyDamage(best, weapon, &bestHit, dir, a, b, -beam->damage);
                    } else {
                        Ship_ApplyDamage(best, weapon, &bestHit, dir, a, b, beam->damage);
                    }
                } else {
                    Beam_MarkPlayerHit(beam);
                    D_80116DA4 = 1;
                    Stats_CountPlayerHit(best, beam->owner);
                    if (beam->lastTarget == best && beam->lastTimer != 0) {
                        D_80116DA8 = 1;
                    }
                    if (beam->flags & 0x1000) {
                        Ship_ApplyDamage(best, weapon, &bestHit, dir, beam->unk10, beam->unk12, -beam->damage);
                    } else {
                        Ship_ApplyDamage(best, weapon, &bestHit, dir, beam->unk10, beam->unk12, beam->damage);
                    }
                }
                if (beam->lastTarget != best || beam->lastTimer == 0) {
                    beam->lastTimer = 30;
                    beam->lastTarget = best;
                }
                if (!(beam->owner->flagsFC & 0x60000)) {
                    beam->flags |= 0x800;
                }
            }
            if (component != 0) {
                Ship_DamageComponent(best, component, subComponent, beam->unk12);
            }
            if (D_8011DAF6 != 0 && best->hp <= 0) {
                Versus_ScoreKill(best, beam->owner);
            }
            break;
        case 1:
            beam->hit = kind;
            Asteroid_OnHit(best, &bestHit);
            break;
        }
    } else {
        beam->hit = 0;
        beam->hitDist = beam->range;
    }
}
