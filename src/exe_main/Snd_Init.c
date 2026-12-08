#include "common.h"
/** Snd_Init @ 0x8003E008 (SLUS_009.24) [confirmed]
 * Re-read in full: Pool_Init, SpuInit, effects volume 0x800697E8=0x3FFF and 0x800697EA=0x5000, free list of 24
 * descriptors of 0x10 bytes at 0x80069800, SPU: key off all voices, MAIN_VOL 0x3FFF, CD_VOL 0x5000, EXT_VOL 0,
 * SPUCNT |= 1 (CD audio on), SpuSetTransferCallback(Snd_OnTransferDone). Only caller: main.
 */

typedef struct Voice { u8 id; u8 pad; s16 flag; s32 f4; struct Voice *prev; struct Voice *next; } Voice;
extern void Pool_Init(void); extern void SpuInit(void); extern void EnterCriticalSection(void); extern void ExitCriticalSection(void);
extern void SpuSetTransferCallback(void (*cb)(void)); extern void Snd_OnTransferDone(void);
s32 D_80056C30; s32 D_80056C34;
extern s16 D_800697E8[]; extern s16 D_800697EA[]; extern s32 D_800697F0[]; extern s32 D_800697F4[];
extern Voice *D_800697F8[]; extern Voice *D_800697FC[]; extern s32 D_8006998C[];
typedef struct { u16 r[0x200]; } SpuR; 
void Snd_Init(void) {
    Voice *prev; Voice *cur; s32 i; u16 spucnt;
    Pool_Init(); D_80056C30 = 0; D_80056C34 = 0; SpuInit();
    D_8006998C[0] = 0; D_800697E8[0] = 0x3FFF; D_800697EA[0] = 0x5000; D_800697F4[0] = 0; D_800697F0[0] = 0;
    D_800697F8[0] = cur = (Voice *)(D_800697E8 + 12); for (prev = 0, i = 0; i != 24; i++) { cur->prev = prev; prev = cur; cur = prev + 1; prev->id = i; prev->flag = 1; prev->f4 = 0; prev->next = cur; } prev->next = 0;
    spucnt = ((volatile SpuR *)0x1F801C00)->r[0xD5];
    *(u16 *)0x1F801D8C = 0xFFFF; *(u16 *)0x1F801D8E = 0xFF; *(u16 *)0x1F801D80 = 0x3FFF; *(u16 *)0x1F801D82 = 0x3FFF;
    D_800697FC[0] = prev;
    *(u16 *)0x1F801D88 = 0; *(u16 *)0x1F801D8A = 0; *(u16 *)0x1F801DB0 = 0x5000; *(u16 *)0x1F801DB2 = 0x5000;
    *(u16 *)0x1F801DB4 = 0; *(u16 *)0x1F801DB6 = 0;
    spucnt = (spucnt & 0xFFF0) | 1; ((volatile SpuR *)0x1F801C00)->r[0xD5] = spucnt;
    EnterCriticalSection(); SpuSetTransferCallback(Snd_OnTransferDone); ExitCriticalSection();
}
