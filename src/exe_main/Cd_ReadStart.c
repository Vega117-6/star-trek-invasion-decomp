/** Cd_ReadStart @ 0x80041070 (SLUS_009.24) [confirmed]
 * Read: Cd_AllocRequest(0), CdIntToPos(sector) into +0xC, sector count = (byte+0x7FF)>>11, destination, handler
 * Cd_ReadOnSector, Cd_QueueRequest(priority); returns the handle. Called from Res_Init/Res_Load.
 */
#include "common.h"

void *Cd_AllocRequest(s32);
void CdIntToPos(s32, void *);
void Cd_QueueRequest(void *, s32);
void Cd_ReadOnSector(void);

s32 Cd_ReadStart(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *req;
    u8 *sub;

    req = Cd_AllocRequest(0);
    if (req == NULL) {
        return 0;
    }
    CdIntToPos(arg0, req + 0xC);
    sub = *(u8 **)(req + 0x10);
    *(s32 *)(sub + 4) = arg2;
    *(u32 *)(sub + 8) = ((u32)arg1 + 0x7FF) >> 11;
    *(void **)(sub + 0xC) = (void *)Cd_ReadOnSector;
    Cd_QueueRequest(req, arg3);
    return *(s32 *)req;
}
