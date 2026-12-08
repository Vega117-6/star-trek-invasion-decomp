#include "common.h"
/** Fx_StopShockwaveSounds @ 0x80091A94 (GAME.OVL) [confirmed]
 * Verified: Snd_Stop on the two handles 0x80115F88 and 0x80115F8C if non-null, and clears them; called by
 * Fx_UpdateShockwave and Snd_StopEngineLoops (800CB488).
 */

extern void Snd_Stop(s32 handle);
extern s32 D_80115F88[];
extern s32 D_80115F8C;

void Fx_StopShockwaveSounds(void) {
    if (D_80115F88[0] != 0) {
        Snd_Stop(D_80115F88[0]);
    }
    D_80115F88[0] = 0;
    if (D_80115F8C != 0) {
        Snd_Stop(D_80115F8C);
    }
    D_80115F8C = 0;
}
