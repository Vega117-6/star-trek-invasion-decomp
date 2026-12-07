/** Ai_UpdateAttack @ 0x80082118 (GAME.OVL) [confirmed]
 * Read: obj+0xC0=0 attack on a target point (hardpoint/subobject/node) with obj+0xC1 states 0 approach+fire
 * (Ai_SteerTowards+Ai_TryFireAtTarget at 6x range), 1 evasion (Ai_StartAvoidance/path), 2 Ai_FollowPath, 3
 * avoidance point, 4 new Ai_StartAttack; obj+0xC0=1 pass mode (modes 4/5) with states 0..7 on orbit points at 4x
 * radius. Ends with Ai_EndAttack.
 */
#include "common.h"

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

typedef struct ShipType {
    char *name;
    u8 pad04[0x40];
} ShipType;

struct Ship;

typedef struct Handle {
    u8 pad0[0x1C];
    struct Ship *ship;   /* 0x1C */
} Handle;

typedef struct ShipExt {
    u8 pad0[0x50];
    void *owner;        /* 0x50 */
    u8 pad54[0x74];
    s16 typeIndex;      /* 0xC8 */
    u8 padCA[0x5E];
    VECTOR avoid;       /* 0x128 */
    u8 pad138[0x4C];
    s16 f184;           /* 0x184 */
    s16 f186;           /* 0x186 */
} ShipExt;

typedef struct Attack {
    u8 pad0[0x11];
    u8 legDone;         /* 0x11 */
    u8 pad12[0x16];
    VECTOR p;           /* 0x28 */
    VECTOR q;           /* 0x38 */
    u8 pad48[0x20];
    Handle *handle;     /* 0x68 */
    u8 mode;            /* 0x6C */
    u8 step;            /* 0x6D */
    u8 idx;             /* 0x6E */
    u8 kind;            /* 0x6F */
    s16 percent;        /* 0x70 */
    u8 f72;             /* 0x72 */
    u8 f73;             /* 0x73 */
    u16 orbit;          /* 0x74 */
    u8 above;           /* 0x76 */
    u8 f77;             /* 0x77 */
} Attack;

typedef struct Ship {
    ShipExt *ext;       /* 0x00 */
    u8 pad4[0x10];
    VECTOR pos;         /* 0x14 */
    u8 pad24[0x30];
    Attack atk;         /* 0x54 */
    u8 padCC[0x2C];
    s32 radius;         /* 0xF8 */
    u32 flagsFC;        /* 0xFC */
    u32 flags100;       /* 0x100 */
    u32 flags104;       /* 0x104 */
    u8 pad108[0x4];
    MATRIX rot;         /* 0x10C */
} Ship;

typedef struct { s8 x, z; } XZ;

extern s32 g_RandomSeed;
extern char D_8006C5A0[];
extern s32 D_80115F0C[];
extern s8 D_80115F18[];
extern s8 D_80115F19[];
extern s32 g_BearingDistance;
extern s32 g_BearingYaw;
extern s32 g_BearingPitch;
extern ShipType *g_ShipTypes;

s32 strcmp(const char *a, const char *b);
void Ai_MoveShip(Ship *ship, s32 a);
void Ship_GetHardpointPosAnimated(Ship *ship, s32 idx, VECTOR *out);
void Ship_GetSubobjectWorldPos(Ship *ship, s32 idx, VECTOR *out);
void Ship_GetNodeWorldPos(Ship *ship, s32 idx, VECTOR *out);
s32 Ship_GetDistance(Ship *a, Ship *b);
s32 Ai_CanHitTarget(Ship *ship, Ship *target, VECTOR *out, s32 a);
s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);
s32 Ai_SteerTowards(Ship *ship, VECTOR *point, s32 a, s32 b, s32 c);
void Ai_TryFireAtTarget(Ship *ship, s32 range, s32 arc, Ship *target);
void Ai_FireAtTargetAnyRange(Ship *ship, Ship *target);
void Ai_StartAvoidance(Ship *ship, Ship *target, s32 a);
void Ai_ComputeAvoidPoint(Ship *ship, Ship *target, s32 a, s32 b, VECTOR *out, s32 c);
void *Path_FindAttackPathById(s32 id);
void Vec3_Sub(VECTOR *out, VECTOR *a, VECTOR *b);
void Vec3_Add(VECTOR *out, VECTOR *a, VECTOR *b);
void Vec3_AddInPlace(VECTOR *a, VECTOR *b);
void Vec3_SubInPlace(VECTOR *a, VECTOR *b);
void Vec3_Zero(VECTOR *a);
void Math_LookAtMatrix(VECTOR *dir, VECTOR *up, MATRIX *m);
void Ai_StartRangePathLeg(Ship *ship, Handle *h, void *path, s32 *range, Attack *leg, s32 a, s32 b, MATRIX *m);
void Ai_FollowPath(Ship *ship);
s32 Ai_StartAttack(void *owner, Handle *h, s32 percent, s32 kind, s32 flags);
void Ai_EndAttack(Ship *ship);
void ApplyMatrixLV(MATRIX *m, VECTOR *in, VECTOR *out);
void Ship_LocalXZToWorldTrackNearest(Ship *ship, VECTOR *out, s32 x, s32 z, s32 a, s32 b, s32 c, s32 d);
u8 Ai_FlyToPointFast(Ship *ship, VECTOR *point, s32 speed, s32 a);
s32 Math_GetNormalizedDeltaY(VECTOR *a, VECTOR *b);
void Ship_GetHullPointToward(Ship *ship, VECTOR *from, VECTOR *out, s32 a, s32 b);
u16 Ai_ChooseNearestOrbitPoint(Ship *ship, Ship *target, VECTOR *out);
u16 Ai_ChooseNextOrbitPoint(Ship *ship, Ship *target, VECTOR *out, u16 cur);
void Math_NormalizeVector(VECTOR *in, VECTOR *out);

#define AI_RAND() (g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5))

void Ai_UpdateAttack(Ship *ai) {
    VECTOR v;
    VECTOR w;
    MATRIX m;
    Attack *atk;
    Attack *leg;
    Ship *target;
    ShipType *type;
    void *path;
    s32 range;
    s32 dist;
    s32 dist2;
    s32 r;
    s32 aligned;
    s32 i;
    s32 *rangeRef;
    VECTOR *dest;
    u8 ok;

    ai->flags100 |= 0x10;
    rangeRef = D_80115F0C;
    atk = &ai->atk;
    leg = atk;
    target = ai->atk.handle->ship;
    range = *rangeRef * 3;
    if (target == NULL) {
        Ai_EndAttack(ai);
        return;
    }
    switch (ai->atk.mode) {
    case 0:
        switch (ai->atk.step) {
        case 0:
            Ai_MoveShip(ai, 0);
            switch (atk->kind) {
            case 1:
                Ship_GetHardpointPosAnimated(target, atk->idx, &v);
                w = v;
                break;
            case 2:
                Ship_GetSubobjectWorldPos(target, atk->idx, &v);
                w = v;
                break;
            case 3:
                Ship_GetNodeWorldPos(target, atk->idx, &v);
                break;
            }
            dist = Ship_GetDistance(ai, target);
            if (ai->flagsFC & 0x100000) {
                if (dist < target->radius * 5) {
                    atk->step++;
                }
            } else {
                if (dist < target->radius) {
                    if (dist < 45000 || (atk->f77 != 0 && dist <= target->radius >> 1)
                        || (Ai_CanHitTarget(ai, target, &w, 0)
                            && Math_ApproxDistance3(w.vx - ai->pos.vx, w.vy - ai->pos.vy, w.vz - ai->pos.vz)
                                   < ai->radius * (30 << atk->f77))) {
                        atk->step++;
                    }
                }
            }
            if (atk->step == 0) {
                Ai_SteerTowards(ai, &v, 1, 0, 0);
                Ai_TryFireAtTarget(ai, range * 2, 0x50, target);
            }
            return;
        case 1:
            type = &g_ShipTypes[target->ext->typeIndex];
            Ai_MoveShip(ai, 0);
            Ai_FireAtTargetAnyRange(ai, target);
            if ((ai->flagsFC & 0x100000) || strcmp(type->name, D_8006C5A0) == 0) {
                Ai_StartAvoidance(ai, target, 0x708);
                Ai_ComputeAvoidPoint(ai, target, 0, 0x3A980, &ai->ext->avoid, target->radius << 10);
                atk->step = 3;
                return;
            }
            path = Path_FindAttackPathById(1);
            v.vx = -ai->rot.m[0][1];
            v.vy = -ai->rot.m[1][1];
            v.vz = -ai->rot.m[2][1];
            Vec3_Sub(&w, &ai->pos, &target->pos);
            Math_LookAtMatrix(&w, &v, &m);
            Ai_StartRangePathLeg(ai, atk->handle, path, rangeRef, leg, ai->radius << 6, atk->percent, &m);
            leg->legDone = 0;
            goto inc;
        case 2:
            Ai_FollowPath(ai);
            if (leg->legDone != 0) {
                atk->step = 4;
            }
            return;
        case 3:
            Ai_SteerTowards(ai, &ai->ext->avoid, 1, 0, 0);
            Ai_MoveShip(ai, 0);
            g_BearingDistance = 0;
            g_BearingYaw = 0;
            g_BearingPitch = 0;
            if (*(u32 *)((u8 *)ai + 0xFC) & 0x100000) {
                Ai_TryFireAtTarget(ai, range * 2, 0x50, target);
            }
            if (ai->flags100 & 4) {
                return;
            }
            goto inc;
        case 4:
            dist = Ai_StartAttack(ai->ext->owner, atk->handle, atk->percent, atk->f72, 0);
            if (dist == 0) {
                Ai_EndAttack(ai);
            }
            return;
        default:
            return;
        }
        break;
    case 1:
        switch (ai->atk.step) {
        case 0:
            if (atk->above) {
                v.vx = 0;
                if (AI_RAND() & 1) {
                    v.vy = -(range >> 2);
                } else {
                    v.vy = range >> 2;
                }
                if (AI_RAND() & 1) {
                    v.vz = range;
                } else {
                    v.vz = -range;
                }
                ApplyMatrixLV(&target->rot, &v, &leg->p);
                Vec3_AddInPlace(&leg->p, &target->pos);
            } else {
                Ship_LocalXZToWorldTrackNearest(target, &leg->p, range, range, 0xFFFF, 0, 0, 0);
            }
            goto inc;
        case 1:
            ok = Ai_FlyToPointFast(ai, &leg->p, 0x2EE0, 0);
        fly:
            if (!ok) {
                return;
            }
            goto inc;
        case 2:
            atk->above = __builtin_abs(Math_GetNormalizedDeltaY(&target->pos, &ai->pos)) >= 0x400;
            if (atk->above) {
                Ship_GetHullPointToward(target, &ai->pos, &leg->p, 0, 0);
            } else {
                atk->orbit = Ai_ChooseNearestOrbitPoint(ai, target, &leg->p);
            }
            Vec3_Add(&v, &leg->p, &target->pos);
            Vec3_SubInPlace(&v, &ai->pos);
            v.vx = (v.vx << 1) >> 2;
            v.vy = (v.vy << 1) >> 2;
            v.vz = (v.vz << 1) >> 2;
            Vec3_Add(&leg->q, &v, &ai->pos);
            atk->f73 = 0;
            ai->flags104 |= 0x2000000;
            ai->ext->f184 = 5000;
        timer:
            ai->ext->f186 = 500;
            goto inc;
        case 3:
            ok = Ai_FlyToPointFast(ai, &leg->q, 0x2EE0, 0);
            goto fly;
        case 4:
            Vec3_Add(&v, &leg->p, &target->pos);
            Ai_MoveShip(ai, 0);
            aligned = Ai_SteerTowards(ai, &v, 1, 0, 0);
            dist = Math_ApproxDistance3(v.vx - ai->pos.vx, v.vy - ai->pos.vy, v.vz - ai->pos.vz);
            if (Ai_CanHitTarget(ai, target, &w, 0)) {
                dist2 = Math_ApproxDistance3(ai->pos.vx - w.vx, ai->pos.vy - w.vy, ai->pos.vz - w.vz);
            } else {
                dist2 = 9999999;
            }
            if ((aligned == 0 || dist >= (target->radius * 7) >> 1) && dist2 >= target->radius) {
                return;
            }
            if (atk->above) {
                w.vx = ai->rot.m[0][2];
                w.vy = -ai->rot.m[1][2];
                w.vz = ai->rot.m[2][2];
                w.vx = (w.vx * target->radius) >> 8;
                w.vy = (w.vy * target->radius) >> 8;
                w.vz = (w.vz * target->radius) >> 8;
                Vec3_AddInPlace(&w, &ai->pos);
                Ship_GetHullPointToward(target, &w, &leg->p, 0, 0);
            } else {
                atk->orbit = Ai_ChooseNextOrbitPoint(ai, target, &v, atk->orbit);
                Vec3_Sub(&leg->q, &v, &target->pos);
                Ship_GetHullPointToward(target, &v, &leg->p, 0, 0);
            }
            ai->ext->f184 = 1500;
            goto timer;
        case 5:
            Vec3_Add(&v, &leg->p, &target->pos);
            Ai_MoveShip(ai, 0);
            Ai_SteerTowards(ai, &v, 1, 0, 0);
            g_BearingYaw = 0;
            g_BearingPitch = 0;
            Ai_TryFireAtTarget(ai, 9999999, 0x96, target);
            dist = Math_ApproxDistance3(v.vx - ai->pos.vx, v.vy - ai->pos.vy, v.vz - ai->pos.vz);
            if (Ai_CanHitTarget(ai, target, &w, 0)) {
                aligned = Math_ApproxDistance3(w.vx - ai->pos.vx, w.vy - ai->pos.vy, w.vz - ai->pos.vz);
            } else {
                aligned = 9999999;
            }
            if (dist >= target->radius && aligned >= target->radius) {
                return;
            }
            if (atk->above) {
                v.vx = ai->rot.m[0][2];
                v.vz = ai->rot.m[2][2];
                if (ai->rot.m[1][2] >= 0) {
                    v.vy = -0x800;
                } else {
                    v.vy = 0x800;
                }
            } else {
                Math_NormalizeVector(&leg->q, &v);
                v.vy = 0;
            }
            dist = range;
            leg->p.vx = (v.vx * dist) >> 12;
            leg->p.vy = (v.vy * dist) >> 12;
            leg->p.vz = (v.vz * dist) >> 12;
            goto inc;
        case 6:
            Vec3_Add(&v, &leg->p, &target->pos);
            if (!Ai_FlyToPointFast(ai, &v, 0x2EE0, 1)) {
                return;
            }
            if (atk->f73 != 0) {
                goto inc;
            }
            if (atk->above) {
                switch ((AI_RAND() & 0x7FFFFFFF) % 9) {
                case 0:
                case 2:
                    atk->f73 = 1;
                    Vec3_Zero(&v);
                    dist = range;
                    if (AI_RAND() & 1) {
                        AI_RAND();
                        v.vx = -dist;
                    }
                    if (AI_RAND() & 1) {
                        AI_RAND();
                        v.vz = -dist;
                    }
                    if (v.vx == 0 && v.vz == 0) {
                        v.vz = dist;
                    }
                    ApplyMatrixLV(&target->rot, &v, &leg->p);
                    leg->p.vy = ai->pos.vy - target->pos.vy;
                    return;
                case 1:
                    atk->f73 = 1;
                    v.vy = (ai->pos.vy - target->pos.vy) * 2;
                    leg->p = ai->pos;
                    leg->p.vy -= v.vy;
                    Vec3_SubInPlace(&leg->p, &target->pos);
                    return;
                }
                goto inc;
            }
            if ((AI_RAND() & 0x7FFFFFFF) % 3 != 0) {
                goto inc;
            }
            dist = (atk->orbit + 1) & 3;
            Ship_LocalXZToWorldTrackNearest(target, &leg->p, range * D_80115F18[dist * 2], range * D_80115F19[dist * 2],
                                            0xFFFF, 0, 0, 0);
            Vec3_SubInPlace(&leg->p, &target->pos);
            atk->f73 = 1;
            return;
        inc:
            atk->step++;
            return;
        case 7:
            ai->flags104 &= ~0x2000000;
            r = atk->f72 != 0;
            dist = Ai_StartAttack(ai->ext->owner, atk->handle, atk->percent, atk->f72, r << 1);
            if (dist == 0) {
                Ai_EndAttack(ai);
            }
            return;
        default:
            return;
        }
        break;
    default:
        return;
    }
}
