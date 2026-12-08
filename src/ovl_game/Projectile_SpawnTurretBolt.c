#include "common.h"
/** Projectile_SpawnTurretBolt @ 0x800B6360 (GAME.OVL) [confirmed]
 * Proj_Alloc class 8 (bolt with tail) with the weapon passed only by the callers Ship_UpdateHotspotTurrets
 * 800C799C and Spine_UpdateTurret 800C6FD8 (weapon 6, speed 0x898); position and velocity direction*param_3>>12,
 * lifetime table+0x14*30, descriptor from the race template 80116B5C, sound 0x1C, zeroes ShipExt+0x144.
 */

typedef struct Owner {
    u8 pad0[0x50];
    s32 field50;
    u8 pad1[0x74];
    s16 shipType;
    u8 pad2[0x7A];
    s16 field144;
} Owner;

typedef struct Source {
    Owner *owner;
    u8 pad[0x160];
    s16 field164;
} Source;

typedef struct Proj {
    u8 type;
    u8 pad0[5];
    s16 life;
    u8 pad1[8];
    Source *source;
    s32 field14;
    u8 pad2[0x14];
    s32 pos[3];
    s32 start[3];
    s32 vel[3];
    u8 pad3[0x1C];
    s32 field6C;
    u8 pad4[4];
    s16 vel2[3];
} Proj;

typedef struct WeaponDef {
    u8 pad[0xC];
    s32 **speed;
} WeaponDef;

typedef struct Mount {
    u8 pad[0x14];
    u16 life;
    u8 pad2[0x1E];
} Mount;

extern void Obj_GetSpeed(void *);
extern Proj *Proj_Alloc(s32, s32, s32);
extern void Snd_PlayAtPosition(void *, s32);
extern u8 *D_8011C2FC;
extern struct { u8 *volatile entry; } D_80116B5C[];
extern Mount *D_8011C308;

Proj *Projectile_SpawnTurretBolt(Source *src, s32 *dir, s32 scale, s32 *pos, s32 idx) {
    u8 *weapons;
    Proj *p;
    s32 a0;
    u8 kind;
    s32 eight;

    if (src->owner != 0) {
        kind = D_8011C2FC[src->owner->shipType * 0x44 + 0x2D];
    } else {
        kind = 0;
    }
    weapons = D_80116B5C[kind].entry;
    Obj_GetSpeed(src);
    eight = 8;
    a0 = 0;
    if (src->owner != 0) {
        src->owner->field144 = 0;
        p = Proj_Alloc(src->owner->field50, 8, idx);
    }
    else { p = Proj_Alloc(0, 8, idx); }
    if (p != 0) {
        p->source = src;
        p->field14 = src->field164;
        p->pos[0] = p->start[0] = pos[0];
        p->pos[1] = p->start[1] = pos[1];
        p->pos[2] = p->start[2] = pos[2];
        p->vel[0] = (dir[0] * scale) >> 12;
        p->vel[1] = (dir[1] * scale) >> 12;
        p->vel[2] = (dir[2] * scale) >> 12;
        p->type = eight;
        p->life = D_8011C308[idx].life * 30;
        p->field6C = *(s32 *)(weapons + idx * 16 + 0xC);
        Snd_PlayAtPosition(p->pos, 0x1C);
        p->vel2[0] = (dir[0] * **(s32 **)(weapons + 0xC)) >> 12;
        p->vel2[1] = (dir[1] * **(s32 **)(weapons + 0xC)) >> 12;
        p->vel2[2] = (dir[2] * **(s32 **)(weapons + 0xC)) >> 12;
    }
    return p;
}
