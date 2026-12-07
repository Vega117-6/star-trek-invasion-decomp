/** Snd_KeyOffAllVoices @ 0x800CB8F0 (GAME.OVL) [confirmed]
 * Read: Snd_StopEngineLoops, SPU_VOICE_KEY_OFF = 0xFFFF/0xFFFF (all 24 voices), Snd_StopAll,
 * Snd_KeyOffWarbleVoices; called by the pause menu and Snd_RecoverVoices.
 */
#include "common.h"

void Snd_StopEngineLoops(void);
void Snd_StopAll(void);
void Snd_KeyOffWarbleVoices(void);
extern s32 D_80059024;
void Snd_KeyOffAllVoices(void) {
    Snd_StopEngineLoops();
    *(u16 *)0x1F801D8C = 0xFFFF;
    *(u16 *)0x1F801D8E = 0xFFFF;
    Snd_StopAll();
    D_80059024 = 0;
    Snd_KeyOffWarbleVoices();
}
