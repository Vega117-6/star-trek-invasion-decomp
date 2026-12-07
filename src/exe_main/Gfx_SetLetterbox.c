/** Gfx_SetLetterbox @ 0x8002A1B8 (SLUS_009.24) [confirmed]
 * Saves the border at 0x8005C48A and sets screen.y = 0x8005C482+border, screen.h = height-2*border in both
 * DISPENVs (0x8005C3DE/3E2 and 0x8005C456/45A, i.e. DISPENV+0xA/+0xE): black bars top and bottom on the display,
 * not on the DRAWENV. Called from Game_Main, Game_PauseMenu, Cutscene_Start/Update, LoadScreen_Start.
 */
#include "common.h"

extern s16 D_8005C36C;
extern s16 D_8005C3DE;
extern s16 D_8005C3E2;
extern s16 D_8005C456;
extern s16 D_8005C45A;
extern s16 D_8005C482;
extern s16 D_8005C48A;

void Gfx_SetLetterbox(s32 arg0) {
    s32 base_top;
    s32 base_bottom;
    s32 top;
    s32 bottom;

    base_top = D_8005C482;
    base_bottom = D_8005C36C;
    D_8005C48A = arg0;
    top = base_top + arg0;
    bottom = base_bottom - (arg0 * 2);
    D_8005C456 = top;
    D_8005C3DE = top;
    D_8005C45A = bottom;
    D_8005C3E2 = bottom;
}
