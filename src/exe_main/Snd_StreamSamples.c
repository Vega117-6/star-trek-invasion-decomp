#include "common.h"
/** Snd_StreamSamples @ 0x80041118 (SLUS_009.24) [confirmed]
 * Read: creates the streaming CD request (Pool_Alloc(3), CdIntToPos, Cd_AllocRequest/QueueRequest) with callback
 * Snd_MarkSamplesLoaded if <=0x180 sectors. Called from Snd_LoadBank.
 */

void *Pool_Alloc(s32);
void *Cd_AllocRequest(s32);
void Cd_QueueRequest(void *, s32);
void CdIntToPos(s32, void *);
extern void Snd_MarkSamplesLoaded(void);
extern void Snd_StreamOnSector(void);

void Snd_StreamSamples(u8 *arg0, u8 *arg1) {
    u8 *stream;
    u8 *req;
    u8 *sector;
    u16 count;
    u16 pitch;

    stream = Pool_Alloc(3);
    stream[9] = 1;
    stream[8] = 0;
    pitch = *(u16 *)(arg1 + 0x10);
    *(s32 *)(stream + 0x10) = 0;
    *(u16 *)(stream + 0xE) = pitch;
    count = *(u16 *)(arg1 + 0x12);
    if (count >= 0x181) {
        *(u16 *)(stream + 0xA) = 0x180;
        *(void **)(stream + 0x1C) = NULL;
    } else {
        *(u16 *)(stream + 0xA) = count;
        *(void **)(stream + 0x1C) = Snd_MarkSamplesLoaded;
        *(u8 **)(stream + 0x18) = arg1;
    }
    req = Cd_AllocRequest(0);
    sector = *(u8 **)(req + 0x10);
    *(s32 *)(sector + 4) = *(s32 *)(arg0 + 8);
    *(void **)(sector + 0xC) = Snd_StreamOnSector;
    *(u8 **)(sector + 0x18) = arg1;
    *(u8 **)(sector + 0x1C) = stream;
    *(s16 *)(sector + 0x12) = 0;
    *(s16 *)(sector + 0x16) = (s16)(*(u16 *)(arg1 + 0x12) - *(u16 *)(stream + 0xA));
    *(s16 *)(sector + 0x14) = (s16)((*(u16 *)(stream + 0xA) + 0x1F) & 0xFFE0);
    CdIntToPos(*(s32 *)(arg0 + 4), req + 0xC);
    Cd_QueueRequest(req, 0);
    *(s32 *)arg0 = *(s32 *)req;
}
