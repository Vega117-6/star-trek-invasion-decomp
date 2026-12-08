#include "common.h"
/** Ship_FindVisibleAimPoint @ 0x800B58B4 (GAME.OVL) [confirmed]
 * Read: brings the point into the ship's local space, scans the parts of 8005c9b0+type*100 (+0x3c, node +0x144)
 * for the nearest unobstructed one (Collision_RaycastShip); caller Ai_FireBeamAtTarget.
 */

typedef struct V4 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} V4;

typedef struct Ship {
    u8 pad0[0xD];
    s8 shift;
    u8 pad0E[6];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xEC];
    u8 matrix[0x38];
    u8 *parts;
    u8 pad148[0x18];
    s16 type;
} Ship;

typedef struct AimEntry {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
    s16 part;
    s16 hidden;
} AimEntry;

typedef struct AimTable {
    u8 pad0[0x14];
    u8 *meshes;
    u8 pad18[0x1E];
    s16 count;
    u8 pad38[4];
    AimEntry *entries;
    u8 pad40[0x24];
} AimTable;

void ApplyMatrixLV(void *, void *, void *);
void ApplyTransposeMatrixLV(void *, void *, void *, s32);
s32 Collision_RaycastShip(void *, void *, void *, void *);
s32 Math_ApproxDistance3(s32, s32, s32);
void Math_NormalizeVector(void *, void *);
void Vec3_AddInPlace(void *, void *);
void Vec3_Sub(void *, void *, void *);
extern AimTable D_8005C9B0[];

s32 Ship_FindVisibleAimPoint(Ship *ship, s32 *target, s32 *out) {
    s32 sp10[3];
    V4 sp20;
    V4 sp30;
    V4 sp40;
    s32 sp50[3];
    s32 sp60[3];
    AimTable *table;
    u16 bestIdx;
    s32 mask;
    s32 bit;
    u8 retry;
    s32 best;
    s32 dist;
    s32 idx;
    s32 i;
    s32 sh;
    s32 raw;
    s32 s3;
    AimEntry *e;
    u8 *part;
    s32 *bone;

    raw = ship->shift;
    sp10[0] = target[0] - ship->x;
    sp10[1] = target[1] - ship->y;
    sp10[2] = target[2] - ship->z;
    sh = __builtin_abs(raw);
    ApplyTransposeMatrixLV(ship->matrix, sp10, sp10, raw);
    bestIdx = 0xFFFF;
    mask = 0;
    retry = 1;
    if (ship->shift >= 0) {
        sp10[0] = sp10[0] >> sh;
        sp10[1] = sp10[1] >> sh;
        sp10[2] = sp10[2] >> sh;
    } else {
        sp10[0] = sp10[0] << sh;
        sp10[1] = sp10[1] << sh;
        sp10[2] = sp10[2] << sh;
    }
    table = &D_8005C9B0[ship->type];
    while (retry != 0) {
        s3 = 0;
        retry = 0;
        best = 0x98967F;
        e = table->entries;
        {
            for (i = 0; i < table->count; e++, i++) {
                if (e->hidden == 0) {
                    bit = 1 << s3;
                    if (!(mask & bit)) {
                        sp60[0] = e->x;
                        sp60[1] = e->y;
                        sp60[2] = e->z;
                        idx = e->part;
                        bone = *(s32 **)(ship->parts + idx * 16 + 4);
                        if (bone == 0) {
                            u8 *p = D_8005C9B0[ship->type].meshes + idx * 0x3C;
                            sp20 = *(V4 *)(p + 8);
                        } else {
                            ApplyMatrixLV((u8 *)bone + 0x10, sp60, sp60);
                            sp20.x = bone[0xC];
                            sp20.y = bone[0xD];
                            sp20.z = bone[0xE];
                        }
                        sp20.x += sp60[0];
                        sp20.y += sp60[1];
                        sp20.z += sp60[2];
                        dist = Math_ApproxDistance3(sp10[0] - sp20.x, sp10[1] - sp20.y, sp10[2] - sp20.z);
                        if (dist < best) {
                            out[0] = sp20.x;
                            out[1] = sp20.y;
                            best = dist;
                            bestIdx = s3;
                            out[2] = sp20.z;
                        }
                    }
                    s3++;
                }
            }
        }
        if (best == 0x98967F) {
            return 0;
        }
        sp30 = *(V4 *)out;
        sp40 = *(V4 *)target;
        ApplyMatrixLV(ship->matrix, &sp30, &sp30);
        if (ship->shift >= 0) {
            sp30.x = sp30.x << sh;
            sp30.y = sp30.y << sh;
            sp30.z = sp30.z << sh;
        } else {
            sp30.x = sp30.x >> sh;
            sp30.y = sp30.y >> sh;
            sp30.z = sp30.z >> sh;
        }
        sp30.x = sp30.x + ship->x;
        sp30.y = sp30.y + ship->y;
        sp30.z = sp30.z + ship->z;
        Vec3_Sub(sp50, &sp30, &sp40);
        Math_NormalizeVector(sp50, sp50);
        sp50[0] = sp50[0] >> 5;
        sp50[1] = sp50[1] >> 5;
        sp50[2] = sp50[2] >> 5;
        Vec3_AddInPlace(sp50, &sp30);
        if (Collision_RaycastShip(sp50, &sp40, ship, &sp20) != 0) {
            mask |= 1 << bestIdx;
            retry = 1;
        }
    }
    ApplyMatrixLV(ship->matrix, out, out);
    if (ship->shift >= 0) {
        out[0] = out[0] << sh;
        out[1] = out[1] << sh;
        out[2] = out[2] << sh;
    } else {
        out[0] = out[0] >> sh;
        out[1] = out[1] >> sh;
        out[2] = out[2] >> sh;
    }
    return 1;
}
