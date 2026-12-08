#include "common.h"
/** PauseMenu_OnSfxVolume @ 0x800C3910 (GAME.OVL) [confirmed]
 * Entry 'SFX Volume' (index 0x25) of the audio menu 0x80116e38: bar with Menu_DrawSliderBar, Snd_SetMasterVolume
 * and Snd_SetChannelVolume.
 */

extern s32 Menu_DrawSliderBar(s32, s32, s16, s32, s32, s32, s32);
extern void Snd_SetChannelVolume(s32, s32, s32);
extern void Snd_SetSfxVolume(u16);

extern s32 D_8005BD18[];
extern s32 *D_8011D8C0;
extern s32 D_8011D8C4;
extern s16 D_8011D8E0;
extern s16 D_8011D8F4;
extern s16 D_8011D8F6;

void PauseMenu_OnSfxVolume(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        if (*D_8011D8C0 & 0x80) {
            if (D_8005BD18[0] > 0) {
                D_8005BD18[0] -= 0x64;
                if (D_8005BD18[0] < 0) {
                    D_8005BD18[0] = 0;
                }
            }
        }
        if (*D_8011D8C0 & 0x20) {
            if (D_8005BD18[0] < 0x3FFF) {
                D_8005BD18[0] += 0x64;
                if (D_8005BD18[0] >= 0x4000) {
                    D_8005BD18[0] = 0x3FFF;
                }
            }
        }
        Snd_SetSfxVolume((u16)D_8005BD18[0]);
        Snd_SetChannelVolume(D_8011D8C4, 0, 0x80);
    } else {
        Snd_SetChannelVolume(D_8011D8C4, 0, 0);
    }
    Menu_DrawSliderBar(D_8011D8E0 + D_8011D8F4, arg0 + 1, D_8011D8F6, 8, 0xFF, 0x303030, (D_8005BD18[0] * 0xFF) / 0x3FFF);
}
