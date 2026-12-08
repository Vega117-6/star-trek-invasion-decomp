#include "common.h"
/** Borg_UpdateStateOutsideTubes @ 0x800D20C4 (GAME.OVL) [confirmed]
 * State 1 of Borg_UpdateLevel: while 8011de62 and 8011ddb2 are -1 it updates the node of tube 8011de08 and stays
 * at 1; ->3 if it enters tube 8011de08, ->6 if it enters only tube 8011dd58; arrival state of 800d25bc.
 */

extern s16 D_8011DE62[];
extern s16 D_8011DDB2;
extern s32 BorgTube_UpdatePlayerNode(void *node);
s32 Borg_UpdateStateOutsideTubes(void) {
    if (D_8011DE62[0] == -1 && D_8011DDB2 == -1) {
        BorgTube_UpdatePlayerNode(D_8011DE62 - 0x2D);
        return 1;
    }
    if (D_8011DE62[0] != -1) {
        BorgTube_UpdatePlayerNode(D_8011DE62 - 0x2D);
        return 3;
    }
    if (D_8011DDB2 != D_8011DE62[0]) {
        return 6;
    }
    return 1;
}
