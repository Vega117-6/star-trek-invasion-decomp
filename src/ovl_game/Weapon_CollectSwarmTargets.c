#include "common.h"
/** Weapon_CollectSwarmTargets @ 0x800FBB04 (GAME.OVL) [confirmed]
 * Read: list 1 (link +0x130), excludes param_4, alive +0x3C>0, +0xFC&0x2004 or +0x100&0x2000, side filter
 * param_3 (0/1/2), writes pairs (ship, sum of squares of (delta>>10)) into param_2; only caller
 * Weapon_SplitClusterMissile.
 */

typedef struct SwarmPos {
    s32 x;
    s32 y;
    s32 z;
} SwarmPos;

typedef struct SwarmEntry {
    void *obj;
    s32 distSq;
} SwarmEntry;

typedef struct SwarmObj {
    u8 pad0[0xC];
    s8 active;
    u8 padD[7];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0x1C];
    s32 health;
    u8 pad40[0xBC];
    u32 flags;
    u32 flags2;
    u8 pad104[0x2C];
    struct SwarmObj *next;
} SwarmObj;

extern SwarmObj *Obj_GetListHead(s32 list);

s32 Weapon_CollectSwarmTargets(SwarmPos *origin, SwarmEntry *out, s32 filter, SwarmObj *skip) {
    s32 count = 0;
    s32 d[3];
    SwarmObj *obj;

    for (obj = Obj_GetListHead(1); obj != 0; obj = obj->next) {
        if (obj == skip) continue;
        if (obj->active == 0) continue;
        if (obj->health <= 0) continue;
        if ((obj->flags & 0x2004) == 0 && (obj->flags2 & 0x2000) == 0) continue;
        if (!(filter == 0 || (filter == 1 && !(obj->flags & 0x4000)) || (filter == 2 && (obj->flags & 0x4000)))) continue;
        d[0] = (obj->x - origin->x) >> 10;
        d[1] = (obj->y - origin->y) >> 10;
        d[2] = (obj->z - origin->z) >> 10;
        out->obj = obj;
        count++;
        out->distSq = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
        out++;
    }
    return count;
}
