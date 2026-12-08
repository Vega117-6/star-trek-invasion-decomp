#include "common.h"
/** Snd_StartTransfer @ 0x8003E328 (SLUS_009.24) [confirmed]
 * Read: state 2, SpuSetTransferMode(0), SpuSetTransferStartAddr and SpuWrite or SpuRead depending on type (+9).
 * Called from Snd_OnTransferDone and the queues.
 */

/* SPU transfer: the first status field is 2, then write or read is chosen from the mode. */
typedef struct SndTransfer {
    u8 pad00[8];
    volatile s8 state;
    s8 mode;
    u16 size;
    u16 addrRead;
    u16 addrWrite;
    void *writeDst;
    void *readDst;
} SndTransfer;

extern s16 D_80056448;

s32 SpuSetTransferMode(s32);
s32 SpuSetTransferStartAddr(s32);
s32 SpuWrite(void *, s32);
s32 SpuRead(void *, s32);

void Snd_StartTransfer(SndTransfer *t) {
    s8 temp_v1;

    t->state = 2;
    SpuSetTransferMode(0);
    temp_v1 = t->mode;
    switch (temp_v1) {
    case 1:
    case 3:
        D_80056448 = t->addrWrite * 8;
        SpuSetTransferStartAddr(0);
        SpuWrite(t->writeDst, t->size << 6);
        return;
    case 2:
    case 0:
        D_80056448 = t->addrRead * 8;
        SpuRead(t->readDst, t->size << 6);
        return;
    }
}
