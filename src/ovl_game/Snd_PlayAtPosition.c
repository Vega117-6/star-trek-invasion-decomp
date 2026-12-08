#include "common.h"
/** Snd_PlayAtPosition @ 0x800CC618 (GAME.OVL) [confirmed]
 * Read: if the source is within 150000 calls Snd_Play(id,0xF) and positions it with Snd_SetVoice3D(...,8000); if
 * Snd_Play fails sets 0x80117034; many callers (collisions, beams, borg).
 */

s32 Snd_GetListenerDistance(s32 listener, s32 *out);
s32 Snd_Play(s32 sound, s32 volume);
void Snd_SetVoice3D(s32 listener, s32 voice, s32 radius);
extern s32 D_80117034;
extern s32 D_80117040;

s32 Snd_PlayAtPosition(s32 listener, s32 sound) {
    s32 pos[4];
    s32 voice;
    if (sound == 0) {
        return 0;
    }
    if (Snd_GetListenerDistance(listener, pos) > 0x249F0) {
        return 0;
    }
    voice = Snd_Play(sound, 0xF);
    if (voice != 0) {
        D_80117040 = 1;
        Snd_SetVoice3D(listener, voice, 0x1F40);
    } else {
        D_80117034 = 1;
    }
    return voice;
}
