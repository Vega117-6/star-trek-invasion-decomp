#include "common.h"
/** Mission_FindNodeRecord @ 0x80095BD0 (GAME.OVL) [confirmed]
 * From the node type byte (0 objects 8011c2dc step 0x24, 1 groups 8011c2e4 step 0x14, 2 composites 8011c288 step
 * 0xc) finds the record whose u16 +0 (node index) points to the node; 0 if null/absent. Callers:
 * Mission_ResolveNodes, Script_BuildProximityWatches, Script_CmdSetNodeTriggerEnabled.
 */

extern u16 D_8011C284;
extern u16 *D_8011C288;
extern u8 *D_8011C29C;
extern u16 D_8011C2D6;
extern u16 *D_8011C2DC;
extern u16 D_8011C2E0;
extern u16 *D_8011C2E4;

u16 *Mission_FindNodeRecord(u8 *arg0) {
    u16 *found = NULL;
    u16 i;
    u16 *rec;
    u16 count;

    if (arg0 != NULL) {
        switch (*arg0) {
        case 0:
            count = D_8011C2D6;
            rec = D_8011C2DC;
            for (i = 0; i < count; i++) {
                if (D_8011C29C + rec[0] * 8 == arg0) {
                    found = rec;
                    break;
                }
                rec = (u16 *)((u8 *)rec + 0x24);
            }
            break;
        case 1:
            count = D_8011C2E0;
            rec = D_8011C2E4;
            for (i = 0; i < count; i++) {
                if (D_8011C29C + rec[0] * 8 == arg0) {
                    found = rec;
                    break;
                }
                rec = (u16 *)((u8 *)rec + 0x14);
            }
            break;
        case 2:
            count = D_8011C284;
            rec = D_8011C288;
            for (i = 0; i < count; i++) {
                if (D_8011C29C + rec[0] * 8 == arg0) {
                    found = rec;
                    break;
                }
                rec = (u16 *)((u8 *)rec + 0xC);
            }
            break;
        }
    }
    return found;
}
