#include "common.h"
/** Weapon_SelectNearestHardpoints @ 0x8009550C (GAME.OVL) [confirmed]
 * Read: among the hardpoints of the ship type (+0x28, n +0x2C) whose flag matches param_3, sorts by distance
 * from obj+0xD8 (Ship_GetHardpointPosAnimated + Math_ApproxDistance3) and returns the mask of up to 4 nearest (1
 * if param_3&0x80000; count >>param_4, cap 4).
 */

typedef struct Hardpoint {
    u32 mask;
    u8 pad[0xC];
} Hardpoint;

typedef struct HpModel {
    u8 pad0[0x28];
    Hardpoint *points;
    u8 count;
} HpModel;

typedef struct HpOwner {
    u8 pad[0x14];
    s32 pos[3];
} HpOwner;

typedef struct HpShip {
    u8 pad[0xD8];
    HpOwner *owner;
} HpShip;

extern void Ship_GetHardpointPosAnimated(HpShip *ship, s32 index, s32 *out);
extern s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
extern void *memset_80042F00(void *dst, s32 value, u32 size);

u32 Weapon_SelectNearestHardpoints(HpShip *ship, HpModel *model, u32 mask, s32 shift) {
    s32 pos[4];
    s32 best[4];
    u8 bestIdx[4];
    s32 want;
    s32 matching;
    s32 i;
    s32 j;
    s32 k;
    u32 result;
    Hardpoint *hp;
    s32 dist;
    s32 *pb;
    u8 *pi;

    want = 4;
    if (mask & 0x80000) {
        want = 1;
    }
    hp = model->points;
    matching = 0;
    for (i = 0; i < model->count; i++, hp++) {
        if (hp->mask & mask) {
            s32 t;
            matching = t = matching + 1;
        }
    }
    j = matching >> shift;
    if (j != 0) {
        matching = j;
    }
    if (matching >= 5) {
        matching = 4;
    }
    hp = model->points;
    memset_80042F00(best, -1, matching * 4);
    result = 0;
    for (i = 0; i < model->count; i++, hp++) {
        if (hp->mask & mask) {
            Ship_GetHardpointPosAnimated(ship, i, pos);
            dist = Math_ApproxDistance3(ship->owner->pos[0] - pos[0], ship->owner->pos[1] - pos[1], ship->owner->pos[2] - pos[2]);
            pb = best;
            pi = bestIdx;
            for (k = 0; k < 4; k++, pb++, pi++) {
                if (*pb == -1) {
                    *pb = dist;
                    *pi = i;
                } else if (dist < *pb) {
                    if (k < 3) {
                        s32 *q = &best[3];
                        u8 *r = &bestIdx[3];
                        while (q != pb) {
                            *q = q[-1];
                            *r = r[-1];
                            q--;
                            r--;
                        }
                    }
                    *pb = dist;
                    *pi = i;
                    break;
                }
            }
        }
    }
    pb = best;
    pi = bestIdx;
    for (k = 0; k < want; k++, pb++, pi++) {
        if (*pb == -1) {
            break;
        }
        result |= 1 << *pi;
    }
    return result;
}
