/** MissionSelect_Open @ 0x8008A6F4 (FRONTEND.OVL) [confirmed]
 * Entry of screen 1: saves 3 texture pages in VRAM (Vram_SaveTexturePage 0xD/0x1B/0xC), Trk_Parse of the four
 * models, colors and initial state; if cheats are active (0x8005BD8C) unlocks everything (0x8005BD68=0x3FFFFFFF)
 */
#include "common.h"

extern s32 D_80056AA4;
extern s32 D_8005BD68[];
extern s16 D_8005BD8C;
extern s32 D_800AAA40[];
extern s32 D_800AF510;
extern s32 D_800AF514;
extern s32 D_800AF518;
extern s32 D_800AF51C;
extern s32 D_800AF520;
extern s32 D_800AF524;
extern s32 D_800AF528;
extern s32 D_800AF530;
extern s32 D_800AF534;
extern s32 D_800AF538;
extern s32 D_800AF53C;
extern s32 D_800AF540;
extern s32 D_800AF548;
extern s32 D_800AF54C;
extern s32 D_800AF550;
extern s32 D_800AF554;
extern s32 D_800AF558;
extern s32 D_800AF55C;
extern s32 D_800AF560;
extern s32 D_800AF564[];
extern s32 D_800AF568;
extern s32 D_800AF56C;
extern s32 D_800AF570;
extern s32 D_800AF574;
extern s32 D_800AF578;
extern s32 D_800AF5A8;
extern s32 D_800AF5B8;
extern s32 D_800AF5BC;
extern s32 D_800AF5C0;
extern s32 D_800AF610;
extern s32 D_800AF614;

extern s32 Mem_Alloc();
extern void Vram_SaveTexturePage();
extern void Vram_Reset();
extern void Vram_AddPages();
extern void Vram_ClearTexturePage();
extern void Stars_Init();
extern void Model_ResetAll();
extern void Vram_SetClutArea();
extern s32 Trk_Parse();
extern void Color_InitFade();
extern void Cheat_ResetInput();
extern void Briefing_ResetSecretCodes();

void MissionSelect_Open(void) {
    if (D_80056AA4 != 0) {
        D_8005BD68[0] &= 0xF;
    }
    D_800AF564[0] = Mem_Alloc(0x10000);
    D_800AF568 = Mem_Alloc(0x10000);
    D_800AF56C = Mem_Alloc(0x10000);
    Vram_SaveTexturePage(0xD, D_800AF564[0]);
    Vram_SaveTexturePage(0x1B, D_800AF568);
    Vram_SaveTexturePage(0xC, D_800AF56C);
    D_800AF560 = D_800AAA40[0];
    Vram_Reset();
    Vram_AddPages(D_800AAA40[0] | 0x08003000);
    Vram_ClearTexturePage(0xD);
    Vram_ClearTexturePage(0x1B);
    Vram_ClearTexturePage(0xC);
    Stars_Init(0x28A);
    D_800AF520 = 0x3A0;
    D_800AF524 = 0x12E;
    D_800AF528 = 0x2300;
    D_800AF510 = 0x118;
    Model_ResetAll();
    Vram_SetClutArea(0x230, 0x46, 0xB9);
    D_800AF534 = Trk_Parse(D_800AF530, 1, 0);
    D_800AF54C = Trk_Parse(D_800AF548, 1, 0);
    D_800AF554 = Trk_Parse(D_800AF550, 1, 0);
    D_800AF55C = Trk_Parse(D_800AF558, 1, 0);
    D_800AF578 = 0x1E;
    D_800AF540 = 0xF848;
    D_800AF570 = 0;
    D_800AF574 = 0;
    D_800AF538 = 0x3A0;
    D_800AF53C = 0x12E;
    D_800AF514 = 0;
    D_800AF518 = 0x80000;
    D_800AF51C = 0;
    D_800AF5A8 = 0;
    D_800AF610 = 0;
    Color_InitFade(&D_800AF564[0x18], 0x1010FF, 0xFFFFFF, 0xF, 0);
    Color_InitFade(&D_800AF564[0x1E], 0x201010, 0xFF9C9C, 0xF, 0);
    Color_InitFade(&D_800AF564[0x24], 0x303030, 0xFFFFFF, 0xF, 0);
    D_800AF5B8 = 0x1C4540;
    D_800AF5BC = 0xFF9C9C;
    D_800AF5C0 = 0x5050;
    D_800AF614 = 0x808080;
    if (D_8005BD8C == 0) {
        Cheat_ResetInput();
    } else {
        D_8005BD68[0] = 0x3FFFFFFF;
    }
    Briefing_ResetSecretCodes();
}
