#include "common.h"
/** PauseMenu_DrawYesNoConfirm @ 0x800C3CA4 (GAME.OVL) [confirmed]
 * Read: left/right (0xA0) toggles the choice (0x8011D8FE) with sound 0x30, X confirms (sound 10) and returns 1
 * on 'Yes'; called by OnAbortMission, OnQuitGame, OnRestartMission.
 */

s32 Snd_Play(s32 id, s32 vol);
s32 Text_Draw(void *text, s32 x, s32 y);
void Text_SetColor(s32 color);
extern void *D_8004F90C;
extern void *D_8004F910;
extern u8 D_8006CA90[];
extern s32 *D_8011D8C0;
extern s16 D_8011D8E0;
extern s16 D_8011D8F4;
extern s16 D_8011D8FE;
extern s16 D_8011D900[];

s32 PauseMenu_DrawYesNoConfirm(s32 arg0) {
    s32 result;
    s32 c1;
    s32 c2;
    s32 x;

    result = 0;
    if ((D_8011D900[0] != 0) && (D_8011D8C0[2] & 0xA0)) {
        D_8011D8FE = (u16)D_8011D8FE ^ 1;
        Snd_Play(0x30, 0xF);
    }
    if (D_8011D8C0[2] & 0x4000) {
        if (D_8011D900[0] == 0) {
            D_8011D900[0] = 1;
        } else if (D_8011D8FE == 0) {
            result = 1;
            Snd_Play(0xA, 0xF);
        } else {
            D_8011D900[0] = 0;
        }
        Snd_Play(0xA, 0xF);
    }
    if (D_8011D900[0] != 0) {
        if (D_8011D8FE == 1) {
            c1 = 0x303030;
            c2 = 0xA0A0A0;
        } else {
            c1 = 0xA0A0A0;
            c2 = 0x303030;
        }
        x = D_8011D8F4;
        Text_SetColor(c1);
        x = Text_Draw(D_8004F90C, D_8011D8E0 + x, arg0);
        Text_SetColor(0xA0A0A0);
        x = Text_Draw(D_8006CA90, x, arg0);
        Text_SetColor(c2);
        Text_Draw(D_8004F910, x, arg0);
    }
    return result;
}
