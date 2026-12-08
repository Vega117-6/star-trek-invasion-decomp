#include "common.h"
/** Game_DrawSplitDivider @ 0x800717CC (GAME.OVL) [confirmed]
 * Gfx_DrawRectF4 white (0xffffff) of thickness 1: line width 0x200 if 0x8005bd64==0, otherwise height
 * 0x8005c36c; caller Game_Main per viewport
 */

extern s32 Gfx_DrawRectF4(s32, s32, s32, s32, s32, s32, s32);
extern s32 D_80056B1C;
extern s16 D_8005BD64;
extern s16 D_8005C36C;
extern s16 D_8005C36E;

void Game_DrawSplitDivider(s32 arg0) {
    s32 var_a2;
    s32 var_a3;
    s32 var_a1;
    s32 var_t0;

    if (D_8005BD64 == 0) {
        var_t0 = 0;
        var_a2 = 0x200;
        var_a3 = 1;
        if (arg0 == 0) {
            var_a1 = (D_8005C36E * 2) - 1;
        } else {
            var_a1 = 0;
        }
    } else {
        var_a1 = 0;
        var_a2 = 1;
        var_a3 = D_8005C36C;
        var_t0 = -(arg0 == 0) & 0xFF;
    }
    Gfx_DrawRectF4(var_t0, var_a1, var_a2, var_a3, 0xFFFFFF, 0, D_80056B1C);
}
