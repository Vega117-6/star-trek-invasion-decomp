/** Ai_FindObstacle @ 0x80083784 (GAME.OVL) [confirmed]
 * Collects nearby ships (Ship_CollectNearbyWithDistance into 80059AD8), discards those without +0xFC&0x10000,
 * and returns the first one on course: small ones with Ai_CanHitTarget/dot<2000, capitals with
 * Ai_CheckCollisionCourse; writes the avoidance radius (Ai_GetAvoidRadius) and point. Uses Ai_TurnTowardTarget
 * to turn fighters toward nearby ships.
 */
#include "common.h"

typedef struct Entry {
    u8 *obj;
    s32 extra;
} Entry;

extern Entry D_80059AD8[];
s32 Ship_CollectNearbyWithDistance(u8 *, Entry *, s32);
void Vec3_Sub(s32 *, u8 *, u8 *);
void Math_NormalizeVector(s32 *, s32 *);
s32 Math_DotProduct(s32 *, s32 *);
s32 Ai_CanHitTarget(u8 *, u8 *, s32 *, s8 *);
s32 Ai_CheckCollisionCourse(u8 *, u8 *, s32, s32 *);
s32 Ai_GetAvoidRadius(u8 *, u8 *);
s32 Ai_TurnTowardTarget(u8 *, u8 *);
s32 Math_ApproxDistance3(s32, s32, s32);

u8 *Ai_FindObstacle(u8 *ship, s32 *outDist, s8 *outFlag, s32 *outPos) {
    s32 v[3];
    s32 w[3];
    s32 count;
    s32 i;
    s32 flags;
    s32 dot;
    s32 hit;
    s32 radius;
    s32 dist;
    u8 **e;
    u8 *obj;
    s32 extra;

    *outFlag = 0;
    i = Ship_CollectNearbyWithDistance(ship, D_80059AD8, 0);
    if (i != 0) {
    e = (u8 **)D_80059AD8;
    for (i--; i != -1; i--) {
        obj = *e;
        e++;
        extra = (s32)*e;
        e++;
        if (obj == *(u8 **)(*(u8 **)ship + 0x150)) {
            continue;
        }
        flags = *(s32 *)(obj + 0xFC);
        if (!(flags & 0x10000)) {
            continue;
        }
        if (flags & 0x100000) {
            if ((*(s32 *)(ship + 0x100) & 0x10) &&
                *(s32 *)(*(u8 **)ship + 0x134) == *(s32 *)(*(u8 **)obj + 0x50) &&
                *(u16 *)(ship + 0xC0) != 0x101) {
                continue;
            }
            Vec3_Sub(v, obj + 0x14, ship + 0x14);
            Math_NormalizeVector(v, v);
            w[0] = *(s16 *)(ship + 0x110);
            w[1] = *(s16 *)(ship + 0x116);
            w[2] = *(s16 *)(ship + 0x11C);
            dot = Math_DotProduct(v, w);
            hit = Ai_CanHitTarget(ship, obj, outPos, outFlag);
            if (hit == 0) {
                if (*(s32 *)(ship + 0xFC) & 0x100000) {
                    hit = Ai_CheckCollisionCourse(ship, obj, extra, outPos);
                    if (hit != 0) goto found;
                }
                if (*(s32 *)(ship + 0xFC) & 0x100000) {
                    continue;
                }
                if (dot < 0x7D0) {
                    continue;
                }
            }
        found:
            radius = Ai_GetAvoidRadius(ship, obj);
            if (hit == 0) {
                outPos[0] = *(s32 *)(obj + 0x14);
                outPos[1] = *(s32 *)(obj + 0x18);
                outPos[2] = *(s32 *)(obj + 0x1C);
            }
            if (((*(s32 *)(ship + 0x100) & 0x40) && *(u8 **)(ship + 0xD8) == obj) ||
                *(s8 *)(obj + 0xC) == 0x6C) {
                dist = Math_ApproxDistance3(*(s32 *)(ship + 0x14) - outPos[0],
                                            *(s32 *)(ship + 0x18) - outPos[1],
                                            *(s32 *)(ship + 0x1C) - outPos[2]);
                *outDist = dist;
                if (dist < radius) {
                    return obj;
                }
            } else {
                *outDist = radius;
                return obj;
            }
        } else {
            if (!(*(s32 *)(ship + 0xFC) & 0x100000)) {
                if (Ai_TurnTowardTarget(ship, obj) != 0) {
                    return 0;
                }
            }
        }
    }
    }
    return 0;
}
