#include "common.h"
/** Menu_DrawSliderBar @ 0x800C3E64 (GAME.OVL) [confirmed]
 * Read: fill of width param_3*param_7>>8 and border with Gfx_DrawRectF4; called by
 * PauseMenu_OnMusicVolume/SfxVolume/SpeechVolume.
 */

typedef struct { u8 pad[0x70]; s32 ot; } Ctx;
void Gfx_DrawRectF4(s32, s32, s32, s32, s32, s32, s32);
extern Ctx *D_8005C468;
void Menu_DrawSliderBar(s32 x, s32 y, s32 w, s32 h, s32 colA, s32 colB, s32 scale)
{
  s32 fill = (w * scale) >> 8;
  if (fill >= 2)
    Gfx_DrawRectF4(x + 2, y + 1, fill - 2, h - 2, colA, 0, D_8005C468->ot + 4);
  Gfx_DrawRectF4(x, y, w, h, colB, 0, D_8005C468->ot + 4);
}
