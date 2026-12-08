#include "common.h"
/** Mission_FreeDynamicEntities @ 0x8011200C (GAME.OVL) [confirmed]
 * From Game_Main at shutdown: scans the 40 pointers of 0x8011fce8 (AiGroup member slots, filled by
 * AiGroup_Create/AiGroup_AllocMemberSlots/Boss_LaunchParasites) and Mem_Free those that Mission_IsObjectRef says
 * are not in the static table 0x8011c310.
 */

void Mem_Free(void *p);
s32 Mission_IsObjectRef(void *p);
extern void *D_8011FCE8[];

void Mission_FreeDynamicEntities(void) {
    u16 i;
    void *p;

    for (i = 0; i < 40; i++) {
        p = D_8011FCE8[i];
        if (p != 0 && Mission_IsObjectRef(p) == 0) {
            Mem_Free(p);
        }
    }
}
