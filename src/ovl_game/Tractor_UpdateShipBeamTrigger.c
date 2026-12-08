#include "common.h"
/** Tractor_UpdateShipBeamTrigger @ 0x8008BABC (GAME.OVL) [confirmed]
 * Called by Player_Update: target from ext+0xB0 (Mission_IsObjectRef/Mission_CollectRefAlive), not hidden
 * (+0xfc&0x10), within ext+0xB4 (Ship_GetDistance): ext+0xBA=1, Tractor_ReleasePlayerHoldOn and
 * Tractor_CreateShipLink with the distance.
 */

struct Link {
    u8 pad0[0xC];
    s8 f0C;
    u8 pad0D[0xFC - 0xD];
    s32 flags;
};
struct Target {
    u8 pad0[0x1C];
    struct Link *link;
};
struct Beam {
    u8 pad0[0xB0];
    void *ref;
    s32 range;
    u8 padB8[2];
    s16 fBA;
};
struct Tractor {
    struct Beam *beam;
};

extern struct Target *D_80059AD8[];

s32 Mission_CollectRefAlive(void *, void *);
s32 Mission_IsObjectRef(void *);
s32 Ship_GetDistance(void *, void *);
void Tractor_CreateShipLink(void *, void *, s32);
void Tractor_ReleasePlayerHoldOn(void *);

void Tractor_UpdateShipBeamTrigger(struct Tractor *arg0) {
    struct Target *target;
    struct Link *link;
    struct Link *found;
    struct Target **p;
    s32 dist;
    s32 count;
    s32 i;

    found = 0;
    dist = 0;
    if (Mission_IsObjectRef(arg0->beam->ref) != 0) {
        target = arg0->beam->ref;
        link = target->link;
        if (link != 0 && link->f0C != 0 && !(link->flags & 0x10)) {
            dist = Ship_GetDistance(arg0, link);
            if (dist < arg0->beam->range) {
                found = target->link;
            }
        }
    } else {
        count = Mission_CollectRefAlive(arg0->beam->ref, D_80059AD8);
        p = D_80059AD8;
        i = 0;
        if (dist < count) {
            do {
                target = *p;
                link = target->link;
                p++;
                if (!(link->flags & 0x10)) {
                    dist = Ship_GetDistance(arg0, link);
                    if (dist < arg0->beam->range) {
                        found = target->link;
                        break;
                    }
                }
                } while (++i < count);
        }
    }
    if (found != 0) {
        arg0->beam->fBA = 1;
        Tractor_ReleasePlayerHoldOn(found);
        Tractor_CreateShipLink(arg0, found, dist);
    }
}
