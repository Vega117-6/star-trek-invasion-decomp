/** Snd_QueueTransferNoLock @ 0x8003E200 (SLUS_009.24) [confirmed]
 * Read: identical to Snd_QueueTransfer without EnterCriticalSection. Called from Snd_StreamOnSector.
 */
#include "common.h"

extern void Snd_StartTransfer(void);
void *D_80056C30;
void *D_80056C34;

void Snd_QueueTransferNoLock(u8 *arg0) {
    void *prev;
    void *tail;

    *(s8 *)(arg0 + 8) = 1;
    tail = D_80056C34;
    *(void **)(arg0 + 4) = 0;
    if (tail == NULL) {
        D_80056C30 = arg0;
        D_80056C34 = arg0;
        Snd_StartTransfer();
        return;
    }
    prev = D_80056C30;
    D_80056C30 = arg0;
    *(void **)((u8 *)prev + 4) = arg0;
}
