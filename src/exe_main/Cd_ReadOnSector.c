/** Cd_ReadOnSector @ 0x80040DA0 (SLUS_009.24) [confirmed]
 * Read: CdGetSector(dest, 0x200 words = 0x800 bytes), Cd_IncBcdPos, dest += 0x800, count -1; at zero
 * Cd_FreeRequest; sector handler installed by Cd_ReadStart.
 */
#include "common.h"

extern s32 D_80056C48;

s32 CdGetSector(s32 dest, s32 size);
void Cd_IncBcdPos(void *pos);
s32 Cd_FreeRequest(void *req);

s32 Cd_ReadOnSector(void *req) {
    s32 *state;

    state = *(s32 **)((u8 *)req + 0x10);
    if (state[2] == 0) {
        D_80056C48 = Cd_FreeRequest(req);
        return 1;
    }
    CdGetSector(state[1], 0x200);
    Cd_IncBcdPos((u8 *)req + 0xC);
    state[1] += 0x800;
    state[2] -= 1;
    return 0;
}
