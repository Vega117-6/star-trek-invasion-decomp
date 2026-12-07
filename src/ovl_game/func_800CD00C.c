/** Snd_UpdateWarbleLoop @ 0x800CD00C (GAME.OVL) [confirmed]
 * Read in part: for the 4 voices 0x8011DD20 advances two phases (0x8011DD10/0x8011DB18) with different steps
 * (0x80117120/0x80117130), uses rsin to modulate pitch (Snd_SetPitch) and pan (Snd_SetPan).
 */
#include "common.h"

extern s32 D_8011DD10[4];
extern s32 D_80117120[4];
extern s32 D_8011DB18[4];
extern s32 D_80117130[4];
extern s32 D_8011DD20[5];

extern s32 rsin(s32 angle);
extern void Snd_SetPitch(s32 handle, s32 mode, s16 pitch);
extern void Snd_SetPan(s32 handle, s32 pan);

void Snd_UpdateWarbleLoop(void)
{
  s32 i;
  s32 *handle;
  s32 *phaseA;
  s32 *phaseB;
  s32 off;
  for (i = 0, handle = D_8011DD20; i < 4; i++, handle++)
  {
    off = i * 4;
    if ((*handle) != 0)
    {
      phaseA = (s32 *)((u8 *)D_8011DD10 + off);
      phaseB = &D_8011DB18[i];
      *phaseA = ((*phaseA) + D_80117120[i]) & 0xFFF;
      *phaseB = ((*phaseB) + D_80117130[i]) & 0xFFF;
      Snd_SetPitch(*handle, 0, (rsin(*phaseA) >> 2) + 0x3E8);
      Snd_SetPan(*handle, ((rsin(*phaseB) * 15) >> 12) + 15);
    }
  }

}
