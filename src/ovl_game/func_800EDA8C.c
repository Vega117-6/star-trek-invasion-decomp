/** Shield_IntersectSegment @ 0x800EDA8C (GAME.OVL) [confirmed]
 * Projectile segment (+0x38..0x40 previous, +0x2c..0x34 current) brought into model space with
 * ApplyTransposeMatrixLV on ship+0x10c, quadratic equation with Math_Sqrt for the ellipsoid (radius rec+0x18,
 * half-axes 8005c9d4 or 80118fb4 for the player with 8011e164) and t in 1/256; returns 1 with point and normal;
 * only caller Collision_ProjectilesVsShip 800b77c0.
 */
#include "common.h"

typedef struct ShieldEntry {
    u8 pad0[0x24];
    s16 radii[4];     /* 0x24 */
    s16 scale[4];     /* 0x2C */
    u8 pad1[0x64 - 0x34];
} ShieldEntry;

typedef struct Params {
    u8 pad0[0x18];
    s16 radius;       /* 0x18 */
} Params;

typedef struct Seg {
    u8 pad0[8];
    u16 flags;        /* 0x08 */
    u8 pad1[0x2C - 0x0A];
    s32 end[3];       /* 0x2C */
    s32 start[3];     /* 0x38 */
} Seg;

typedef struct Shield {
    u8 pad0[0xD];
    s8 shift;         /* 0x0D */
    u8 pad1[6];
    s32 pos[3];       /* 0x14 */
    u8 pad2[0x10C - 0x20];
    s32 mat[8];       /* 0x10C */
    u8 pad3[0x160 - 0x12C];
    s16 type;         /* 0x160 */
} Shield;

extern ShieldEntry D_8005C9B0[];
extern Shield *D_80115ED4;
extern Shield *D_8011E544;
extern s16 D_8011E164;
extern s16 D_80118FB4[];
extern s16 D_8011E550[];
extern s16 D_80058DCA;

Params *Shield_GetParams(Shield *s);
void ApplyTransposeMatrixLV(void *m, s32 *in, s32 *out);
void ApplyMatrixLV(void *m, s32 *in, s32 *out);
s32 Math_Sqrt(s32 v);
void Math_NormalizeVector(s32 *in, s32 *out);

s32 Shield_IntersectSegment(register Seg *seg, Shield *sh, s32 *hit, s32 *normal) {
    s32 rel[4];
    s32 dir[4];
    s32 lp[4];
    s32 ld[4];
    s32 p[4];
    s32 q[4];
    s32 d[4];
    s32 *start = seg->start;
    ShieldEntry *entry = &D_8005C9B0[sh->type];
    s16 *radii;
    s16 *scale;
    s32 shift;
    Params *params;
    s32 radius;
    s32 bound;
    s32 m;
    s32 a;
    s32 b;
    s32 c;
    s32 e;
    s32 f;
    s32 norm;
    s32 r2;
    s32 p2;
    s32 qq;
    s32 b2;
    s32 disc;
    s32 root;
    s32 t1;
    s32 t2;
    s32 t;
    s32 n;
    s32 sa;

    if (sh == D_80115ED4 && D_8011E164 != 0) {
        shift = 2;
        radii = D_80118FB4;
        scale = D_8011E550;
    } else {
        radii = entry->radii;
        do { do { scale = entry->scale; } while (0); } while (0);
        shift = sh->shift;
    }
    params = Shield_GetParams(sh);
    radius = params->radius;
    if (D_80058DCA == 2) {
        radius = (radius * 4) / 3;
    }
    do { do { d[0] = seg->end[0] - seg->start[0]; } while (0); } while (0);
    d[1] = seg->end[1] - seg->start[1];
    d[2] = seg->end[2] - seg->start[2];
    if (shift >= 0) {
        sa = shift;
        rel[0] = (start[0] - sh->pos[0]) >> sa;
        rel[1] = (start[1] - sh->pos[1]) >> sa;
        rel[2] = (start[2] - sh->pos[2]) >> sa;
        dir[0] = d[0] >> sa;
        dir[1] = d[1] >> sa;
        dir[2] = d[2] >> sa;
    } else {
        sa = -shift;
        rel[0] = (start[0] - sh->pos[0]) << sa;
        rel[1] = (start[1] - sh->pos[1]) << sa;
        rel[2] = (start[2] - sh->pos[2]) << sa;
        dir[0] = d[0] << sa;
        dir[1] = d[1] << sa;
        dir[2] = d[2] << sa;
    }
    bound = ((radii[3] * params->radius) >> 12) + 0xCE4;
    if ((rel[0] < 0 ? -rel[0] : rel[0]) > bound ||
        (rel[1] < 0 ? -rel[1] : rel[1]) > bound ||
        (rel[2] < 0 ? -rel[2] : rel[2]) > bound) {
        if (!(seg->flags & 0x400)) return 0;
        if (sh == D_8011E544) goto hit_start;
        return 0;
    }
    ApplyTransposeMatrixLV(sh->mat, rel, lp);
    ApplyTransposeMatrixLV(sh->mat, dir, ld);
    p[0] = (lp[0] * scale[0]) >> 12;
    p[1] = (lp[1] * scale[1]) >> 12;
    p[2] = (lp[2] * scale[2]) >> 12;
    q[0] = (ld[0] * scale[0]) >> 12;
    q[1] = (ld[1] * scale[1]) >> 12;
    q[2] = (ld[2] * scale[2]) >> 12;
    n = 0;
    m = __builtin_abs(p[0]) | __builtin_abs(p[1]) | __builtin_abs(p[2]) | __builtin_abs(q[0]) | __builtin_abs(q[1]) | __builtin_abs(q[2]);
    m |= radius;
    while (m >= 0x80) {
        m >>= 1;
        n++;
    }
    p[0] >>= n;
    p[1] >>= n;
    p[2] >>= n;
    q[0] >>= n;
    q[1] >>= n;
    q[2] >>= n;
    radius >>= n;
    p2 = p[0] * p[0] + p[1] * p[1] + p[2] * p[2];
    r2 = radius * radius;
    if (r2 < p2) goto intersect;
    do { if (sh != D_8011E544) goto hit_start; } while (0);
    if (!(seg->flags & 0x200)) goto intersect;
hit_start:
    {
        s32 h0 = start[0], h1 = start[1], h2 = start[2], h3 = start[3];
        hit[0] = h0; hit[1] = h1; hit[2] = h2; hit[3] = h3;
    }
    goto normal_calc;
intersect:
    qq = q[0] * q[0] + q[1] * q[1] + q[2] * q[2];
    if (qq == 0) return 0;
    b2 = (q[0] * p[0] + q[1] * p[1] + q[2] * p[2]) * 2;
    disc = b2 * b2 - ((qq * (p2 - r2)) << 2);
    if (disc < 0) return 0;
    root = Math_Sqrt(disc);
    qq <<= 1;
    t1 = ((-b2 + root) << 8) / qq;
    t2 = ((-b2 - root) << 8) / qq;
    if ((u32)t1 > 0x100) {
        if ((u32)t2 > 0x100) return 0;
        t = t2;
    } else if ((u32)t2 > 0x100) {
        t = t1;
    } else if (t1 < t2) {
        t = t1;
    } else {
        t = t2;
    }
    hit[0] = start[0] + ((d[0] * t) >> 8);
    hit[1] = start[1] + ((d[1] * t) >> 8);
    hit[2] = start[2] + ((d[2] * t) >> 8);
normal_calc:
    {
        s32 k;
        k = (radii[0] * radius) >> 12;
        normal[0] = (lp[0] << 12) / (k * k);
        k = (radii[1] * radius) >> 12;
        normal[1] = (lp[1] << 12) / (k * k);
        k = (radii[2] * radius) >> 12;
        normal[2] = (lp[2] << 12) / (k * k);
    }
    ApplyMatrixLV(sh->mat, normal, normal);
    do { do { Math_NormalizeVector(normal, normal); } while (0); } while (0);
    return 1;
}
