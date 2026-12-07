/** Collision_RaycastShip @ 0x800BC564 (GAME.OVL) [confirmed]
 * Moves the segment to local coordinates (subtracts ship pos, scales by byte +0xd, ApplyTransposeMatrixLV with
 * +0x10c), intersects it with the box of half-axes 8005c9d4..d8 (stride 0x64 per ship) with
 * Math_SegmentIntersectsBox, then splits it into steps of g80116d8c calling Collision_SegmentVsShip(...,0,0) and
 * returns g8011d7b8..c0; callers Beam_HitTestObjects, Ai_CanHitTarget, Player_EnableLockMode,
 * Ship_FindVisibleAimPoint.
 */
#include "common.h"

typedef struct Ship {
    u8 pad0[0xD];
    s8 shift;
    u8 pad0E[6];
    s32 pos[3];
    u8 pad20[0xEC];
    s16 mat[9];
    u8 pad11E[0x42];
    s16 type;
} Ship;

typedef struct HullBox {
    s16 x;
    s16 y;
    s16 z;
    u8 pad[0x5E];
} HullBox;

extern HullBox D_8005C9D4[];
extern s32 D_80116D8C;
typedef struct Vec3 { s32 x, y, z; } Vec3;
extern Vec3 D_8011D7B8;

void ApplyTransposeMatrixLV(s16 *m, s32 *v, Vec3 *out);
s32 Collision_SegmentVsShip(s32 *a, s32 *b, Ship *ship, s32 c, s32 d);
s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
s32 Math_ClipSegmentToBox(s32 *a, s32 *b, s32 *box);

s32 Collision_RaycastShip(s32 *p0, s32 *p1, Ship *ship, Vec3 *out) {
    s32 box[3];
    s32 d[3];
    s32 step[3];
    s32 dist;
    s32 n;
    s32 i;
    s32 sh;

    p0[0] = p0[0] - ship->pos[0];
    p0[1] = p0[1] - ship->pos[1];
    p0[2] = p0[2] - ship->pos[2];
    p1[0] = p1[0] - ship->pos[0];
    p1[1] = p1[1] - ship->pos[1];
    p1[2] = p1[2] - ship->pos[2];
    sh = ship->shift;
    if (sh > 0) {
        p1[0] = p1[0] >> sh;
        p1[1] = p1[1] >> ship->shift;
        p1[2] = p1[2] >> ship->shift;
        p0[0] = p0[0] >> ship->shift;
        p0[1] = p0[1] >> ship->shift;
        p0[2] = p0[2] >> ship->shift;
    } else {
        sh = -sh;
        p1[0] = p1[0] << sh;
        p1[1] = p1[1] << sh;
        p1[2] = p1[2] << sh;
        p0[0] = p0[0] << sh;
        p0[1] = p0[1] << sh;
        p0[2] = p0[2] << sh;
    }
    ApplyTransposeMatrixLV(ship->mat, p0, p0);
    ApplyTransposeMatrixLV(ship->mat, p1, p1);
    box[0] = D_8005C9D4[ship->type].x;
    box[1] = D_8005C9D4[ship->type].y;
    box[2] = D_8005C9D4[ship->type].z;
    if (Math_ClipSegmentToBox(p1, p0, box) == 0) {
        return 0;
    }
    d[0] = p1[0] - p0[0];
    d[1] = p1[1] - p0[1];
    d[2] = p1[2] - p0[2];
    dist = Math_ApproxDistance3(d[0], d[1], d[2]);
    if (D_80116D8C < dist) {
        n = dist / D_80116D8C;
    } else {
        n = 1;
    }
    step[0] = d[0] / n;
    step[1] = d[1] / n;
    step[2] = d[2] / n;
    p1[0] = p0[0] + step[0];
    p1[1] = p0[1] + step[1];
    p1[2] = p0[2] + step[2];
    for (i = 0; i < n; i++) {
        if (Collision_SegmentVsShip(p1, p0, ship, 0, 0) != 0) {
            out->x = D_8011D7B8.x;
            out->y = D_8011D7B8.y;
            out->z = D_8011D7B8.z;
            return 1;
        }
        p1[0] = p1[0] + step[0];
        p1[1] = p1[1] + step[1];
        p1[2] = p1[2] + step[2];
        p0[0] = p0[0] + step[0];
        p0[1] = p0[1] + step[1];
        p0[2] = p0[2] + step[2];
    }
    return 0;
}
