#include "common.h"
/** Cd_OnQueueEmpty @ 0x80040820 (SLUS_009.24) [confirmed]
 * Read: calls the hook 0x80056C60 for a new request, otherwise CdControl(9 = CdlPause) with Snd_SetCdVolume(0).
 */

void *(*D_80056C60)(void);
void *D_80056C48;
void *D_80056C78;
volatile s32 D_80056C74;
extern void *D_800699B0;

s32 CdControl(s32, s32, s32);
void Snd_SetCdVolume(s32);

void Cd_OnQueueEmpty(void) {
    void *req;
    void (*handler)(void *);

    if (D_80056C60 != NULL) {
        req = D_80056C60();
        if (req != NULL) {
            *(s32 *)((u8 *)req + 4) = 0;
            handler = *(void (**)(void *))((u8 *)D_800699B0 + 0xC);
            D_80056C78 = req;
            D_80056C48 = req;
            handler(req);
            return;
        }
    }
    Snd_SetCdVolume(0);
    if (D_80056C74 != 3) {
        D_80056C74 = 3;
        if (CdControl(9, 0, 0) != 0) {
            return;
        }
    }
    D_80056C74 = 0;
}
