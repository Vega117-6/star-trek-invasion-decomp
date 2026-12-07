/** Ai_InitOrderQueue @ 0x800978BC (GAME.OVL) [confirmed]
 * Mem_Alloc(0x1F8) in ext+0x5C (14 slots of 0x24, byte +2 = 0 = free), clears ext+0x70 (count) and +0x72,
 * ext+0x74 = 0xFFFF, +0x76 = 0xFFFE, +0x78 = 0. Callers: Mission_SpawnShip, Mission_SpawnBackdropObject
 * (+Class9).
 */
#include "common.h"

typedef struct OrderQueueOwner {
    u8 pad0[0x5C];
    u8 *entries;
    u8 pad1[0x70 - 0x60];
    s16 head;
    s16 tail;
    s16 current;
    s16 previous;
    s16 count;
} OrderQueueOwner;

void *Mem_Alloc(s32 size);

void Ai_InitOrderQueue(OrderQueueOwner **owner) {
    s32 offset;
    s32 i;

    (*owner)->entries = Mem_Alloc(0x1F8);
    i = 0;
    offset = 0;
    do {
        i += 1;
        (*owner)->entries[offset + 2] = 0;
        offset += 0x24;
    } while (i < 0xE);
    (*owner)->head = 0;
    (*owner)->tail = 0;
    (*owner)->current = -1;
    (*owner)->previous = -2;
    (*owner)->count = 0;
}
