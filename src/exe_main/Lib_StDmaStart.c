/** Lib_StDmaStart @ 0x800480F8 (SLUS_009.24) [confirmed]
 * Read: string 'DMA STATUS ERROR %x', updates DICR/DPCR and writes MADR/BCR/CHCR of the channel (index*4);
 * programs a DMA channel for streaming.
 */
#include "common.h"

extern char D_80018F64[];
extern volatile u8 *D_8004FFD0;
extern volatile u32 *D_8004FFE8;
extern volatile u32 *D_8004FFEC;
int printf(const char *, ...);

void Lib_StDmaStart(s32 ch, u32 madr, s32 bs, s32 ba, volatile u32 chcr, u8 flag, s32 unused)
{
    volatile u32 dummy;
    volatile u32 *p;
    s32 f = flag;
    s32 i;
    s32 c;
    s32 w;
    s32 u;

    i = 0;
    while (*(volatile u32 *)((ch << 4) + 0x1F801088) & 0x1000000) {
        if (i == 0x10000) {
            printf(D_80018F64, *(volatile u32 *)((ch << 4) + 0x1F801088));
            break;
        }
        i++;
    }
    if (f == 1) {
        c = ((u8 *)D_8004FFEC)[2];
        ((u8 *)D_8004FFEC)[2] = c | (1 << ch);
        dummy = *D_8004FFEC;
    } else {
        c = ((u8 *)D_8004FFEC)[2];
        ((u8 *)D_8004FFEC)[2] = c & ~(1 << ch);
        dummy = *D_8004FFEC;
    }
    w = ch << 2;
    w += 3;
    u = 1;
    u <<= w;
    p = (volatile u32 *)(0x1F801080 + ch * 16);
    w = *D_8004FFE8;
    w |= u;
    *D_8004FFE8 = w;
    *p++ = madr;
    *p++ = (bs << 16) | ba;
    while (!(*D_8004FFD0 & 0x40)) {
    }
    *p = chcr;
    dummy = *p;
}
