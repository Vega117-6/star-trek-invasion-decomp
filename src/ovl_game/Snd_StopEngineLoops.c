#include "common.h"
/** Snd_StopEngineLoops @ 0x800CB488 (GAME.OVL) [confirmed]
 * Read in part: for each player (0x80058DCA) calls Snd_Stop on the engine loop handles (0x80058D60/0x80058D94)
 * and Fx_StopShockwaveSounds; called by Snd_SetEngineVoiceCount and Snd_KeyOffAllVoices.
 */

void Snd_Stop(s32);
void Fx_StopShockwaveSounds(void);

extern s16 D_80058DCA[];
extern u8 D_80058CF0[];
extern s32 D_8011E1A0[];
extern s32 D_8011E1A4;

void Snd_StopEngineLoops(void) {
    s32 *a;
    s32 *b;
    s32 *t;
    s32 (*c)[3];
    s32 i;
    s32 j;
    s32 off;

    for (i = 0; i < D_80058DCA[0]; i++) {
        a = (s32 *)((u8 *)D_80058DCA - 0x36);
        c = (s32 (*)[3])((u8 *)D_80058DCA - 0x6A);
        if (a[i] != 0) {
            Snd_Stop(a[0]);
        }
        t = (s32 *)((u8 *)a + 8);
        b = t + i;
        a[i] = 0;
        if (*b != 0) {
            Snd_Stop(a[2]);
        }
        *b = 0;
        for (j = 0; j < 5; j++) {
            off = i * 0x3C + j * 0xC;
            if (*(s32 *)(D_80058CF0 + off) != 0) {
                Snd_Stop(*(s32 *)(D_80058CF0 + off));
                *(s32 *)(D_80058CF0 + off) = 0;
            }
        }
        for (j = 0; j < 3; j++) {
            if (c[i][j] != 0) {
                Snd_Stop(c[i][j]);
                c[i][j] = 0;
            }
        }
    }
    if (D_8011E1A0[0] != 0) {
        Snd_Stop(D_8011E1A0[0]);
    }
    D_8011E1A0[0] = 0;
    if (D_8011E1A4 != 0) {
        Snd_Stop(D_8011E1A4);
    }
    D_8011E1A4 = 0;
    Fx_StopShockwaveSounds();
}
