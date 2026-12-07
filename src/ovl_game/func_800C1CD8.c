/** PauseMenu_OnCheatScreen @ 0x800C1CD8 (GAME.OVL) [confirmed]
 * Entry 'Cheat Screen' (string index 0x28) of the pause menu table 0x80116e20: with the confirm key (0x4000)
 * opens the cheat screen loop with CheatMenu_Draw.
 */
#include "common.h"

typedef struct InputState {
    u8 pad00[8];
    u32 buttons;             /* 0x08 */
} InputState;

void Pad_Update(void);
void Gfx_BeginFrame(void);
void Gfx_EndFrame(void);
void Text_SetFont(s32);
void Text_SetColor(s32);
void Text_DrawCentered(s32, s32);
void CheatMenu_Draw(void);
extern s32 D_8004F788;
extern InputState *D_8011D8C0;
extern s32 D_8011DA28;

void PauseMenu_OnCheatScreen(s32 unusedArg0, s32 arg1) {
    D_8011DA28 = 0;
    if (arg1 != 0 && (D_8011D8C0->buttons & 0x4000)) {
        goto endFrame;
        do {
            Pad_Update();
            Gfx_BeginFrame();
            Text_SetFont(2);
            Text_SetColor(0xEBA864);
            Text_DrawCentered(D_8004F788, 0x1E);
            CheatMenu_Draw();
            if (D_8011DA28 != 0) {
                return;
            }
endFrame:
            Gfx_EndFrame();
        } while (D_8011DA28 == 0);
    }
}
