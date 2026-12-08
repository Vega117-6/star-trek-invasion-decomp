#include "common.h"
/** BorgTube_UpdateActiveElements @ 0x800D1EFC (GAME.OVL) [confirmed]
 * Called by Borg_UpdateLevel: if param_3==-1 deactivates everything; if the player's node changes collects
 * nearby nodes (depth 2, g80117144+0xa8/+0xf8) and calls Deactivate/Activate.
 */

typedef struct BorgTubeState {
    u8 pad0[0xA8];
    u8 nodes[0x50];
    s32 count;
} BorgTubeState;

extern BorgTubeState *D_80117144;
void BorgTube_DeactivateElementsOutsideNodes(void *ctx, void *nodes, s32 count);
void BorgTube_CollectNearbyNodes(void *ctx, void *a, void *b, s32 c);
void BorgTube_ActivateElementsInNodes(void *ctx, void *nodes, s32 count);

void BorgTube_UpdateActiveElements(void *ctx, s32 prev, s32 next) {
    if (next == -1) {
        BorgTube_DeactivateElementsOutsideNodes(ctx, D_80117144->nodes, 0);
    } else if (next != prev) {
        BorgTube_CollectNearbyNodes(ctx, D_80117144->nodes, &D_80117144->count, 2);
        BorgTube_DeactivateElementsOutsideNodes(ctx, D_80117144->nodes, D_80117144->count);
        BorgTube_ActivateElementsInNodes(ctx, D_80117144->nodes, D_80117144->count);
    }
}
