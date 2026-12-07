/** Snd_UpdateSfxDucking @ 0x800716AC (GAME.OVL) [confirmed]
 * RENAMED: not about music; when a movie (0x80056C90) or a priority XA request (+0xB==1) is active, lowers with
 * Snd_SetMasterVolume (effects volume, now Snd_SetSfxVolume) to a third of volume 0x8005BD18, then restores it;
 * also sends event 0x30 at movie end.
 */
#include "common.h"

extern void *D_80056C48;
extern s32 D_80056C90;
extern s16 D_80058E0E;
extern s16 D_80059064[];
extern s32 D_8005BD18;
extern void **D_80115ED4;

void Mission_PostShipEvent(s32, s32, s32, s32, s32);
void Snd_SetSfxVolume(u16);

void Snd_UpdateSfxDucking(void) {
    if (D_80056C90 != 0 || (D_80056C48 != NULL && ((u8 *)D_80056C48)[0xB] == 1)) {
        if (D_80059064[0] == 0) {
            Snd_SetSfxVolume((u16)(D_8005BD18 / 3));
            D_80059064[0] = 1;
        }
    } else if (D_80059064[0] != 0) {
        Snd_SetSfxVolume(*(u16 *)&D_8005BD18);
        D_80059064[0] = 0;
    }
    if (D_80058E0E != 0 && D_80056C90 == 0) {
        Mission_PostShipEvent(*(s32 *)((u8 *)*D_80115ED4 + 0x50), 0x30, 0, 0, 0);
    }
    D_80058E0E = (s16)D_80056C90;
}
