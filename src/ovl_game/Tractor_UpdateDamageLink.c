#include "common.h"
/** Tractor_UpdateDamageLink @ 0x800E348C (GAME.OVL) [confirmed]
 * Callback +0x48 of Tractor_CreateDamageLink: for up to 0xB3 frames brakes the target (+0x2c toward 0, then
 * attraction +0x80 up to 200 if beyond 0x7530), every +0x74 frames Ship_ApplyDamage(target,0,...,+0x70,+0x70,0)
 * and +0x70 += +0x7c, destroys projectiles within 5000 of the mouth (budget +0x84).
 */

typedef struct Shared {
    u8 pad0[0x2C];
    s32 power;
} Shared;

typedef struct Ship {
    Shared *shared;
    u8 pad4[8];
    s8 active;
    u8 padd[7];
    s32 x;
    s32 y;
    s32 z;
    s32 px;
    s32 py;
    s32 pz;
    u8 pad2c[0x10];
    s32 hp;
    u8 pad40[0xBC];
    u32 flags;
    u8 pad100[0xC];
    u8 matrix[0x20];
} Ship;

typedef struct Link {
    Ship *src;
    s32 vec[4];
    Ship *dst;
    s32 beam;
    s32 damage;
    s32 interval;
    s32 timer;
    s32 step;
    s32 strength;
    s32 hits;
    s32 vel[3];
} Link;

typedef struct Tractor {
    u8 pad0[0x4C];
    void (*onEnd)(struct Tractor *);
    u8 pad50[4];
    Link link;
    u8 pad94[4];
    s32 age;
} Tractor;

typedef struct Camera {
    u8 pad0[0x98];
    s16 mode;
} Camera;

void ApplyMatrixLV(void *, void *, void *);
void Fx_SpawnExplosionAt(s32, void *, s32);
s32 Math_ApproachClamped(s32, s32, s32);
s32 Math_ApproxDistance3(s32, s32, s32);
void Math_CopyVector(void *, void *);
void Math_NormalizeVector(void *, void *);
void Proj_Kill(void *);
void *Projectile_FindInRadius(void *, void *, s32);
void Ship_ApplyDamage(Ship *, s32, void *, void *, s32, s32, s32);
void Tractor_DrawBeamStrip(void *, void *, s32, s32);
void Tractor_PlayContactEffect(void *, void *, void *);
extern void *D_8011A1E4;
extern s32 D_8011A5C8[];
extern struct { s32 v; } D_8011A5CC;
extern s32 D_8011A5D0;
extern s32 D_8011AB94;
extern Camera *g_CurrentCamera;

void Tractor_UpdateDamageLink(Tractor *t) {
    s32 dir[3];
    s32 pos[3];
    s32 end[3];
    Link *l;
    Ship *src;
    Ship *dst;
    void *proj;
    void *next;
    s32 dist;
    s32 b;
    s32 c;

    src = t->link.src;
    t->age++;
    dst = t->link.dst;
    l = &t->link;
    if (!(src->active && dst->active && t->age < 180)) {
        goto fail;
    }
    {
        ApplyMatrixLV(src->matrix, l->vec, pos);
        do { do { do {
        do { { c = pos[0]; b = src->x; c += b; pos[0] = c; } } while (0);
        { c = pos[1]; b = src->y; c += b; pos[1] = c; }
        { c = pos[2]; b = src->z; c += b; pos[2] = c; }
        } while (0); } while (0); } while (0);
        if ((dst->flags & 0x20000) && g_CurrentCamera->mode == 0) {
            ApplyMatrixLV(src->matrix, l->vel, D_8011A5C8);
            *(s32 *)((u8 *)D_8011A5C8 + 0) += src->x;
            D_8011A5CC.v += src->y;
            D_8011AB94 = 1;
            D_8011A5D0 += src->z;
        } else {
            ApplyMatrixLV(src->matrix, l->vel, &dst->x);
            dst->x += src->x;
            dst->y += src->y;
            D_8011AB94 = 0;
            dst->z += src->z;
        }
        if (dst->shared->power != 0) {
            dst->shared->power = Math_ApproachClamped(dst->shared->power, 0, 5000);
            if (dst->shared->power != 0) {
                goto skip;
            }
        }
        {
            dist = Math_ApproxDistance3(pos[0] - dst->x, pos[1] - dst->y, pos[2] - dst->z);
            if (dist >= 30001) {
                l->strength = Math_ApproachClamped(l->strength, 200, 5);
            } else {
                l->strength = Math_ApproachClamped(l->strength, 0, -20);
            }
        }
skip:
        if (l->strength != 0) {
            dir[0] = dst->x - pos[0];
            dir[1] = dst->y - pos[1];
            dir[2] = dst->z - pos[2];
            Math_NormalizeVector(dir, dir);
            l->vel[0] -= (dir[0] * l->strength) >> 12;
            l->vel[1] -= (dir[1] * l->strength) >> 12;
            l->vel[2] -= (dir[2] * l->strength) >> 12;
        }
        if (--l->timer <= 0) {
            dir[0] = dst->x - dst->px;
            dir[1] = dst->y - dst->py;
            dir[2] = dst->z - dst->pz;
            Ship_ApplyDamage(l->dst, 0, &src->x, dir, (s16)l->damage, (s16)l->damage, 0);
            Fx_SpawnExplosionAt(0, &dst->x, -4);
            l->damage += l->step;
            l->timer = l->interval;
            if (l->dst->hp > 0) {
                goto search;
            }
fail:
            t->onEnd(t);
            return;
        }
search:
        proj = D_8011A1E4;
again:
        proj = Projectile_FindInRadius(proj, pos, 5000);
        if (proj != 0) {
            next = *(void **)((u8 *)proj + 0x68);
            Proj_Kill(proj);
            Tractor_PlayContactEffect(t, (u8 *)proj + 0x2C, &dst->x);
            if (--l->hits <= 0) {
                goto fail;
            }
            proj = next;
            goto again;
        }
        Math_CopyVector(&dst->x, end);
        Tractor_DrawBeamStrip((void *)(((u32)&pos[1] | ((u32)t >> 31 >> 1)) - 4), end, l->beam, 1);
    }
}
