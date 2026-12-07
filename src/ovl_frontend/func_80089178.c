/** HiScores_LoadFromCard @ 0x80089178 (FRONTEND.OVL) [confirmed]
 * Re-read in full: up to 7 attempts, MemCard_CheckSlot, MemCardOpen and MemCardReadData(buffer, offset 0x1F80,
 * 0x80 bytes) into 0x800ABC18, sum of the first 0x7F bytes compared with byte 0x7F, signature 'SAVE', copies
 * 0x64 bytes from 0x800ABC1C to 0x8005C300 (records and ranking) and clears 0x800569B4; the old note said 0x300
 * bytes (that is the size of the cleared buffer, not of the read). Called from Frontend_Main,
 * Screen_Databank_Handler, Screen_DualVessel_Handler.
 */
#include "common.h"

typedef struct { u8 b[104]; } Blob;

s32 MemCard_CheckSlot(s32);
void MemCard_Stop(void);
void memset_80042F00(void *, s32, s32);
s16 MemCardOpen(s32, void *, s32);
s32 MemCardReadData(void *, s32, s32);
void MemCardSync(s32, void *, void *);
void MemCardClose(void);
void MemCardExist(s32);
extern s32 D_800569B4;
extern u8 D_8005C300[];
extern u8 D_800AB318[];
extern s8 D_800ABC18[];
extern s8 D_800ABC19;
extern s8 D_800ABC1A;
extern s8 D_800ABC1B;
extern s8 D_800ABC97;
extern u8 D_800ABF18[];
extern s32 D_800ABF20;
extern u8 D_800ABF2C;
extern s16 D_800ABF30;
extern s32 D_800ABF34;
extern s16 D_8011A100;

void HiScores_LoadFromCard(s32 force) {
    s32 tries;
    s32 found;

    tries = 0;
    D_800ABF20 = 0;
    if (MemCard_CheckSlot(0) == 0 && MemCard_CheckSlot(0) == 0 && MemCard_CheckSlot(0) == 0) {
        goto end;
    }
    if (D_800ABF20 == 0) if (force == 0) {
        goto end;
    }
retry:
    found = 0;
    {
        memset_80042F00(D_800ABC18, 0, 0x300);
        D_800ABF30 = MemCardOpen(0, D_800AB318, 1);
        if (D_800ABF30 == 0) {
            if (MemCardReadData(D_800ABC18, 0x1F80, 0x80) != 0) {
                MemCardSync(0, D_800ABF18, &D_800ABF34);
                if (D_800ABF34 == 0) {
                    MemCardClose();
                    D_800ABF2C = 0;
                    D_8011A100 = 0;
                    do {
                        D_800ABF2C += (u8)D_800ABC18[D_8011A100];
                        D_8011A100++;
                    } while (D_8011A100 < 0x7F);
                    if (D_800ABC97 == (s8)D_800ABF2C) {
                        found = 1;
                    }
                    MemCardExist(0);
                    MemCardSync(0, D_800ABF18, &D_800ABF34);
                    if (D_800ABF34 == 1) {
                        goto end;
                    }
                    goto check;
                }
            }
            MemCardClose();
        }
    check:
        ;
    }
    if (found == 0) {
        if (tries++ < 6) goto retry;
        goto end;
    }
    {
        if (D_800ABC18[0] == 0x53 && D_800ABC19 == 0x41 && D_800ABC1A == 0x56 && D_800ABC1B == 0x45) {
            *(Blob *)D_8005C300 = *(Blob *)((u8 *)D_800ABC18 + 4);
            D_800569B4 = 0;
        }
    }
end:
    MemCard_Stop();
}
