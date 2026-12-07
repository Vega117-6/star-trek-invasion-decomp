/** BorgTube_GetNodeDoorFlags @ 0x800D50F8 (GAME.OVL) [confirmed]
 * Returns the first word of the door at tube+4 + byte(node+2)*0x38; caller Borg_DrawInterior.
 */
#include "common.h"

typedef struct BorgTubeLink {
    u8 unk00;
    u8 unk01;
    u8 nodeIndex;
    u8 unk03;
    s32 unk04[6];
} BorgTubeLink;

typedef struct BorgTubeNode {
    s32 flags;
    s32 unk04[13];
} BorgTubeNode;

typedef struct BorgTube {
    s32 unk00;
    BorgTubeNode *nodes;
    s32 unk08;
    BorgTubeLink *links;
} BorgTube;

s32 BorgTube_GetNodeDoorFlags(BorgTube *tube, s32 linkIndex) {
    u8 nodeIndex = tube->links[linkIndex].nodeIndex;
    return tube->nodes[nodeIndex].flags;
}
