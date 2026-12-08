#include "common.h"
/** Trk_LoadModl @ 0x8002E00C (SLUS_009.24) [confirmed]
 * MODL chunk: allocates and copies; converts 7 offsets to pointers (vertices, normals, 6 primitive lists). If
 * the word at vert_off+6 is not 0, clears the lists.
 */

typedef struct ModlHdr {
    s32 pad0;
    s16 pad4;
    s16 w6;
} ModlHdr;

typedef struct Modl {
    s32 off0;
    s32 off4;
    s16 w8;
    s16 pad_A;
    s16 pad_C;
    s16 id;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1A;
    s32 off1C;
    s32 off20;
    s32 off24;
    s32 off28;
    s32 off2C;
    s32 off30;
} Modl;

typedef struct ModlSlot {
    Modl *model;
    s16 channel;
    s16 blocks;
} ModlSlot;

extern ModlSlot D_8005C4D8[];
typedef struct ChanInfo {
    u16 refs;
    u8 pad[98];
} ChanInfo;
extern ChanInfo D_8005C9FA[];
s32 D_80056B20;
s32 D_800569E8;
s32 D_800569EC;

extern void *Mem_Alloc(s32 size);
extern void memcpy(void *dst, void *src, s32 size);

void Trk_LoadModl(Modl *data, s32 size) {
    Modl *copy;
    ModlHdr *hdr;
    s32 i;
    s32 off, p4, p1C, p20, p24, p28, p2C;
    s32 count;
    s32 n;
    s32 channel;
    s16 w;
    s32 blocks;

    n = D_800569E8;
    if (D_80056B20 != 0 && data->id != 0) {
        for (i = 0; i < n; i++) {
            if (data->id == -D_8005C4D8[i].model->id) {
                return;
            }
        }
    }
    hdr = (ModlHdr *)(data->off0 + (s32)data);
    if (hdr->w6 != 0) {
        size = data->w8 * 8 + 0x34;
    }
    copy = Mem_Alloc(size);
    memcpy(copy, data, size);
    off = copy->off0;
    copy->off0 = (s32)copy + off;
    if (hdr->w6 != 0) {
        copy->off4 = 0;
        copy->pad_A = 0;
        copy->off1C = 0;
        copy->h10 = 0;
        copy->off20 = 0;
        copy->h12 = 0;
        copy->off24 = 0;
        copy->h14 = 0;
        copy->off28 = 0;
        copy->h16 = 0;
        copy->off2C = 0;
        copy->h18 = 0;
        copy->off30 = 0;
        copy->h1A = 0;
    } else {
        off = copy->off4;
        p4 = (s32)copy + off;
        off = copy->off1C;
        p1C = (s32)copy + off;
        off = copy->off20;
        p20 = (s32)copy + off;
        off = copy->off24;
        p24 = (s32)copy + off;
        off = copy->off28;
        p28 = (s32)copy + off;
        off = copy->off2C;
        p2C = (s32)copy + off;
        off = copy->off30;
        copy->off4 = p4;
        copy->off1C = p1C;
        copy->off20 = p20;
        copy->off24 = p24;
        copy->off28 = p28;
        copy->off2C = p2C;
        copy->off30 = (s32)copy + off;
    }
    count = D_800569E8;
    channel = D_800569EC;
    D_8005C4D8[count].model = copy;
    D_8005C4D8[count].channel = channel;
    w = data->w8;
    blocks = (s16)(w / 3);
    if (blocks * 3 < w) {
        blocks++; size = 0;
    }
    D_8005C4D8[count].blocks = blocks;
    D_800569E8 = count + 1;
    D_8005C9FA[channel].refs = D_8005C9FA[channel].refs + 1;
}
