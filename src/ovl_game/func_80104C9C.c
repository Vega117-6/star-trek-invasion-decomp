/** Obj_TestPartFaceDistance @ 0x80104C9C (GAME.OVL) [confirmed]
 * Face center (average of 3 or 4 short vertices), Model_NodeToWorld, Math_ApproxDistance3 from point param_8; if
 * smaller than the minimum *param_7 (initially -1) saves distance, world center and face index; only caller
 * Obj_FindNearestPartFace.
 */
#include "common.h"

typedef struct SVec {
    s16 x, y, z;
} SVec;
typedef struct Vec4 {
    s32 x, y, z, w;
} Vec4;
typedef struct Bytes8 {
    u8 b[8];
} Bytes8;

extern void Model_NodeToWorld(void *model, s32 *in, s32 node, Vec4 *out);
extern s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);

s32 Obj_TestPartFaceDistance(SVec *a, SVec *b, SVec *c, SVec *d, void **model, s32 node,
                             s32 *best, s32 *ref, Vec4 *outPos, Bytes8 *src, Bytes8 *dst,
                             s32 val, s32 *outVal) {
    s32 center[3];
    Vec4 world;
    s32 dist;

    if (d == 0) {
        center[0] = (a->x + b->x + c->x) / 3;
        center[1] = (a->y + b->y + c->y) / 3;
        center[2] = (a->z + b->z + c->z) / 3;
    } else {
        center[0] = (a->x + b->x + c->x + d->x) >> 2;
        center[1] = (a->y + b->y + c->y + d->y) >> 2;
        center[2] = (a->z + b->z + c->z + d->z) >> 2;
    }
    Model_NodeToWorld(*model, center, node, &world);
    dist = Math_ApproxDistance3(world.x - ref[0], world.y - ref[1], world.z - ref[2]);
    if (*best == -1 || dist < *best) {
        *best = dist;
        *outPos = world;
        *dst = *src;
        *outVal = val;
        return dist;
    }
    return 0;
}
