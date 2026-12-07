/** Cd_AllocRequest @ 0x80040174 (SLUS_009.24) [confirmed]
 * Read: if the free nodes (200 - 0x80056C04) are fewer than 2 returns 0, otherwise two Pool_Alloc(1): request
 * with type in +8 and parameter block in +0x10. Called from Cd_ReadStart, Movie_Open, Snd_StreamSamples,
 * Xa_Play.
 */
#include "common.h"

void *Pool_Alloc(s32);
extern s32 D_80056C04;

void *Cd_AllocRequest(s8 arg0) {
    u8 *request;

    if ((0xC8 - D_80056C04) < 2) {
        return NULL;
    }
    request = Pool_Alloc(1);
    *(s8 *)(request + 8) = arg0;
    *(void **)(request + 0x10) = Pool_Alloc(1);
    return request;
}
