#include "common.h"
/** Ai_FindNearbyCapitalShip @ 0x80083D48 (GAME.OVL) [confirmed]
 * Ship_CollectNearbyWithDistance(ship, 80059AD8) and returns the first ship with +0xFC&0x100000 (capital,
 * ships.md §5.1). Sole caller Ai_StartEvade 800BFD18 (flee toward a large ally).
 */

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

s32 Ship_CollectNearbyWithDistance(s32 arg0, void **list, s32 flags);
extern void *D_80059AD8[];

void *Ai_FindNearbyCapitalShip(s32 arg0) {
    s32 i;
    void **entry;
    void *ship;

    i = Ship_CollectNearbyWithDistance(arg0, D_80059AD8, 0);
    if (i != 0) {
        entry = D_80059AD8;
        for (i--; i != -1; i--) {
            ship = *entry;
            entry += 2;
            if (FIELD(ship, s32, 0xFC) & 0x100000) {
                return ship;
            }
        }
    }
    return NULL;
}
