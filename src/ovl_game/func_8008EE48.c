#include "common.h"
/** Gfx_DrawScreenFade @ 0x8008EE48 (GAME.OVL) [confirmed]
 * From Game_Main: if 80058d90!=3 advances Color_StepFade(80058d78) (at end of run, state 1 resets, otherwise 3),
 * draws full-screen Gfx_DrawRectF4 (8005c368 x 8005c36c) with the current color and, if 80058d92==0, adds
 * DR_MODE with GetTPage(0,2,..) (abr 2); the subtractive effect is a hypothesis.
 */

typedef struct { s32 w[3]; } Prim12;
extern s32 Color_StepFade(void *);
extern s32 GetTPage(s32, s32, s32, s32);
extern void Gfx_DrawRectF4(s32, s32, s16, s16, s32, s32, s32);
extern void SetDrawMode(s32, s32, s32, s32, s32);
extern void AddPrim(s32, s32);
extern s16 D_80058D90[];
extern s32 D_80058D78;
extern s32 D_80058D7C;
extern s32 D_80058D80;
extern s16 D_80058D92;
extern s16 D_8005C368;
extern s16 D_8005C36C;
extern s32 D_80056B18;
extern s32 D_80056B1C;
extern s32 D_800569B0;

void Gfx_DrawScreenFade(void) {
    Prim12 *prim;
    if (D_80058D90[0] != 3 && Color_StepFade((u8 *)D_80058D90 - 0x18) != 0) {
        if (D_80058D90[0] == 1) {
            D_80058D80 = 0;
            D_80058D7C = 0;
            *(s32 *)((u8 *)D_80058D90 - 0x18) = 0;
            D_80058D90[0] = 0;
        } else {
            D_80058D90[0] = 3;
        }
    }
    Gfx_DrawRectF4(0, 0, D_8005C368, D_8005C36C, (D_80058D78 >> 8) + ((D_80058D80 >> 8) << 8) + ((D_80058D80 >> 8) << 16), 1, D_80056B1C);
    if (D_80058D92 == 0) {
        prim = (Prim12 *)D_80056B18;
        SetDrawMode((s32)prim, 1, D_800569B0, GetTPage(0, 2, 0, 0) & 0xFFFF, 0);
        AddPrim(D_80056B1C, (s32)prim++);
        D_80056B18 = (s32)prim;
    }
}
