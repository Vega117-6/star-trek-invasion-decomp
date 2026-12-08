#include "common.h"
/** Borg_UpdateStateAfterEntryTube @ 0x800D2030 (GAME.OVL) [confirmed]
 * State 2 of Borg_UpdateLevel (reached from 800d252c when the player leaves tube 8011de08): 800d1f9c, 1 in 31
 * Borg_QueueRandomVoiceLine, updates the player's node; ->5 if it re-enters tube 8011de08 (8011de62!=-1), ->8 if
 * it enters tube 8011dd58 (8011ddb2!=-1).
 */

extern u8 D_8011DD58[];
extern u8 D_8011DE08[];
extern s16 D_8011DDB2;
extern s16 D_8011DE62;

void Borg_FlipShipAndRequestMovie(void);
void Borg_QueueRandomVoiceLine(void);
void BorgTube_UpdatePlayerNode(void *node);
s32 Math_RandRange(s32 min, s32 max);

s32 Borg_UpdateStateAfterEntryTube(void) {
    s16 state;

    Borg_FlipShipAndRequestMovie();
    if (Math_RandRange(0, 0x1E) == 0) {
        Borg_QueueRandomVoiceLine();
    }
    BorgTube_UpdatePlayerNode(D_8011DE08);
    state = D_8011DE62;
    if (state != -1) {
        return 5;
    }
    BorgTube_UpdatePlayerNode(D_8011DD58);
    if (D_8011DDB2 != state) {
        return 8;
    }
    return 2;
}
