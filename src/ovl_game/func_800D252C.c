/** Borg_UpdateStateCoreBattle @ 0x800D252C (GAME.OVL) [confirmed]
 * State 5: if 8011de62==-1 (exited the tube) Borg_DetachAllParts, BorgTube_CloseDoor on door 8011de0c+0x38 with
 * flag 0x20 and ->2; if node<0x67 Borg_EndCoreBattle and ->4; otherwise stays at 5.
 */
#include "common.h"

extern u8 D_8011DE08[];
extern u8 *D_8011DE0C;
extern s16 D_8011DE62;

void BorgTube_UpdatePlayerNode(void *node);
void BorgTube_DeactivateAllElements(void *node);
void BorgTube_CloseDoor(void *door);
void Borg_EndCoreBattle(void);

s32 Borg_UpdateStateCoreBattle(void) {
    s16 state;

    BorgTube_UpdatePlayerNode(D_8011DE08);
    state = D_8011DE62;
    if (state == -1) {
        BorgTube_DeactivateAllElements(D_8011DE08);
        BorgTube_CloseDoor(D_8011DE0C + 0x38);
        *(s32 *)(D_8011DE0C + 0x38) |= 0x20;
        return 2;
    }
    if (state < 0x67) {
        Borg_EndCoreBattle();
        return 4;
    }
    return 5;
}
