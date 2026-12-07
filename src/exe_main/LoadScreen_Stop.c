/** LoadScreen_Stop @ 0x80034410 (SLUS_009.24) [confirmed]
 * Gfx_SetSyncMode(0), Gfx_SetLetterbox(0), SetGeomOffset, resolution 0x200x0xF0, Obj_Destroy(block
 * 0x80056B88+0x84), frees the slot's meshes (+0x88) and Model_FreeSlot, Mem_Free(0x80056B88), 0x80056988=1.
 * Called from Game_Main.
 */
#include "common.h"

/* Closes the loading screen: restores graphics and frees the model memory. */
extern void Gfx_SetSyncMode(s32);
extern void Gfx_SetLetterbox(s32);
extern void SetGeomOffset(s16, s16);
extern void Gfx_ClearVram(s32, s32);
extern void Gfx_SetResolution(s32, s32);
extern void Gfx_SetFrameInterval(s32);
extern void Obj_Destroy(s32);
extern void Mem_FreeAndClear(void *);
extern void Model_FreeSlot(s16);
extern void Mem_Free(void *);

extern s16 D_80058DF8;
extern s16 D_80066F12;
extern s16 D_8005C36A;
extern s16 D_8005C36E;
extern s32 D_80056988;
extern s32 D_8005C4D8[][2];
extern u8 D_8005C9B0[];
void *D_80056B88;

void LoadScreen_Stop(void) {
    s32 i;
    u8 *entry;
    s32 *cell;

    Gfx_SetSyncMode(0);
    Gfx_SetLetterbox(0);
    SetGeomOffset(D_8005C36A, D_8005C36E);
    D_80058DF8 = 0;
    D_80066F12 = 0;
    Gfx_ClearVram(1, 0);
    Gfx_SetResolution(0x200, 0xF0);
    Gfx_SetFrameInterval(2);
    Obj_Destroy(*(s32 *)((u8 *)D_80056B88 + 0x84));
    entry = D_8005C9B0 + *(s16 *)((u8 *)D_80056B88 + 0x88) * 100;
    i = *(s16 *)(entry + 0x48);
    for (; i < *(s16 *)(entry + 0x48) + *(s16 *)(entry + 0x4A); i++) {
        Mem_FreeAndClear(D_8005C4D8[i]);
    }
    Model_FreeSlot(*(s16 *)((u8 *)D_80056B88 + 0x88));
    Mem_Free(D_80056B88);
    D_80056988 = 1;
}
