/** MissionSelect_Close @ 0x8008A9E0 (FRONTEND.OVL) [confirmed]
 * Exit from screen 1: restores the saved texture pages and frees the buffers
 */
#include "common.h"

extern s32 D_800AF560;
extern s32 D_800AF564[];
extern s32 D_800AF568;
extern s32 D_800AF56C;

extern void Mem_Free(s32);
extern void Model_FreeAll(void);
extern void Stars_Free(void);
extern void Vram_AddPages(s32);
extern void Vram_Reset(void);
extern void Vram_RestoreTexturePage(s32, s32);

void MissionSelect_Close(void) {
    Vram_RestoreTexturePage(0xD, D_800AF564[0]);
    Vram_RestoreTexturePage(0x1B, D_800AF568);
    Vram_RestoreTexturePage(0xC, D_800AF56C);
    Mem_Free(D_800AF564[0]);
    Mem_Free(D_800AF568);
    Mem_Free(D_800AF56C);
    Stars_Free();
    Vram_Reset();
    Vram_AddPages(D_800AF560);
    Model_FreeAll();
}
