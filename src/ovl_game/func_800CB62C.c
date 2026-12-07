/** Snd_StartEngineLoops @ 0x800CB62C (GAME.OVL) [confirmed]
 * Read in part: if the voice count 0x80058CE4 is 0 brings it to 3, starts the engine loops per player with
 * Snd_Play and sets them to volume 0 with Snd_SetChannelVolume.
 */
#include "common.h"

extern s32 D_80058CE4[];
extern u8 D_80058CF0[];
extern s16 D_80058DCA[];
extern s16 g_TurretMode;
extern s32 D_8011E1A0;
extern s32 D_8011E1A4;

s32 Snd_Play(s32, s32);
void Snd_SetChannelVolume(s32, s32, s32);

void Snd_StartEngineLoops(void) {
    s32 i;
    s32 j;
    s32 id;
    s32 snd;
    s32 *a;
    s32 *b;
    s32 *t;
    s32 *cnt;
    s32 *r;
    s32 off;
    s32 e;

    cnt = D_80058CE4;
    if (cnt[0] == 0) {
        cnt[0] = 3;
    }
    i = 0;
    if (i < D_80058DCA[0]) {
        r = &cnt[31];
        off = 0;
    top:
        cnt = D_80058CE4;
        j = 0;
        if (j < cnt[0]) {
            e = off;
        inner:
            snd = 0x7C;
            if (j == cnt[0] - 1) snd = 0x4A;
            id = Snd_Play(snd, 0xF);
            *(s32 *)(D_80058CF0 + e) = id;
            if (id != 0) {
                Snd_SetChannelVolume(id, 0, 0);
            }
            j++;
            e += 0xC;
            cnt = D_80058CE4;
            if (j < cnt[0]) goto inner;
        }
        for (j = 0; j < 3; j++) {
            id = Snd_Play(0x4A, 0xF);
            r[j] = id;
            if (id != 0) {
                Snd_SetChannelVolume(id, 0, 0);
            }
        }
        r += 3;
        i++;
        off += 0x3C;
        if (i < D_80058DCA[0]) goto top;
    }
    if (g_TurretMode != 0) {
        if (D_8011E1A0 == 0) {
            D_8011E1A0 = Snd_Play(0xD, 0xF);
        }
        Snd_SetChannelVolume(D_8011E1A0, 0, 0);
        if (D_8011E1A4 == 0) {
            D_8011E1A4 = Snd_Play(0xD, 0xF);
        }
        Snd_SetChannelVolume(D_8011E1A4, 0, 0);
    } else {
        for (i = 0; i < D_80058DCA[0]; i++) {
            a = (s32 *)((u8 *)D_80058DCA - 0x36);
            if (a[i] == 0) {
                a[i] = Snd_Play(0x7C, 0xF);
            }
            Snd_SetChannelVolume(a[i], 0, 0);
            t = (s32 *)((u8 *)a + 8);
            b = t + i;
            if (*b == 0) {
                *b = Snd_Play(0x7C, 0xF);
            }
            Snd_SetChannelVolume(*b, 0, 0);
        }
    }
}
