/** Borg_UpdateStateExitTubeStart @ 0x800D28E8 (GAME.OVL) [confirmed]
 * State 8 on tube 8011dd58: if 8011ddb2==-1 deactivates the elements and returns to 2; at node 4 calls
 * Borg_EndCoreBattle 80109948, BorgTube_CloseDoor(8011dd5c) and ->7.
 */
#include "common.h"

extern void BorgTube_UpdatePlayerNode(void *);
extern void BorgTube_DeactivateAllElements(void *);
extern void Borg_EndCoreBattle(void);
extern void BorgTube_CloseDoor(s32);
extern s32 D_8011DD58[];
extern s32 D_8011DD5C;
extern s16 D_8011DDB2;

s32 Borg_UpdateStateExitTubeStart(void) {
    s32 state;

    BorgTube_UpdatePlayerNode(D_8011DD58);
    state = D_8011DDB2;
    if (state == -1) {
        BorgTube_DeactivateAllElements(D_8011DD58);
        return 2;
    }
    if (state == 4) {
        Borg_EndCoreBattle();
        BorgTube_CloseDoor(D_8011DD5C);
        return 7;
    }
    return 8;
}
