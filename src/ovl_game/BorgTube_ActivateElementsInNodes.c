#include "common.h"
/** BorgTube_ActivateElementsInNodes @ 0x800D1D28 (GAME.OVL) [confirmed]
 * For each node in the list scans the element list (node+0x18, next +0x6c) and calls ActivateElement for those
 * without flag 0x40 (or of type 0x800) not already in the 15 slots.
 */

typedef struct BorgTubeElement {
    s32 type;
    u8 pad04[0x48 - 0x04];
    s32 flags48;
    u8 pad4C[0x6C - 0x4C];
    struct BorgTubeElement *next;
} BorgTubeElement;

typedef struct BorgTubeNode {
    u8 pad00[0x18];
    BorgTubeElement *firstElement;
} BorgTubeNode;

typedef struct BorgTube {
    u8 pad00[0x0C];
    BorgTubeNode *nodes;
    u8 pad10[0x14 - 0x10];
    BorgTubeElement *activeElements[15];
} BorgTube;

extern void BorgTube_ActivateElement(BorgTube *tube, BorgTubeElement *element);

void BorgTube_ActivateElementsInNodes(BorgTube *tube, s32 *nodeIndices, s32 count) {
    s32 i;
    s32 slot;
    s32 shouldActivate;
    s32 dummy;
    BorgTubeElement *element;
    s32 expectedType;
    s32 activeFlag;

    i = 0;
    if (i < count) {
        expectedType = 0x800;
        activeFlag = 1;
        do {
            {
                BorgTubeNode *node = tube->nodes;
                node += nodeIndices[i];
                element = node->firstElement;
            }
            if (element != NULL) {
                do {
                    shouldActivate = 0;
                    if (!(element->flags48 & 0x40) || element->type == expectedType) {
                        shouldActivate = 1;
                        for (slot = 0; slot < 15; slot++) {
                            if (element == tube->activeElements[slot]) {
                                shouldActivate = 0;
                            }
                        }
                    }
                    if (shouldActivate == activeFlag) {
                        BorgTube_ActivateElement(tube, element);
                    }
                    element = element->next;
                } while (element != NULL);
            }
            i++;
        } while (i < count);
    }
}
