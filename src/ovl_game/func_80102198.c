#include "common.h"
/** BorgTube_UpdateSpinner @ 0x80102198 (GAME.OVL) [confirmed]
 * Update (+0x48) of the active bgtutu: state machine on +0x8a (0 init, 1 sweeps a 0x60 ray in Y with
 * Borg_RaycastNearestHit and locks onto the player within 100000, 2 fade and Ai_TryFireAtPlayerDefault); active
 * within 150000.
 */

typedef struct Vec4 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Vec4;

typedef struct Vec8 {
    u8 b[8];
} Vec8;

typedef struct Beam {
    u8 p0[8];
    s32 flags;
    u8 pC[0xBC];
    s32 c8;
    s32 pCC;
    s32 d0;
    s32 d4;
} Beam;

typedef struct Def {
    u8 p0[0x60];
    Beam *beam;
    s32 p64;
    u16 *table;
} Def;

typedef struct Spin {
    s32 angle;
    s16 a;
    s16 b;
    s16 c;
    s16 d;
    s16 e;
    u8 active;
    u8 cnt;
    Vec4 org;
    u8 t0;
    u8 t1;
    u8 state;
} Spin;

typedef struct Spinner {
    u8 p0[0x14];
    Vec4 pos;
    u8 p24[0x30];
    s32 node;
    Def *def;
    u8 p5C[0xC];
    Spin spin;
} Spinner;

typedef struct Player {
    u8 p0[0x14];
    Vec4 pos;
} Player;

extern Player *D_80115ED4;
extern Vec4 D_8006CF18;
extern Vec8 D_8006CF28;
extern s32 D_8005695C;

void Ship_LocalToWorldScaled(Spinner *s, Vec4 *in, Vec4 *out, s32 k);
s32 Math_ApproxDistance3(s32 a, s32 b, s32 c);
void Vec3_Sub(Vec4 *out, Vec4 *a, Vec4 *b);
void Vec3_Add(Vec4 *out, Vec4 *a, Vec4 *b);
void Vec3_SubInPlace(Vec4 *a, Vec4 *b);
s32 Math_ClampAbs(s32 v, s32 lim);
void Math_RotateMatrixY(void *m, s16 *out, s32 angle);
s32 Borg_RaycastNearestHit(s32 node, Vec4 *from, Vec4 *to, Vec4 *hit);
void Math_NormalizeVector(Vec4 *in, Vec4 *out);
s32 Math_DotProduct(Vec4 *a, Vec4 *b);
void Borg_QueueRandomVoiceLine(void);
void Beam_Kill(Beam *b);
Beam *Beam_FireAtPoint(Spinner *s, Vec4 *from, Vec4 *to, s32 a, s32 b, s32 c, s32 d);
void Beam_SetTargetPoint(Beam *b, Vec4 *p);
void BorgTube_TryFireAtPlayerDefault(Spinner *s, Vec8 *v);

void BorgTube_UpdateSpinner(Spinner *self) {
    Vec4 base;
    Vec8 muzzle;
    Vec4 tmp;
    Vec4 target;
    Vec4 diff;
    Vec4 world;
    s16 mat[16];
    Vec4 hit;
    Vec4 *tp;
    Def *def;
    Spin *sp;
    Beam *beam;
    Beam *beam1;
    s32 dist;
    s32 d;
    s32 lim;
    s32 seed, seed2, angle0, speed0, oldseed;

    s32 va, vb, vc, vd, ve, initc, inite, initstate;

    base = D_8006CF18;
    muzzle = D_8006CF28;
    def = self->def;
    Ship_LocalToWorldScaled(self, &base, &world, 0);
    dist = Math_ApproxDistance3(world.x - D_80115ED4->pos.x, world.y - D_80115ED4->pos.y,
                                world.z - D_80115ED4->pos.z);
    sp = &self->spin;
    if (dist > 0x249EF) {
        goto far;
    }
    switch (sp->state) {
    case 0:
        sp->angle = 0;
        sp->a = def->table[2];
        sp->c = initc = -((s16)def->table[1] >> 3);
        *(volatile s16 *)&sp->b = initc;
        initstate = *(volatile u8 *)&sp->state;
        inite = -(def->table[1] * 2);
        *(volatile u8 *)&sp->active = 0;
        *(volatile u8 *)&sp->t0 = 0;
        *(volatile u8 *)&sp->t1 = 0;
        *(volatile u8 *)&sp->state = initstate + 1;
        sp->e = inite;
        sp->d = inite;
        return;
    case 1:
        if (sp->active != 0) {
            Vec3_Sub(&diff, &D_80115ED4->pos, &sp->org);
            diff.x = (diff.x * sp->cnt) >> 4;
            diff.y = (diff.y * sp->cnt) >> 4;
            diff.z = (diff.z * sp->cnt) >> 4;
            Vec3_Add(&target, &sp->org, &diff);
            sp->cnt = sp->cnt + 1;
            if (sp->cnt >= 0x11) {
                sp->active = 0;
                sp->state = sp->state + 1;
            }
            break;
        }
        vc = sp->c;
        do { } while (0);
        d = __builtin_abs(sp->b - vc);
        lim = __builtin_abs(sp->a);
        if (lim >= d) goto negate_c;
        sp->b += Math_ClampAbs(vc, lim);
        goto after_c;
    negate_c:
        sp->c = -sp->c;
    after_c:
        d = __builtin_abs(sp->d - sp->e);
        lim = __builtin_abs(sp->a) << 2;
        if (lim < d) {
            sp->d += Math_ClampAbs(sp->e, lim);
        }
        speed0 = sp->a;
        angle0 = sp->angle;
        oldseed = D_8005695C;
        *(u32 *)((u8 *)sp) = angle0 + speed0;
        seed = (-oldseed >> 3) ^ (oldseed << 5);
        D_8005695C = seed;
        if ((seed & 0x7F) == 1) {
            seed2 = (-seed >> 3) ^ (seed << 5);
            D_8005695C = seed2;
            if ((seed2 & 0x3FF) >= 0x2EE) {
                sp->a = -sp->a;
            } else {
                sp->e = -sp->e;
            }
        }
        target = base;
        target.y = target.y + ((sp->b + sp->d) >> 2);
        tp = &target;
        Math_RotateMatrixY((u8 *)self + 0x10C, mat, sp->angle);
        Ship_LocalToWorldScaled(self, tp, tp, 0);
        target.x = target.x + ((mat[0] * 100000) >> 12);
        target.y = target.y + ((mat[3] * 100000) >> 12);
        target.z = target.z + ((mat[6] * 100000) >> 12);
        if (Borg_RaycastNearestHit(self->node, &self->pos, tp, &hit) != 0) {
            target.x = hit.x;
            target.y = hit.y;
            target.z = hit.z;
        }
        beam1 = def->beam;
        if (beam1 == 0) {
            goto fire;
        }
        if (beam1->flags & 0x80) {
            beam1->c8 = 0xFF0000;
            sp->state = sp->state + 1;
            break;
        }
        if (dist > 0x1869F) {
            break;
        }
        tmp = world;
        Vec3_Sub(&diff, &tmp, &D_80115ED4->pos);
        Vec3_SubInPlace(&world, tp);
        Math_NormalizeVector(&diff, &diff);
        Math_NormalizeVector(&world, &world);
        if (Math_DotProduct(&world, &diff) < 0xFFF) {
            break;
        }
        sp->active = 1;
        sp->cnt = 0;
        sp->org = target;
        def->beam->c8 = 0xFF0000;
        Borg_QueueRandomVoiceLine();
        break;
    case 2:
        beam = def->beam;
        if (beam != 0) {
            if ((beam->c8 & 0xFF) < 0xFF) {
                beam->c8 = beam->c8 + 0x505;
                target = D_80115ED4->pos;
            } else {
                Beam_Kill(beam);
                def->beam = 0;
            }
        }
        if (sp->t1 == 0) {
            if (sp->t0 == 0) {
                sp->t1 = 0x3C;
                sp->t0 = 0x1E;
            } else {
                sp->t0 = sp->t0 - 1;
            }
        } else {
            BorgTube_TryFireAtPlayerDefault(self, &muzzle);
            sp->t1 = sp->t1 - 1;
        }
        break;
    default:
        break;
    }
    if (def->beam == 0) {
    fire:
        if (sp->state < 2) {
            def->beam = Beam_FireAtPoint(self, &base, &target, -1, 0x60, 0, 0);
            def->beam->flags = def->beam->flags | 0x100;
            def->beam->flags = def->beam->flags & ~0x200;
            def->beam->d4 = 0x100;
            def->beam->d0 = 0xC0;
        }
    } else {
        Beam_SetTargetPoint(def->beam, &target);
    }
    return;
far:
    if (def->beam != 0) {
        Beam_Kill(def->beam);
        def->beam = 0;
    }
}
