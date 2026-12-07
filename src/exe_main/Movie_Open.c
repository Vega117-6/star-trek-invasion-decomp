/** Movie_Open @ 0x800420EC (SLUS_009.24) [confirmed]
 * Read: checks free nodes and memory (>0x8000), Mem_Alloc(0x8000), Cd_AllocRequest(1 = MOVIE), two frames with
 * Movie_InitFrame, position from Res_GetSector, Cd_QueueRequest.
 */
#include "common.h"

void CdIntToPos(s32, void *);
void *Cd_AllocRequest(s32);
s32 Cd_QueueRequest(void *, s32);
s32 Mem_Alloc(s32);
s32 Mem_GetLargestFree(void);
s32 Movie_InitFrame(void *, s32);
s32 Res_GetSector(s32);
extern s32 D_80056C04;
s32 D_80056C84;

s32 Movie_Open(s32 arg0, s32 arg1) {
    s32 temp_s2;
    u8 temp_v0_2;
    void *temp_s0;
    void *temp_v0;

    if (((0xC8 - D_80056C04) < 4) || (Mem_GetLargestFree() <= 0x8000)) {
        return 0;
    }
    temp_s2 = Mem_Alloc(0x8000);
    temp_v0 = Cd_AllocRequest(1);
    temp_s0 = *(void **)((u8 *)temp_v0 + 0x10);
    *(volatile u16 *)((u8 *)temp_s0 + 4) = 0xFFFF;
    *(volatile u8 *)((u8 *)temp_s0 + 0xF) = 0U;
    temp_v0_2 = *(volatile u8 *)((u8 *)temp_s0 + 0xF);
    *(s16 *)((u8 *)temp_s0 + 0xA) = 0;
    *(s16 *)((u8 *)temp_s0 + 8) = 0;
    *(s16 *)((u8 *)temp_s0 + 0x12) = 0;
    *(s32 *)((u8 *)temp_s0 + 0x14) = temp_s2;
    *(u8 *)((u8 *)temp_s0 + 0xE) = temp_v0_2;
    *(u8 *)((u8 *)temp_s0 + 0xD) = temp_v0_2;
    *(u8 *)((u8 *)temp_s0 + 0xC) = temp_v0_2;
    Movie_InitFrame(temp_s0, 0);
    Movie_InitFrame(temp_s0, 1);
    D_80056C84 = 0;
    CdIntToPos(Res_GetSector(arg0), (u8 *)temp_v0 + 0xC);
    Cd_QueueRequest(temp_v0, arg1);
    return *(s32 *)temp_v0;
}
