#include "common.h"
/** Path_GetChainLength @ 0x8009378C (GAME.OVL) [confirmed]
 * Follows Path_FindLinkedNode from node param_1, adding length 80058cb4[index*0xf4+0xf0] to *param_3 and
 * counting nodes in *param_2; only caller Cutscene_Start 8009b6b8.
 */

typedef struct PathNode {
    u8 pad00[4];
    u16 linkId;              /* 0x04 */
} PathNode;

typedef struct PathSegment {
    u8 pad00[0xF0];
    s32 length;              /* 0xF0 */
} PathSegment;

void *Path_FindLinkedNode(PathNode *, u16, s32);
s32 Path_GetNodeIndex(PathNode *);
extern void *D_80058CB4;

void Path_GetChainLength(PathNode *node, s32 *nodeCount, s32 *totalLength) {
    s32 index;

    *totalLength = 0;
    *nodeCount = 0;
    if (node != NULL) {
        do {
            index = (u16)Path_GetNodeIndex(node);
            {
                u8 *segment = (u8 *)D_80058CB4 + index * 0xF4;
                *totalLength += *(s32 *)(segment + 0xF0);
            }
            *nodeCount += 1;
            node = Path_FindLinkedNode(node, node->linkId, 0);
        } while (node != NULL);
    }
}
