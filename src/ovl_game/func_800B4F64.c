/** Ship_FindNearestEnemy @ 0x800B4F64 (GAME.OVL) [confirmed]
 * Read: live ship with (+0xfc&0x14)==4, ext+0x168==0, opposite side (bit 0x4000), param_2 filter (0 all, 1 not
 * large, 2 large with 0x100000), minimum Ship_GetDistance.
 */
#include "common.h"

typedef struct ShipOwner {
    u8 pad00[0x168];
    s32 busy;
} ShipOwner;

typedef struct ShipObj {
    ShipOwner *owner;
    u8 pad04[8];
    s8 active;
    u8 pad0D[0xFC - 0xD];
    s32 flags;
    u8 pad100[0x130 - 0x100];
    struct ShipObj *next;
} ShipObj;

ShipObj *Obj_GetListHead(s32 kind);
s32 Ship_GetDistance(ShipObj *a, ShipObj *b);

ShipObj *Ship_FindNearestEnemy(ShipObj *self, s32 mode) {
    s32 bestDist;
    ShipObj *best;
    ShipObj *cur;
    s32 selfFlag;
    s32 flags;
    s32 dist;
    u32 bits;

    bestDist = 0x98967F;
    best = NULL;
    bits = self->flags & 0x4000;
    selfFlag = bits != 0;
    for (cur = Obj_GetListHead(1); cur != NULL; cur = cur->next) {
        if (cur->active == 0) {
            continue;
        }
        flags = cur->flags;
        if ((flags & 0x14) != 4) {
            continue;
        }
        if (cur->owner != NULL && cur->owner->busy != 0) {
            continue;
        }
        if (flags & 0x4000) {
            if (selfFlag) {
                continue;
            }
        } else if (!selfFlag) {
            continue;
        }
        if (mode == 0 || (mode == 1 && !(cur->flags & 0x100000)) || (mode == 2 && (cur->flags & 0x100000))) {
            dist = Ship_GetDistance(self, cur);
            if (dist < bestDist) {
                bestDist = dist;
                best = cur;
            }
        }
    }
    return best;
}
