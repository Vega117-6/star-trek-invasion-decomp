#include "common.h"
/** Movie_SetAudioVolume @ 0x80042A18 (SLUS_009.24) [confirmed]
 * RENAMED from Xa_SetMusicVolume: stores 0x80056C88 and applies it with Snd_SetCdVolume only if the current CD
 * request is type 1 (MOVIE). Movie_DrvInit initialises it to 0x7FFF and Movie_DrvCallback (0x800424EC) reads it
 * back. The callers (Frontend_Shutdown, Game_PauseMenu) pass the VOICE volume (option +0xE / 0x8005BD20), while
 * XA music uses Xa_SetVolume with volume 0x8005BD1C: so it adjusts the audio of the .MMF movies/communications,
 * not the music.
 */

typedef struct MovieCtx { char pad[8]; unsigned char state; } MovieCtx;
extern MovieCtx *D_80056C48;
unsigned short D_80056C88;
extern void Snd_SetCdVolume(int vol);

void Movie_SetAudioVolume(unsigned short vol)
{
    D_80056C88 = vol;
    if (D_80056C48 != 0 && D_80056C48->state == 1) {
        Snd_SetCdVolume(vol);
    }
}
