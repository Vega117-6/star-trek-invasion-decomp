/** BorgTube_PushVisitedNode @ 0x800D5A50 (GAME.OVL) [confirmed]
 * Pushes param_4 into the exit list (counter *param_3++), marks node+6=1 (visited) and node+0x16=depth; caller
 * CollectNearbyNodes.
 */
#include "common.h"

typedef struct Node { u8 pad[6]; s16 visited; u8 pad2[0xE]; s16 tag; u8 pad3[4]; } Node;
typedef struct Tube { u8 pad[0xC]; Node *nodes; } Tube;
void BorgTube_PushVisitedNode(Tube *tube, s32 *stack, s32 *count, s32 node, s32 tag) {
    stack[*count] = node;
    *count = *count + 1;
    tube->nodes[node].visited = 1;
    tube->nodes[node].tag = tag;
}
