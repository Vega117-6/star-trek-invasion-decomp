#include "common.h"
/** Snd_OnTransferDone @ 0x8003E254 (SLUS_009.24) [confirmed]
 * Registered with SpuSetTransferCallback by Snd_Init: handles the head of the SPU transfer queue 0x80056C34
 * (read then write, callback +0x1C, Pool_FreeNoLock) and starts the next with Snd_StartTransfer.
 */

typedef struct SndReq {
    s32 pad0;
    struct SndReq *next;
    volatile s8 status;
    s8 state;
    u8 pad[0x1C - 0xA];
    void (*callback)(struct SndReq *);
} SndReq;

void Pool_FreeNoLock(void *);
void Snd_StartTransfer(SndReq *);
s32 D_80056C30;
SndReq *D_80056C34;

void Snd_OnTransferDone(void) {
    SndReq *req;

    req = D_80056C34;
    if (req == NULL) {
        return;
    }
    switch (req->state) {
    case 2:
        req->state = 1;
        break;
    case 3:
        req->state = 0;
        break;
    case 0:
    case 1:
        if (req->callback != NULL) {
            req->callback(req);
        }
        D_80056C34 = req->next;
        req->status = 3;
        Pool_FreeNoLock(req);
        if (D_80056C34 == NULL) {
            D_80056C30 = 0;
            return;
        }
        req = D_80056C34;
        break;
    }
    Snd_StartTransfer(req);
}
