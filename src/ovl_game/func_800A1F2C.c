/** Script_Cmd_EndCutscene @ 0x800A1F2C (GAME.OVL) [confirmed]
 * Command 28: only if there is a cutscene; 0 = with a non-empty queue sets 8011C544 (cuts the shot, raises
 * CameraReached, starts the next), otherwise Cutscene_Abort; 2 = Cutscene_Abort; other = nothing. In the files
 * 98 of 148 are inside triggers 0x28 (useless: the skip has already aborted).
 */
#include "common.h"

extern s16 D_8011C36C;
extern s16 D_8011C36E;
extern s16 D_8011C544;
void Cutscene_Abort(void);
s32 Script_Cmd_EndCutscene(void *ctx, s32 *args) {
    s32 mode = *args;
    if (D_8011C36C != 0) {
        if (mode == 0) {
            if (D_8011C36E != 0) {
                D_8011C544 = 1;
            } else {
                Cutscene_Abort();
            }
        } else if (mode == 2) {
            Cutscene_Abort();
        }
    }
    return 1;
}
