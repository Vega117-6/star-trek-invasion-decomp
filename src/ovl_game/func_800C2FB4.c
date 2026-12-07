/** PauseMenu_DrawObjectives @ 0x800C2FB4 (GAME.OVL) [confirmed]
 * Called by Game_PauseMenu; draws 'MISSION OBJECTIVES' and DAT_80058e10 lines of text from g8011d938 (step
 * 0x30).
 */
#include "common.h"

extern void Text_SetColor(s32);
extern void Text_DrawCentered(s32, s32);
extern void Text_Draw(void *, s32, s32);
extern void PauseMenu_ToggleObjectivesPanel(s32, s32);
extern s32 D_8004F888;
extern s32 D_8011D8B8;
extern s16 D_8011D8EE;
extern s16 D_8011D8F2;
extern s16 D_80058E10;
typedef struct { u8 text[0x30]; } Objective;
extern Objective D_8011D938[];
void PauseMenu_DrawObjectives(s32 x, s32 y) {
    s32 i;
    Text_SetColor(0xC08080);
    Text_DrawCentered(D_8004F888, y + 9);
    y += D_8011D8EE;
    Text_SetColor(D_8011D8B8);
    for (i = 0; i < D_80058E10; i++) {
        Text_Draw(D_8011D938[i].text, x, y);
        y += D_8011D8F2;
    }
    PauseMenu_ToggleObjectivesPanel(y, 1);
}
