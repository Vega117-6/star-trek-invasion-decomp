#include "common.h"
/** AiGroup_Update @ 0x800FDF1C (GAME.OVL) [confirmed]
 * Per-frame callback +0x48 of AiGroup_Create: rotates the members around the guide with the YXZ matrix of the
 * angles +0x58..0x60, fires with Proj_FireClass11 (1/256 per frame, 1/64 when locked, only if the guide's target
 * +0xD8 is within 80000), locks onto the target if distance < 30000 (timer +0x70 from 0x177 to 300), when the
 * group is empty it destroys itself and, with +0x94, posts event 0x2E to the owner.
 */

typedef struct { s32 a, b, c, d; } Quad;
typedef struct Slot Slot;
typedef struct Ship Ship;
typedef struct { u8 pad0[0x28]; s32 f28; s32 f2C; s32 f30; u8 pad34[0x94]; s16 index; } Cfg;
typedef struct { Slot *first; u8 pad4[0x10]; u8 flag14; } Ext;
struct Slot {
    u8 pad0[8];
    s32 pos[3];
    u8 pad14[8];
    Ship *ship;
    u8 pad20[0x28];
    Ext *ext;
};
struct Ship {
    Cfg *cfg;
    u8 pad4[8];
    s8 alive;
    u8 padD[7];
    s32 x, y, z;
    u8 pad20[0xB8];
    Ship *target;
    u8 padDC[0x24];
    u32 flags;
    u8 pad104[8];
    Quad mat[2];
};
typedef struct {
    Slot *leader;
    s32 ang[3];
    s32 speed;
    s32 speedGoal;
    s32 axisMask;
    s32 timer;
    s32 rangeMin;
    s32 rangeMax;
    u8 mode;
    u8 bOffsetSet;
    u8 base;
    u8 count;
    s32 hold;
    s32 off[3];
    u8 pad3C[4];
    u8 bDestroy;
    u8 pad41[3];
    Slot *owner;
} Group;
typedef struct {
    u8 pad0[0x54];
    Group g;
} Self;

extern s32 D_8005695C;
extern u8 *D_8011C2FC;
extern Slot *D_8011FCE8[];
extern u16 D_8011FCE4;

s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
s32 Ship_GetDistance(Ship *a, Ship *b);
void Vec3_Sub(s32 *out, s32 *a, s32 *b);
void Math_SetIdentityMatrix(s32 *m);
void Math_RotateMatrixYXZ(s32 *m, s32 a, s32 b, s32 c);
void ApplyMatrixLV(s32 *m, s32 *in, s32 *out);
void Vec3_AddInPlace(s32 *a, s32 *b);
void Math_NormalizeVector(s32 *in, s32 *out);
void Proj_FireClass11(Ship *s, s32 *a, s32 *dir, s32 speed);
s32 Math_RandRange(s32 a, s32 b);
void AiGroup_Destroy(Self *self);
void Obj_Destroy(Self *self);
void Mission_PostShipEvent(Slot *s, s32 a, s32 b, s32 c, s32 d);

#define STEP(r) (((-(r)) >> 3) ^ ((r) << 5))

void AiGroup_Update(Self *self) {
    Group *g;
    Ship *ship;
    Ship *tgt;
    Ship *child;
    Cfg *c;
    Slot *slot;
    Slot *s0;
    Slot *own;
    s32 dist;
    s32 mask;
    u16 fired;
    s32 big;
    u16 i;
    u16 n;
    u16 base;
    u8 destroy;
    s32 rnd;
    s32 r1;
    s32 r3;
    s32 acc[3];
    s32 zero[3];
    s32 m[8];
    s32 *mp;
    s32 dir[3];
    s32 dir2[3];

    dist = 0;
    mask = 0xFF;
    g = &self->g;
    fired = 0;
    if (g->owner) {
        s0 = g->owner->ext->first;
        if (s0->ship == 0 || s0->ship->alive == 0) g->owner = 0;
    }
    ship = g->leader->ship;
    tgt = ship->target;
    if (ship) {
        if (tgt) {
            dist = Math_ApproxDistance3(tgt->x - ship->x, tgt->y - ship->y, tgt->z - ship->z);
            if (dist < 30000) {
                if (g->timer == 0) {
                    g->timer = 0x177;
                    ship->flags |= 0x1000000;
                }
            }
            if (g->timer != 0) {
                if (g->timer == 0x177) {
                    dist = Ship_GetDistance(ship, tgt);
                    if (dist < 1500) {
                        g->timer = g->timer - 1;
                    } else {
                        ship->cfg->f28 = ship->cfg->f30;
                        c = ship->cfg;
                        if ((c->f28 >> 2) < c->f2C) {
                            if (tgt->cfg->f2C < c->f2C) c->f2C = c->f2C - (c->f2C >> 5);
                        }
                    }
                    goto end;
                }
                if (--g->timer == 300) {
                    Cfg *restore = ship->cfg;
                    s32 idx = restore->index;
                    u8 *tab = D_8011C2FC;
                    tab += idx * 68;
                    restore->f28 = *(s32 *)(tab + 0x10);
                    ship->flags &= 0xFEFFFFFF;
                    g->bOffsetSet = 0;
                    goto end;
                }
                if (g->timer > 300) {
                    if (g->hold < 60) g->hold++;
                    c = ship->cfg;
                    if (c->f2C != 0 && tgt->cfg->f2C == 0) {
                        c->f2C = c->f2C - (c->f2C >> 2);
                    } else {
                        if (!g->bOffsetSet) {
                            g->off[0] = ship->x - tgt->x;
                            g->off[1] = ship->y - tgt->y;
                            g->off[2] = ship->z - tgt->z;
                            g->bOffsetSet = 1;
                        }
                        ship->x = tgt->x + g->off[0];
                        ship->y = tgt->y + g->off[1];
                        ship->z = tgt->z + g->off[2];
                    }
                    mask = 0x3F;
                    goto end;
                }
            }
            if (g->hold != 0) g->hold--;
        }
end:
        i = 0;
        if (g->count) {
            mp = m;
            big = 0x7FFFFFFF;
            do {
                slot = D_8011FCE8[i + g->base];
                child = slot->ship;
                if (child) {
                    Vec3_Sub(acc, slot->pos, g->leader->pos);
                    Math_SetIdentityMatrix(mp);
                    Math_RotateMatrixYXZ(mp, g->ang[0] & 0xFFF, g->ang[1] & 0xFFF, g->ang[2] & 0xFFF);
                    ApplyMatrixLV(mp, acc, acc);
                    Vec3_AddInPlace(acc, &ship->x);
                    child->x = acc[0];
                    child->y = acc[1];
                    child->z = acc[2];
                    child->mat[0] = ship->mat[0];
                    child->mat[1] = ship->mat[1];
                    if (tgt) if (dist <= 0x1387F) {
                        r1 = STEP(D_8005695C);
                        rnd = STEP(r1);
                        D_8005695C = rnd;
                        if ((rnd & (mask & big)) == 0) {
                            r3 = STEP(rnd);
                            D_8005695C = r3;
                            zero[0] = 0;
                            zero[1] = 0;
                            zero[2] = 0;
                            if (g->mode || (r1 & 3)) {
                                dir[0] = tgt->x - child->x;
                                dir[1] = tgt->y - child->y;
                                dir[2] = tgt->z - child->z;
                                Math_NormalizeVector(dir, dir);
                                Proj_FireClass11(child, zero, dir, 200);
                            } else {
                                dir2[0] = tgt->x - child->x;
                                dir2[1] = tgt->y - child->y;
                                D_8005695C = STEP(r3);
                                dir2[2] = tgt->z - child->z;
                                s0 = (Slot *)dir2;
                                Math_NormalizeVector((s32 *)s0, (s32 *)s0);
                                Proj_FireClass11(child, zero, (s32 *)s0, 100);
                            }
                        }
                    }
                    fired++;
                }
                i++;
            } while (i < g->count);
        }
        if (g->axisMask & 1) g->ang[0] += g->speed;
        if (g->axisMask & 2) g->ang[1] += g->speed;
        if (g->axisMask & 4) g->ang[2] += g->speed;
        rnd = D_8005695C;
        D_8005695C = STEP(rnd);
        if ((D_8005695C & 0x3F) == 0) {
            g->speedGoal = Math_RandRange(g->rangeMin, g->rangeMax);
            g->axisMask = Math_RandRange(1, 7);
        } else if (g->speed != g->speedGoal) {
            g->speed = (g->speedGoal < g->speed) ? g->speed - 1 : g->speed + 1;
        }
    }
    if (fired == 0) {
        rnd = (s32)g->owner;
        i = g->count;
        base = g->base;
        destroy = g->bDestroy;
        if (rnd) {
            do { do { do { s0 = ((Slot *)rnd)->ext->first; } while (0); } while (0); } while (0);
            g = (Group *)rnd;
        } else {
            g = 0;
            s0 = 0;
        }
        if (destroy) AiGroup_Destroy(self);
        while (i--) {
            D_8011FCE8[base + i] = 0;
            D_8011FCE4--;
        }
        if (destroy) {
            if (D_8011FCE4 == 0) if (s0) {
                Mission_PostShipEvent(s0, 0x2E, 0, 0, 0);
                ((Slot *)g)->ext->flag14 = 1;
            }
        }
        if (!destroy) Obj_Destroy(self);
    }
}
