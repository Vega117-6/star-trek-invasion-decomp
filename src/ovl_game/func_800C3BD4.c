/** PauseMenu_ToggleObjectivesPanel @ 0x800C3BD4 (GAME.OVL) [confirmed]
 * Read: if key 0x4000 is pressed plays sound 10 and toggles 0x8011D8E6; called by PauseMenu_DrawObjectives.
 */
#include "common.h"

extern void Snd_Play(s32, s32);
extern void *D_8011D8C0;
extern u16 D_8011D8E6[];

void PauseMenu_ToggleObjectivesPanel(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        if (((s32 *)D_8011D8C0)[2] & 0x4000) {
            Snd_Play(0xA, 0xF);
            D_8011D8E6[0] ^= 1;
        }
    }
}
