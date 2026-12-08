#include "common.h"
/** Snd_SetEngineVoiceCount @ 0x800CB898 (GAME.OVL) [confirmed]
 * Read: if the voice count changes (or is <1) Snd_StopEngineLoops, updates 0x80058CE4, Snd_StartEngineLoops;
 * called by Game_Main and by cutscenes.
 */

extern void Snd_StartEngineLoops(void);
extern void Snd_StopEngineLoops(void);
extern s32 D_80058CE4[];

void Snd_SetEngineVoiceCount(s32 arg0) {
    if (D_80058CE4[0] != arg0) {
        goto block_change;
    }
    if (arg0 > 0) {
        return;
    }
block_change:
    Snd_StopEngineLoops();
    D_80058CE4[0] = arg0;
    Snd_StartEngineLoops();
}
