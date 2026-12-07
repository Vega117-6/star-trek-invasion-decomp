/** Mission_CountGroupedObjects @ 0x80095D18 (GAME.OVL) [confirmed]
 * For each group (8011c2e0) counts the objects (8011c2dc, 8011c2d6 entries, step 0x24) whose byte +0x1b equals
 * the group index: total of objects with a group; sizes Mem_Alloc(n*4) in Mission_BuildGroupMemberLists.
 */
#include "common.h"

extern u16 D_8011C2D6;
extern u8 *D_8011C2DC;
extern u16 D_8011C2E0;

u16 Mission_CountGroupedObjects(void) {
    u16 count;
    u16 group;
    u8 *entry;
    u16 index;

    count = 0;
    for (group = 0; group < D_8011C2E0; group++) {
        index = 0;
        entry = D_8011C2DC;
        for (; index < D_8011C2D6; index++) {
            if (entry[0x1B] == group) {
                count++;
            }
            entry += 0x24;
        }
    }
    return count;
}
