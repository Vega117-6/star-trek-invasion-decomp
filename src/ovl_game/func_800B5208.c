/** Mission_PickGroupMemberInRange @ 0x800B5208 (GAME.OVL) [confirmed]
 * (group, reference ship, radius): members (+9 count, +0xc first index in 0x80115f94) with active ship,
 * Ship_GetDistance < radius and +0xfc&0x10==0 (not hidden) go to 0x80059ad8; returns one at random
 * (Math_RandRange), 0 if none.
 */
#include "common.h"

struct Group {
    u8 pad0[9];
    u8 count;
    u8 padA[2];
    s32 firstIndex;
};

struct Ship {
    u8 pad0[0xC];
    s8 active;
    u8 padD[0x1C - 0xD];
    struct Ship *target;
    u8 pad20[0xFC - 0x20];
    u32 flags;
};

extern struct Ship *D_80059AD8[];
extern struct Ship **D_80115F94;

extern s32 Ship_GetDistance(void *a, void *b);
extern s32 Math_RandRange(s32 lo, s32 hi);

struct Ship *Mission_PickGroupMemberInRange(struct Group *group, void *from, s32 range) {
    struct Ship *result;
    s32 found;
    s32 i;
    struct Ship **out;
    struct Ship *ship;

    result = 0;
    if (group->count != 0) {
        found = 0;
        out = D_80059AD8;
        for (i = 0; i < group->count; i++) {
            ship = D_80115F94[group->firstIndex + i];
            if (ship->target != 0 && ship->target->active != 0
                && Ship_GetDistance(from, ship->target) < range
                && !(ship->target->flags & 0x10)) {
                *out = ship;
                out++;
                found++;
            }
        }
        if (found != 0) {
            result = D_80059AD8[Math_RandRange(0, found - 1)];
        }
    }
    return result;
}
