/** Weapon_ApplyAreaDamage @ 0x800B0FB4 (GAME.OVL) [confirmed]
 * Read: area damage of projectile id +1: Ai_FindShipsInRange with radius from table +0x0E and
 * Ship_ApplyDamage(ship,+0xC,pos,dir,+2 shields,+0 hull,id); flash type 0x13, Trail_Release +0x58,
 * Stats_CountPlayerHit; callers Proj_UpdateClass9 and Weapon_OnWarheadHitArea.
 */
#include "common.h"

typedef struct { s16 damage; s16 extra; u8 pad4[0xA]; u16 radius; u8 pad10[0x24]; } WeaponStats;
typedef struct { u8 pad[0xFC]; s32 flags; } Owner;
typedef struct {
    u8 pad0;
    u8 type;
    u8 pad2[0xA];
    s32 shooter;
    Owner *owner;
    u8 pad14[0x18];
    s32 pos[3];
    u8 pad38[0x20];
    s32 trail;
} Projectile;
typedef struct { u8 pad[0x14]; s32 pos[3]; } Target;

extern WeaponStats *D_8011C308;
extern Target *D_80059AD8[];
extern s32 D_80116A1C;
extern s32 D_80116A20;
extern s32 D_80116DA0;

void Trail_Release(s32, s32);
void Fx_SpawnDetonationFlash(s32, s32 *, u16, s32, s32);
s16 Weapon_FindShipsInBlast(Projectile *, u16, Target **, s32);
void Math_NormalizeVector(s32 *, s32 *);
void Fx_SpawnExplosionAtPoint(s32 *, s32, s32);
void Stats_CountPlayerHit(Target *, Owner *);
void Ship_ApplyDamage(Target *, s32, s32 *, s32 *, s32, s32, s32);

void Weapon_ApplyAreaDamage(Projectile *proj) {
    s32 dir[3];
    s16 i;
    s16 count;
    s16 hit;
    s32 flags;
    Target *target;
    WeaponStats *stats;

    hit = 0;
    stats = (WeaponStats *)((u8 *)D_8011C308 + proj->type * 0x34);
    if (proj->trail != 0) {
        Trail_Release(proj->trail, proj->trail);
    }
    Fx_SpawnDetonationFlash(0, proj->pos, stats->radius, 0x13, 0);
    i = 0;
    count = Weapon_FindShipsInBlast(proj, stats->radius, D_80059AD8, 0);
    if (count > 0) {
        do {
            target = D_80059AD8[i];
            dir[0] = target->pos[0] - proj->pos[0];
            dir[1] = target->pos[1] - proj->pos[1];
            dir[2] = target->pos[2] - proj->pos[2];
            Math_NormalizeVector(dir, dir);
            Fx_SpawnExplosionAtPoint(proj->pos, 0, 0x808080);
            if ((D_80116DA0 = hit) == 0) {
                Stats_CountPlayerHit(target, proj->owner);
            }
            Ship_ApplyDamage(target, proj->shooter, proj->pos, dir, stats->extra, stats->damage, proj->type);
            hit = 1;
            i++;
        } while (i < count);
    }
    flags = proj->owner->flags;
    if (flags & 0x20000) {
        D_80116A1C = 0;
    } else if (flags & 0x40000) {
        D_80116A20 = 0;
    }
}
