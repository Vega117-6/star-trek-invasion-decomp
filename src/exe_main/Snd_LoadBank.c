/** Snd_LoadBank @ 0x8003F2F8 (SLUS_009.24) [confirmed]
 * Read: SpuSetTransferStartAddr(0)+SpuWrite0(0x80000) (clears 512 KB of SPU RAM), unloads the previous bank,
 * Res_Load of the bank, buffer 0x8000, computes the tables (+8/+10/+0xC entries of 8 bytes) at 0x80069990/94/98,
 * Snd_BuildStreamList and upload/streaming.
 */
#include "common.h"

extern u8 *D_8006998C;
extern void *D_80069988;
extern u8 *D_80069990;
extern u8 *D_80069994;
extern u8 *D_80069998;
extern s32 D_80069980[];
extern s32 D_80069984;

void *Res_Load(s32, s32, s32);
void *Mem_Alloc(s32);
void Mem_Free(void *);
s32 Res_GetSector(s32);
s32 Snd_BuildStreamList(s32 *);
void Snd_StreamSamples(s32 *, s32);
void Snd_UnloadBank(s32 *);
void Snd_UploadSamples(s32 *);
void SpuSetTransferStartAddr(s32);
void SpuWrite0(s32);

s32 Snd_LoadBank(s32 arg0) {
    s32 *bank;
    s32 streamCount;

    bank = &D_80069980[0];
    SpuSetTransferStartAddr(0);
    SpuWrite0(0x80000);
    if (D_8006998C != NULL) {
        Snd_UnloadBank(bank);
    }
    D_8006998C = Res_Load(arg0, 0, 0);
    if (D_8006998C == NULL) {
        return 0;
    }
    D_80069988 = Mem_Alloc(0x8000);
    if (D_80069988 == NULL) {
        return 0;
    }
    D_80069990 = D_8006998C + ((*(u16 *)(D_8006998C + 8) * 8) + 0x10);
    D_80069994 = D_80069990 + (*(u16 *)(D_8006998C + 0xA) * 8);
    D_80069998 = D_80069994 + (*(u16 *)(D_8006998C + 0xC) * 8);
    if (*(u16 *)(D_8006998C + 8) != 0) {
        Snd_UploadSamples(bank);
    }
    streamCount = Snd_BuildStreamList(bank);
    if (streamCount == 0) {
        Mem_Free(D_80069988);
        D_80069988 = NULL;
        *bank = 0;
    } else {
        D_80069984 = Res_GetSector(arg0 + 1);
        Snd_StreamSamples(bank, streamCount);
    }
    return 1;
}
