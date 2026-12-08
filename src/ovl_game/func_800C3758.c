#include "common.h"
/** PauseMenu_OnSpeechVolume @ 0x800C3758 (GAME.OVL) [confirmed]
 * Entry 'Speech Volume' (index 0x24) of the audio menu 0x80116e30: bar with Menu_DrawSliderBar and
 * Snd_SetCdVolume, tries Xa_Play.
 */

s32 Xa_Play(s32 id, u16 volume, s32 a, s32 b, s32 c);
void Cd_Cancel(s32 handle);
void Snd_SetCdVolume(u16 volume);
void Menu_DrawSliderBar(s32 x, s32 y, s16 w, s32 h, s32 a, s32 color, s32 value);
extern s32 D_8005BD20[];
extern s32 *D_8011D8C0;
extern s32 D_8011D8CC[];
extern s32 D_8011D8C8[];
extern s16 D_8011D8E0;
extern s16 D_8011D8F4;
extern s16 D_8011D8F6;
extern s16 D_8011D906;

void PauseMenu_OnSpeechVolume(s32 arg0, s32 arg1) {
    s32 volume;
    if (arg1 != 0) {
        D_8011D906 = 1;
        if (*D_8011D8C0 & 0x80) {
            if (D_8005BD20[0] > 0) {
                D_8005BD20[0] -= 0xC8;
                if (D_8005BD20[0] < 0) {
                    D_8005BD20[0] = 0;
                }
            }
        }
        if (*D_8011D8C0 & 0x20) {
            if (D_8005BD20[0] < 0x7FFF) {
                volume = D_8005BD20[0] + 0xC8;
                D_8005BD20[0] = volume;
                if (volume > 0x7FFF) {
                    D_8005BD20[0] = 0x7FFF;
                }
            }
        }
        if (D_8011D8CC[0] == 0) {
            D_8011D8CC[0] = Xa_Play(2726, (u16)D_8005BD20[0], 1, 1, 0);
        } else {
            Snd_SetCdVolume((u16)D_8005BD20[0]);
        }
        if (D_8011D8C8[0] != 0) {
            Cd_Cancel(D_8011D8C8[0]);
            D_8011D8C8[0] = 0;
        }
    } else {
        D_8011D906 = 0;
    }
    Menu_DrawSliderBar(D_8011D8E0 + D_8011D8F4, arg0 + 1, D_8011D8F6, 8, 0xFF, 0x303030, (D_8005BD20[0] * 0xFF) / 32767);
}
