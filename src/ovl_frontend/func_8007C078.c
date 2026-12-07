/** Databank_LoadPicture @ 0x8007C078 (FRONTEND.OVL) [confirmed]
 * Read: Cd_CancelAllAndWait, Mem_Alloc(0x3EA0), Res_Load of the image, LoadImage of the CLUT (0x300,0x1FF,
 * 256x1) and of 96x70 pixels at (0x340,0x100), Mem_Free; called from Screen_Databank_Handler.
 */
#include "common.h"

void Cd_CancelAllAndWait(void);
void *Mem_Alloc(s32);
void Mem_Free(void *);
void Res_Load(s32, void *, s32);
s32 LoadImage(s16 *, void *);
void DrawSync(s32);
void Cd_CallIdleHook(void);

void Databank_LoadPicture(s32 arg0) {
    s16 rect[4];
    u8 *temp_v0;
    s32 k;

    Cd_CancelAllAndWait();
    temp_v0 = Mem_Alloc(0x3EA0);
    Res_Load(arg0, temp_v0, 0);
    k = 0x100;
    rect[0] = 0x300;
    rect[1] = 0x1FF;
    rect[2] = k;
    rect[3] = 1;
    LoadImage(rect, temp_v0 + 0x14);
    DrawSync(0);
    rect[0] = 0x340;
    rect[2] = 0x60;
    rect[1] = k;
    rect[3] = 0x46;
    LoadImage(rect, temp_v0 + 0x220);
    DrawSync(0);
    Mem_Free(temp_v0);
    Cd_CallIdleHook();
}
