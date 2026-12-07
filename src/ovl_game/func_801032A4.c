/** BorgTube_UpdateElementNode @ 0x801032A4 (GAME.OVL) [confirmed]
 * If the element leaves the box of the current node (Model_IsPointInNodeBox) it tries the linked nodes (node
 * byte +2 +3 and +4 if flag 4) and does Unlink then Link; only caller UpdateSphere.
 */
#include "common.h"

/* If the point leaves the node's box, moves the element to the first linked node that contains it */
typedef struct BorgTubeEntry {
    u16 flags;
    u8 neighbor[3];
    u8 unused[23];
} BorgTubeEntry;

typedef struct BorgTubeNode {
    u8 unused[0xC];
    BorgTubeEntry *entries;
} BorgTubeNode;

typedef struct BorgTube {
    u8 unused[0x54];
    BorgTubeNode *node;
} BorgTube;

typedef struct BorgElement {
    u8 unused[0x58];
    s32 nodeIndex;
} BorgElement;

s32 Model_IsPointInNodeBox(s32, s32, void *);
s32 BorgTube_LinkElement(BorgTubeNode *, s32, BorgElement *, s32);
s32 BorgTube_UnlinkElement(BorgTubeNode *, BorgElement *);

void BorgTube_UpdateElementNode(BorgTube *tube, BorgElement *element, s32 point) {
    s32 target;
    BorgTubeNode *node;
    BorgTubeEntry *entry;
    void *box;

    if (Model_IsPointInNodeBox(point, element->nodeIndex, box = (u8 *) tube + 0x14) == 0) {
        target = -1;
        node = tube->node;
        entry = &node->entries[element->nodeIndex];
        if (Model_IsPointInNodeBox(point, entry->neighbor[0], box) != 0) {
            target = entry->neighbor[0];
        }
        if (Model_IsPointInNodeBox(point, entry->neighbor[1], box) != 0) {
            target = entry->neighbor[1];
        }
        if (entry->flags & 4) {
            if (Model_IsPointInNodeBox(point, entry->neighbor[2], box) != 0) {
                target = entry->neighbor[2];
            }
        }
        if (target != -1) {
            BorgTube_UnlinkElement(node, element);
            BorgTube_LinkElement(node, target, element, 0);
        }
    }
}
