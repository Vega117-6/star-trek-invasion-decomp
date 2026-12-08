#include "common.h"
/** Ai_StartPathToRandomNode @ 0x8007E68C (GAME.OVL) [confirmed]
 * Point 3000 ahead of the ship (Ship_AddForwardOffset), random node with Path_ResolveRandomNode(slot+0xC),
 * target position slot+8 (obj+0x14, or +8 if it has no obj), then Ai_StartPathFlight with parameters from
 * 80115F10/14 indexed by obj+0xBC.
 */

typedef struct PathEntry {
    s32 unk0;
    s32 unk4;
    u16 unk8;
} PathEntry;

typedef struct PathOrder {
    s32 unk00;
    s32 *owner;
    s32 *target;
    s32 nodeIndex;
} PathOrder;

typedef struct Vec4 {
    s32 w[4];
} Vec4;

extern PathEntry D_80115F0C[];
extern s32 Path_ResolveRandomNode(s32);
extern void Ship_AddForwardOffset(void *, void *, s32);
extern void Ai_StartPathFlight(void *, s32, void *, void *, void *, s32, s32, s32, s32);

void Ai_StartPathToRandomNode(void *arg0) {
    PathOrder *order = arg0;
    s32 *owner = order->owner;
    s32 *obj = (s32 *)owner[7];
    s32 *target = order->target;
    s32 *alt;
    PathEntry *entry;
    Vec4 vecA;
    Vec4 vecB;
    s32 node;

    entry = &D_80115F0C[((u8 *)obj)[0xBC]];
    vecA = *(Vec4 *)&obj[5];
    alt = (s32 *)target[7];
    if (alt != NULL) {
        vecB = *(Vec4 *)&alt[5];
    } else {
        vecB = *(Vec4 *)&target[2];
    }
    Ship_AddForwardOffset(obj, &vecA, 0xBB8);
    ((s32 *)(*obj))[36] = 0;
    node = Path_ResolveRandomNode(order->nodeIndex);
    Ai_StartPathFlight(owner, node, target, &vecA, &vecB, 0, 0, entry->unk8, entry->unk4);
}
