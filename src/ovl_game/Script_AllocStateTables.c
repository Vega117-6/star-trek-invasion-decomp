#include "common.h"
/** Script_AllocStateTables @ 0x8009EE64 (GAME.OVL) [confirmed]
 * Called by Mission_LoadData: allocates 80116134 (nodes 8011c292 x4: pointer to the node's owner, read by
 * ApplyToTarget/AiGroup_Create), 80116138 (section 9 functions 8011c2f0 x8) and 8011613c (section 12 8011c2e8
 * x8) with Script_AllocTable 8009eee8; returns the total bytes.
 */

s32 Script_AllocTable(void *, u16, s32);
extern u8 D_80116134[];
extern u8 D_80116138[];
extern u8 D_8011613C[];
extern u16 D_8011C292;
extern u16 D_8011C2E8;
extern u16 D_8011C2F0;
s32 Script_AllocStateTables(void) {
    s32 sum;
    u16 b = D_8011C2F0;
    u16 c = D_8011C2E8;
    u16 a = D_8011C292;

    sum = Script_AllocTable(D_80116134, a, 4) + Script_AllocTable(D_80116138, b, 8);
    sum = sum + Script_AllocTable(D_8011613C, c, 8);
    return sum;
}
