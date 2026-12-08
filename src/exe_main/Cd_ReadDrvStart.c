#include "common.h"
/** Cd_ReadDrvStart @ 0x800409BC (SLUS_009.24) [confirmed]
 * Read: if the request is not cancelled (flag 8), sets state 1 and 0x80056C74=1 and sends CdControl(0x15 =
 * CdlSeekL) with the position +0xC; start of the 'READ' driver.
 */

extern s32 CdControl(s32, void *, u8 *);
extern void Cd_SetResult(void *, u8);
extern volatile s32 D_80056C74;
typedef struct { u8 pad[9]; volatile u8 status; u8 pad2[2]; u8 pos[4]; } CdReq;
s32 Cd_ReadDrvStart(CdReq *req) {
    u8 result;
    if (req->status & 8) {
        return 0;
    }
    req->status = 1;
    D_80056C74 = 1;
    if (CdControl(0x15, req->pos, &result) == 0) {
        Cd_SetResult(req, result);
    }
    return 1;
}
