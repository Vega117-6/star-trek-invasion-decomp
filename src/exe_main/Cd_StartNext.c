#include "common.h"
/** Cd_StartNext @ 0x80040700 (SLUS_009.24) [confirmed]
 * Read: Snd_SetCdVolume(0), then walks the queue calling the driver start (+0xC) until it returns 1; frees
 * rejected requests; if empty calls Cd_OnQueueEmpty.
 */

typedef struct {
    u8 pad[8];
    u8 kind;
    u8 flags;
} CdRequest;

typedef struct {
    u8 pad[0xC];
    s32 (*start)(CdRequest *);
} CdHandler;

CdRequest *Cd_FreeRequest(CdRequest *);
void Cd_OnQueueEmpty(void);
void Snd_SetCdVolume(s32);
extern CdHandler *D_800699A0[];
CdRequest *D_80056C48;
s32 D_80056C78;

void Cd_StartNext(void) {
    s32 doneKind;
    CdHandler **handlers;

    Snd_SetCdVolume(0);
    if (D_80056C48 == NULL) {
        goto clear;
    }
    doneKind = 4;
    handlers = D_800699A0;
loop:
    if ((D_80056C48->flags & 7) != doneKind) {
        if (handlers[D_80056C48->kind]->start(D_80056C48) == 1) {
            return;
        }
        D_80056C48 = Cd_FreeRequest(D_80056C48);
        if (D_80056C48 != NULL) {
            goto loop;
        }
    }
    if (D_80056C48 == NULL) {
    clear:
        D_80056C78 = 0;
    }
    Cd_OnQueueEmpty();
}
