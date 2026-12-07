/** BorgTube_AnyNearbyNodeHasThirdExit @ 0x80104FD0 (GAME.OVL) [confirmed]
 * Returns 1 if one of the nodes in the list g80117144+0xa8 (count +0xf8) has bit 4 in the node flag (bit 4 =
 * third link, see CollectNearbyNodes); caller Ai_TryFireAtPlayer
 */
#include "common.h"

typedef struct Node { u16 flags; u8 pad[0x1A]; } Node;
typedef struct Tube { u8 pad[0xC]; Node *nodes; } Tube;
extern u8 *D_80117144;
s32 BorgTube_AnyNearbyNodeHasThirdExit(Tube *tube) {
    s32 unused[1]; u8 *st = D_80117144; s32 n = *(s32 *)(st + 0xF8); s32 i; s32 *p = (s32 *)(st + 0xA8);
    for (i = 0; i < n; i++) { Node *nd = tube->nodes + p[i]; if (nd->flags & 4) return 1; }
    return 0; }
