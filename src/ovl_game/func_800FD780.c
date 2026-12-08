#include "common.h"
/** Vortex_Detonate @ 0x800FD780 (GAME.OVL) [confirmed]
 * State +0x166 = 3, timer +0xB8 = 0x3C; for ships within the radius weapon[2]+0x26 (8011C308+0x8E) without
 * +0x100&0x200000 calls Ship_ApplyDamage with damage weapon[2]+0x1E/+0x1C, pushes them away (vel +=
 * dir<<4>>size) and makes them spin, then flash 0x70, Fx_SpawnSparkBurst, Fx_SpawnDetonationFlash and
 * Snd_PlayExplosion.
 */

typedef struct Ship {
    u8 pad0[0xE];
    u16 rx;
    u16 ry;
    u16 rz;
    s32 pos[3];
    u8 pad1[0xC];
    s32 vel[3];
    u8 pad2[0xC8];
    u32 flags;
} Ship;

typedef struct Vortex {
    u8 pad0[0x14];
    s32 pos[3];
    u8 pad1[0x58];
    s32 owner;
    u8 pad2[0x3C];
    s32 timer;
    u8 pad3[0x44];
    u32 flags;
    u8 pad4[4];
    s32 target;
    u8 pad5[0x5A];
    u8 state;
    u8 pad6;
    u8 aux;
} Vortex;

typedef struct Params {
    u8 pad0[0x84];
    u16 dmgB;
    u16 dmgA;
    u8 pad1[6];
    u16 range;
} Params;

extern Params *D_8011C308;
extern Ship *D_80059AD8[];
extern s32 D_80116DA0;
extern s32 Ship_CollectInRange(Vortex *, s32, Ship **, s32);
extern s32 Obj_GetSizeClass(Ship *);
extern void Math_NormalizeVector(void *, void *);
extern void Stats_CountPlayerHit(Ship *, s32);
extern void Ship_ApplyDamage(Ship *, s32, s32 *, s32 *, s32, s32, s32);
extern void Fx_AddScreenFlash(s32, s32, s32);
extern void Fx_SpawnSparkBurst(s32 *, s32, s32, s32, s32);
extern void Fx_SpawnDetonationFlash(Vortex *, s32 *, s32, s32, s32);
extern void Snd_PlayExplosion(s32 *, s32);

void Vortex_Detonate(Vortex *v) {
    s32 diff[3];
    s32 hit;
    s32 i;
    s32 count;
    s32 size;
    s32 mask;
    s32 *pos;
    s32 range;
    u16 dmgA;
    u16 dmgB;
    Ship *ship;
    Params *p;

    p = D_8011C308;
    hit = 0;
    v->state = 3;
    v->timer = 0x3C;
    range = p->range;
    dmgA = p->dmgA;
    dmgB = p->dmgB;
    count = Ship_CollectInRange(v, range, D_80059AD8, 0);
    i = 0;

    for (i = 0; i < count; i++) {
        mask = 0x1FF;
        ship = D_80059AD8[i];
        if (!(ship->flags & 0x200000)) {
            size = Obj_GetSizeClass(ship);
            diff[0] = ship->pos[0] - v->pos[0];
            diff[1] = ship->pos[1] - v->pos[1];
            diff[2] = ship->pos[2] - v->pos[2];
            Math_NormalizeVector(diff, diff);
            D_80116DA0 = hit;
            if (hit == 0) {
                Stats_CountPlayerHit(ship, v->owner);
            }
            Ship_ApplyDamage(ship, v->target, v->pos, diff, (s16)dmgA, (s16)dmgB, -v->aux);
            Math_NormalizeVector(diff, diff);
            ship->vel[0] += (diff[0] << 4) >> size;
            ship->vel[1] += (diff[1] << 4) >> size;
            ship->vel[2] += (diff[2] << 4) >> size;
            if ((s32)ship & 0x20) {
                ship->rx += ((s32)ship >> 16) & (mask >> size);
            } else {
                ship->rx -= ((s32)ship >> 16) & (mask >> size);
            }
            if ((s32)ship & 0x80) {
                ship->ry += ((s32)ship >> 20) & (mask >> size);
            } else {
                ship->ry -= ((s32)ship >> 20) & (mask >> size);
            }
            if ((s32)ship & 0x100) {
                ship->rz += ((s32)ship >> 22) & (mask >> size);
            } else {
                ship->rz -= ((s32)ship >> 22) & (mask >> size);
            }
            hit = 0;
        }
    }
    Fx_AddScreenFlash(0x70, 0x70, 0x70);
    pos = v->pos;
    Fx_SpawnSparkBurst(pos, 150, 256, -2, 15);
    Fx_SpawnDetonationFlash(v, pos, range, v->aux, v->flags & 0x80000);
    Snd_PlayExplosion(pos, 1);
}
