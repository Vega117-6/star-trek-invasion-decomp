#include "common.h"
/** Xa_Play @ 0x80041960 (SLUS_009.24) [confirmed]
 * Read: Cd_AllocRequest(2), .XAD table chosen by id&3 and index (id>>2) with mask, Cd_QueueRequest; used by
 * Voice_Update, Music_Play and the FE screens.
 */

typedef struct XaSource {
    u8 *base;
    u16 pad4;
    u16 shift;
    u16 mask;
    u16 offsets[1];
} XaSource;

typedef struct XaRequest {
    s32 result;
    s32 pad4;
    s32 pad8;
    s32 loc;
    void *data;
} XaRequest;

typedef struct XaData {
    s32 pad0;
    u8 flag4;
    u8 pad5[3];
    u16 field8;
    u16 fieldA;
    s32 fieldC;
    u8 index10;
    u8 index11;
    u8 pad12[2];
    s32 pos14;
} XaData;

extern XaSource *D_800699D0[4];
extern XaRequest *Cd_AllocRequest(s32 type);
extern void CdIntToPos(u8 *pos, s32 *loc);
extern void Cd_QueueRequest(XaRequest *req, s32 arg);

s32 Xa_Play(s32 channel, u32 volumeArg, s32 flagArg, s32 queueArg, s32 arg4) {
    s32 flag = flagArg;
    u32 volume = volumeArg;
    XaRequest *req;
    XaData *data;
    XaSource *src;
    u16 *table;
    u16 value;
    s32 index;

    req = Cd_AllocRequest(2);
    if (req == NULL) {
        return 0;
    }
    src = D_800699D0[channel & 3];
    index = (channel >> 2) & src->mask;
    table = (u16 *)((u8 *)src + src->offsets[index]);
    value = table[channel >> (src->shift + 2)];
    data = req->data;
    CdIntToPos(src->base + (value << src->shift) + index, &data->pos14);
    req->loc = data->pos14;
    if (flag != 0) {
        flag = 1;
    }
    data->flag4 = flag;
    if ((volume >> 15) & 1) {
        volume = 0x7FFF;
    }
    data->field8 = volume;
    data->fieldA = arg4;
    data->fieldC = 0;
    data->index10 = index + 1;
    data->index11 = index + 1;
    Cd_QueueRequest(req, queueArg);
    return req->result;
}
