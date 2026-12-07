/** BorgTube_DeactivateElementsOutsideNodes @ 0x800D1E40 (GAME.OVL) [confirmed]
 * For each active slot (15) whose element has node +0x58 outside the passed list calls Borg_DetachPart(tube,
 * slot, 1); caller UpdateActiveElements.
 */
#include "common.h"

void BorgTube_DeactivateElement(void *, s32, s32);

void BorgTube_DeactivateElementsOutsideNodes(void *arg0, s32 *arg1, s32 arg2) {
    s32 unused[2];
    s32 k;
    s32 found;
    s32 *ids;
    s32 *element;
    s32 *node;
    s32 id;
    s32 i;

    i = 0;
    node = (s32 *)arg0;
    do {
        element = (s32 *)node[0x14 / 4];
        if (element != 0) {
            k = 0;
            found = 0;
            if (arg2 > 0) {
                id = element[0x58 / 4];
                ids = arg1;
                do {
                    if (id == *ids) {
                        found = 1;
                    }
                    k++;
                    ids++;
                } while (k < arg2);
            }
            if (found == 0) {
                BorgTube_DeactivateElement(arg0, i, 1);
            }
        }
        i++;
        node++;
    } while (i < 0xF);
}
