#include "common.h"
/** Ai_StartRangePathLeg @ 0x8007EED4 (GAME.OVL) [confirmed]
 * Allocates ext+0x7C (0xF4) if missing, Path_InitSegment on node param_3, node direction in ship coordinates,
 * point at distance param_6 (or range - current distance) from the target, Ai_StartPathFlight with flag 5.
 * Callers: Ai_UpdateAttack and Ai_UpdateStrafeTargetOrder.
 */

typedef struct Vec4 {
    s32 v[4];
} Vec4;

typedef struct ShipData {
    u8 pad0[0x2C];
    s32 forwardSpeed;
    u8 pad1[0x50 - 0x30];
    void *flight;
    u8 pad2[0x7C - 0x54];
    u8 *path;
} ShipData;

typedef struct Ship {
    ShipData *data;
    u8 pad0[0x14 - 4];
    Vec4 pos;
    u8 pad1[0x10C - 0x24];
    u8 matrix[1];
} Ship;

typedef struct Obj {
    u8 pad[0x1C];
    u8 *target;
} Obj;

s32 Mem_Alloc(s32);
void Path_InitSegment(u8 *, u8 *);
void Vec3_Sub(s32 *, u8 *, u8 *);
void ApplyTransposeMatrixLV(u8 *, s32 *, s32 *);
void ApplyMatrixLV(u8 *, s32 *, s32 *);
void Math_NormalizeVector(s32 *, s32 *);
s32 Math_ApproxDistance3(s32, s32, s32);
void Vec3_AddInPlace(s32 *, s32 *);
void Ship_AddForwardOffset(Ship *, s32 *, s32);
void Ai_StartPathFlight(void *, u8 *, s32, s32 *, s32 *, s32, u8 *, s32, s32);

void Ai_StartRangePathLeg(Ship *ship, Obj *obj, u8 *seg, s32 *range, u8 *state, s32 dist, s32 arg6) {
    s32 dir[3];
    Vec4 delta;
    s32 len;
    s32 *start;

    if (ship->data->path == 0) {
        ship->data->path = (u8 *)Mem_Alloc(0xF4);
    }
    Path_InitSegment(ship->data->path, seg);
    Vec3_Sub(dir, seg + 0x14, seg + 8);
    ApplyTransposeMatrixLV(ship->data->path + 0x70, dir, dir);
    ApplyMatrixLV(ship->matrix, dir, dir);
    Math_NormalizeVector(dir, dir);
    Vec3_Sub(delta.v, (u8 *)&ship->pos, obj->target + 0x14);
    if (dist == 0) {
        len = range[0] - Math_ApproxDistance3(delta.v[0], delta.v[1], delta.v[2]);
    } else {
        len = dist;
    }
    dir[0] = (dir[0] * len) >> 12;
    dir[1] = (dir[1] * len) >> 12;
    dir[2] = (dir[2] * len) >> 12;
    Vec3_AddInPlace(dir, ship->pos.v);
    delta = ship->pos;
    start = delta.v;
    Ship_AddForwardOffset(ship, start, ship->data->forwardSpeed >> 7);
    Ai_StartPathFlight(ship->data->flight, seg, 0, start, dir, 5, ship->matrix, arg6, range[1]);
    *(s32 *)(state + 0x5C) = -1;
}
