#include "common.h"
/** Ai_UpdateStrafeTargetOrder @ 0x8007EAA0 (GAME.OVL) [confirmed]
 * Read: state machine on obj+0x65 (0 halves speed and points 12000 ahead, 1 turns, 2 Ai_FollowPath +
 * Ai_TryFireAtTarget(range 100000 from 80115F0C, 300), 3 Ai_FireAtTargetAnyRange, 4 new leg
 * Ai_StartRangePathLeg, 5 follows and counts passes (+0xBD, 5 passes), 6 replans, 7 Ai_FinishOrder). Repeated
 * attack passes on the order's target.
 */

struct Ai;
typedef struct Params { s32 rangeFar; s32 rangeNear; u16 leg; u16 pad; } Params;
typedef struct Order {
    u8 pad00[8];
    struct Slot *slot;
    u8 pad0C[4];
    s32 node;
} Order;
typedef struct Slot {
    u8 pad00[0x1C];
    struct Ai *target;
} Slot;
typedef struct Tbl { u8 pad[8]; Slot *slot; u8 pad0C[4]; s32 node; u8 pad14[0x10]; } Tbl;
typedef struct Q {
    u8 pad[0xD0];
    s16 m[1];
} Q;
typedef struct Obj {
    u8 pad00[0x5C];
    Tbl *orders;
    u8 index;
    u8 pad61[0x1B];
    Q *q;
} Obj;
typedef struct St {
    u8 pad00[0x10];
    u8 flags;
    u8 state;
    u8 timer;
    u8 pad13[0x15];
    s32 vec[3];
    u8 pad34[0x28];
    u32 stamp;
} St;
typedef struct Ai {
    Obj *obj;
    u8 pad04[0x10];
    s32 pos[3];
    u8 pad20[0x34];
    St st;
    u8 pad_[8];
    u8 idx2;
    u8 count;
    u8 padBE[0x4E];
    s16 matrix[2];
    s16 dx;
    u8 pad112[4];
    s16 dy;
    u8 pad118[4];
    s16 dz;
} Ai;

extern Params D_80115F0C[];
extern u32 D_80116148;

extern void Ai_HalveTargetSpeed(Ai *ai, St *s);
extern void Vec3_Zero(s32 *v);
extern void Math_AddScaledZAxis(s16 *m, s32 *v, s32 scale);
extern void Ai_MoveShip(Ai *ai, s32 n);
extern void Vec3_Add(s32 *out, s32 *a, s32 *b);
extern void Vec3_Sub(s32 *out, s32 *a, s32 *b);
extern s32 Ai_SteerTowards(Ai *ai, s32 *pos, s32 a, s32 b, s32 c);
extern void Ai_StartPathToRandomNode(Tbl *t);
extern s32 Math_DotProduct(s32 *a, s32 *b);
extern void Ai_FollowPath(Ai *ai);
extern void Ai_ComputeBearing(Ai *ai, s32 *pos, s32 n);
extern void Ai_TryFireAtTarget(Ai *ai, s32 a, s32 b, Ai *tgt);
extern s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
extern void Ai_FireAtTargetAnyRange(Ai *ai, Ai *tgt);
extern s32 Path_ResolveRandomNode(s32 n);
extern void Ai_StartRangePathLeg(Ai *ai, Slot *slot, s32 node, Params *p, St *s, s32 z, s32 leg, s16 *m);
extern s32 Obj_GetDistance(Ai *ai, Ai *tgt);
extern void Ai_FinishOrder(Ai *ai);

void Ai_UpdateStrafeTargetOrder(Ai *ai) {
    s32 a[3];
    s32 pad;
    s32 b[3];
    St *s;
    Tbl *o;
    Slot *slot;
    Params *p;
    s32 dist;
    s32 *v; s32 *vb;
    u8 *s5;
    u8 cnt;

    s = &ai->st;
    s5 = (u8 *)s;
    o = &ai->obj->orders[ai->obj->index];
    slot = o->slot;
    p = &D_80115F0C[ai->idx2];
    if (slot->target != 0) {
    switch (s->state) {
    case 0:
        Ai_HalveTargetSpeed(ai, s);
        v = s->vec;
        Vec3_Zero(v);
        Math_AddScaledZAxis(ai->obj->q->m, v, 0x2EE0);
        s->state++;
        break;
    case 1:
        s->state++;
        Ai_MoveShip(ai, 0);
        vb = b;
        Vec3_Add(vb, ai->pos, s->vec);
        if (Ai_SteerTowards(ai, vb, 1, 0, 0) != 0) {
            Ai_StartPathToRandomNode(o);
            a[0] = ai->obj->q->m[2];
            a[1] = ai->obj->q->m[5];
            a[2] = ai->obj->q->m[8];
            b[0] = ai->dx;
            b[1] = ai->dy;
            b[2] = ai->dz;
            if (Math_DotProduct(a, vb) < 0xBB8) {
                s->state = 0;
            } else {
                s->state = 2;
            }
        }
        break;
    case 2:
        Ai_FollowPath(ai);
        if ((s->flags & 0x10) == 0) {
            Ai_ComputeBearing(ai, slot->target->pos, 0);
            Ai_TryFireAtTarget(ai, p->rangeFar, 0x12C, slot->target);
            if (s->state >= 3) {
                Vec3_Sub(b, ai->pos, slot->target->pos);
                dist = Math_ApproxDistance3(b[0], b[1], b[2]);
                if (((p->rangeFar - p->rangeNear) >> 1) < dist) {
                    s->state = 6;
                    break;
                }
                s->stamp = D_80116148;
                break;
            }
        }
        break;
    case 3:
        if ((s->flags & 0x10) != 0) {
            s->state = 7;
            break;
        }
        Ai_MoveShip(ai, 0);
        if (Ai_SteerTowards(ai, slot->target->pos, 1, 0, 0) != 0) {
            Ai_FireAtTargetAnyRange(ai, slot->target);
        } else if (s->stamp + 5 >= D_80116148) {
            break;
        }
        s->state++;
        s5[0x69] = 0;
        break;
    case 4:
        Ai_StartRangePathLeg(ai, slot, Path_ResolveRandomNode(o->node), p, s, 0, p->leg, ai->matrix);
        break;
    case 5:
        Ai_FollowPath(ai);
        dist = Obj_GetDistance(ai, slot->target);
        if (dist <= p->rangeNear) {
            if (s->stamp == -1) {
                s->stamp = D_80116148;
            } else if (s->timer > 0x10) {
                if (s->stamp + 2 < D_80116148) {
                    s->state = 4;
                    cnt = s5[0x69];
                    s5[0x69] = cnt + 1;
                    if (cnt == 4) {
                        s->state = 3;
                    }
                }
            }
        } else {
            s->stamp = -1;
        }
        break;
    case 6:
    case 7:
        Ai_StartPathToRandomNode(o);
        break;
    }
    } else {
        Ai_FinishOrder(ai);
    }
}
